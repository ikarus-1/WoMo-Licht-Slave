#ifndef ESP_NOW_SLAVE_HPP
#define ESP_NOW_SLAVE_HPP

#include "esp_now.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "slave_config.h"
#include "slave_logic.hpp"
#include <array>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <math.h>

extern "C" void ws_broadcast_slave_status(void);

struct __attribute__((packed)) TimeSyncPayload {
    uint32_t timestamp;
    uint8_t  stunde;
    uint8_t  minute;
    uint8_t  sekunde;
    uint8_t  tag;
    uint8_t  monat;
    uint16_t jahr;
    uint8_t  wochentag;
};
static_assert(sizeof(TimeSyncPayload) == 12, "TimeSyncPayload muss exakt 12 Bytes sein!");

class EspNowSlave {
private:
    static inline const char* TAG = "ESPNOW_" SLAVE_MODUL_TAG;
    static inline SemaphoreHandle_t s_mutex = nullptr;
    static inline std::array<uint8_t, 6> s_master_mac = {};
    static inline bool s_has_master_mac = false;
    static inline uint32_t s_last_master_rx_ms = 0;
    static inline bool s_ota_wifi_req = false;
    static inline uint32_t s_ota_wifi_start_ms = 0;

    static void ensure_peer(const uint8_t* mac) {
        if (!esp_now_is_peer_exist(mac)) {
            esp_now_peer_info_t peer = {};
            memcpy(peer.peer_addr, mac, 6);
            peer.channel = 0;
            peer.encrypt = false;
            esp_now_add_peer(&peer);
        }
    }

    static void send_event(const char* key, const char* val) {
        std::array<char, 128> msg = {};
        int len = snprintf(msg.data(), msg.size(), "%s:STATUS;%s;%s;;\n", SLAVE_MODUL_TAG, key, val);
        if (len <= 0) return;

        std::array<uint8_t, 6> target = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (s_has_master_mac) target = s_master_mac;
        xSemaphoreGive(s_mutex);

        esp_now_send(target.data(), reinterpret_cast<const uint8_t*>(msg.data()), len);
    }

    static void get_local_ip_str(char* out, size_t max_len) {
        snprintf(out, max_len, "0.0.0.0");
        esp_netif_t* netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        if (netif) {
            esp_netif_ip_info_t ip_info = {};
            if (esp_netif_get_ip_info(netif, &ip_info) == ESP_OK && ip_info.ip.addr != 0) {
                snprintf(out, max_len, IPSTR, IP2STR(&ip_info.ip));
            }
        }
    }

    static void handle_master_command(const char* msg) {
        const char* prefix = SLAVE_MODUL_TAG ":CMD;";
        size_t prefix_len = strlen(prefix);
        if (strncmp(msg, prefix, prefix_len) != 0) return;

        const char* p1 = msg + prefix_len;
        const char* p2 = strchr(p1, ';');
        if (!p2) return;
        const char* p3 = strchr(p2 + 1, ';');
        if (!p3) return;

        std::array<char, 24> key = {};
        std::array<char, 64> val = {};
        size_t klen = p2 - p1;
        size_t vlen = p3 - (p2 + 1);
        if (klen >= key.size()) klen = key.size() - 1;
        if (vlen >= val.size()) vlen = val.size() - 1;
        memcpy(key.data(), p1, klen);
        memcpy(val.data(), p2 + 1, vlen);

        if (strcmp(key.data(), "MAIN_SW") == 0) {
            SlaveLogic::set_main_switch(atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "TEST_MODE") == 0) {
            SlaveLogic::set_test_mode(atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "OTA_WIFI") == 0) {
            bool req = (atoi(val.data()) != 0);
            xSemaphoreTake(s_mutex, portMAX_DELAY);
            s_ota_wifi_req = req;
            if (req) s_ota_wifi_start_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
            xSemaphoreGive(s_mutex);
        } else if (strcmp(key.data(), "tg_test") == 0) {
            SlaveLogic::trigger_telegram_test();
        } else if (strcmp(key.data(), "reset_defaults") == 0) {
            SlaveLogic::reset_to_defaults();
        } else if (strcmp(key.data(), "reboot") == 0) {
            esp_restart();
        }
        // TODO: Hier später eigene Modul-Kommandos (z.B. SW_1, SOLL_0) ergänzen

        push_telemetry(true);
        ws_broadcast_slave_status();
    }

    static void on_data_recv(const esp_now_recv_info_t* recv_info, const uint8_t* data, int len) {
        if (!recv_info || !data || len <= 0) return;

        xSemaphoreTake(s_mutex, portMAX_DELAY);
        ensure_peer(recv_info->src_addr);
        if (!s_has_master_mac || memcmp(s_master_mac.data(), recv_info->src_addr, 6) != 0) {
            memcpy(s_master_mac.data(), recv_info->src_addr, 6);
            s_has_master_mac = true;
        }
        s_last_master_rx_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        xSemaphoreGive(s_mutex);

        if (len == sizeof(TimeSyncPayload)) {
            const TimeSyncPayload* ts = reinterpret_cast<const TimeSyncPayload*>(data);
            if (ts->timestamp > 1700000000) {
                struct timeval tv = { .tv_sec = static_cast<time_t>(ts->timestamp), .tv_usec = 0 };
                settimeofday(&tv, nullptr);
            }
            return;
        }

        std::array<char, 250> buf = {};
        size_t copy_len = (len < (int)buf.size() - 1) ? len : (buf.size() - 1);
        memcpy(buf.data(), data, copy_len);
        handle_master_command(buf.data());
    }

public:
    static bool is_master_alive(uint32_t timeout_ms = 30000) {
        if (!s_mutex) return false;
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        bool alive = s_has_master_mac && ((xTaskGetTickCount() * portTICK_PERIOD_MS - s_last_master_rx_ms) <= timeout_ms);
        xSemaphoreGive(s_mutex);
        return alive;
    }

    static bool is_ota_wifi_requested() {
        if (!s_mutex) return false;
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (s_ota_wifi_req && (xTaskGetTickCount() * portTICK_PERIOD_MS - s_ota_wifi_start_ms) > 900000) {
            s_ota_wifi_req = false;
        }
        bool req = s_ota_wifi_req;
        xSemaphoreGive(s_mutex);
        return req;
    }

    static void init() {
        if (!s_mutex) s_mutex = xSemaphoreCreateMutex();
        ESP_ERROR_CHECK(esp_now_init());
        ESP_ERROR_CHECK(esp_now_register_recv_cb(on_data_recv));

        std::array<uint8_t, 6> bcast = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        ensure_peer(bcast.data());
        send_event("BOOT", SLAVE_FIRMWARE_REV);
    }

    static void push_telemetry(bool force_all = false) {
        static float   last_ist[6]  = {-999, -999, -999, -999, -999, -999};
        static float   last_soll[4] = {-999, -999, -999, -999};
        static int32_t last_mode[4] = {-1, -1, -1, -1};
        static int     last_sw[6]   = {-1, -1, -1, -1, -1, -1};
        static int     last_err     = -1;
        static std::array<char, 64> last_txt = {};
        static std::array<char, 24> last_ip  = {};
        static uint32_t last_full_sync_ms = 0;

        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        if (now_ms - last_full_sync_ms >= 5000) {
            force_all = true;
            last_full_sync_ms = now_ms;
        }

        SlaveState st = SlaveLogic::get_state();
        std::array<char, 16> k = {};
        std::array<char, 64> v = {};

        for (int i = 0; i < 6; i++) {
            if (force_all || fabsf(st.ist_werte[i] - last_ist[i]) >= 0.1f) {
                snprintf(k.data(), k.size(), "IST_%d", i);
                snprintf(v.data(), v.size(), "%.1f", st.ist_werte[i]);
                send_event(k.data(), v.data());
                last_ist[i] = st.ist_werte[i];
            }
            int sw_val = st.schalter[i] ? 1 : 0;
            if (force_all || sw_val != last_sw[i]) {
                snprintf(k.data(), k.size(), "SW_%d", i);
                snprintf(v.data(), v.size(), "%d", sw_val);
                send_event(k.data(), v.data());
                last_sw[i] = sw_val;
            }
        }

        for (int i = 0; i < 4; i++) {
            if (force_all || fabsf(st.soll_werte[i] - last_soll[i]) >= 0.1f) {
                snprintf(k.data(), k.size(), "SOLL_%d", i);
                snprintf(v.data(), v.size(), "%.1f", st.soll_werte[i]);
                send_event(k.data(), v.data());
                last_soll[i] = st.soll_werte[i];
            }
            if (force_all || st.betriebs_modi[i] != last_mode[i]) {
                snprintf(k.data(), k.size(), "MODE_%d", i);
                snprintf(v.data(), v.size(), "%ld", (long)st.betriebs_modi[i]);
                send_event(k.data(), v.data());
                last_mode[i] = st.betriebs_modi[i];
            }
        }

        if (force_all || st.error_code != last_err) {
            snprintf(v.data(), v.size(), "%d", st.error_code);
            send_event("ERR", v.data());
            last_err = st.error_code;
        }

        if (force_all || strcmp(st.status_text, last_txt.data()) != 0) {
            send_event("STATUS_TXT", st.status_text);
            snprintf(last_txt.data(), last_txt.size(), "%s", st.status_text);
        }

        std::array<char, 24> ipbuf = {};
        get_local_ip_str(ipbuf.data(), ipbuf.size());
        if (force_all || strcmp(ipbuf.data(), last_ip.data()) != 0) {
            send_event("WIFI_IP", ipbuf.data());
            last_ip = ipbuf;
        }
    }
};

#endif // ESP_NOW_SLAVE_HPP

