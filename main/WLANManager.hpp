// =================================================================================
// SLAVE-TEMPLATE: WLAN-MANAGER (WLANManager.hpp) - Rev. 01.02.01                  ===
// PHILOSOPHIE: Reines ESP-NOW auf Ch.1; Router-WLAN bei Test/OTA/Fallback;        ===
//              automatischer Havarie-AP (192.168.4.1) wenn kein Netz erreichbar   ===
// by ikarus-1, alias P.Reinhardt                                                ===
// =================================================================================
#ifndef WLAN_MANAGER_HPP
#define WLAN_MANAGER_HPP

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "slave_config.h"
#include "EspNowSlave.hpp"
#include "slave_logic.hpp"
#include <string.h>

class WLANManager {
private:
    static inline const char* TAG = "W_MGR";
    
    esp_netif_t* m_sta_netif = nullptr;
    esp_netif_t* m_ap_netif  = nullptr;
    
    bool m_emergency_mode = false;
    bool m_test_sta_active = false;
    bool m_sta_got_ip = false;
    uint32_t m_boot_timestamp = 0;
    uint32_t m_sta_connect_start_ms = 0;

    static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) {
        WLANManager* self = static_cast<WLANManager*>(arg);
        if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
            self->m_sta_got_ip = false;
            if (self->m_test_sta_active) {
                esp_wifi_connect();
            }
        } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
            self->m_sta_got_ip = true;
            ip_event_got_ip_t* event = static_cast<ip_event_got_ip_t*>(event_data);
            ESP_LOGI(TAG, "WLAN verbunden! IP-Adresse: " IPSTR, IP2STR(&event->ip_info.ip));
        }
    }

    void setup_ap_interface() {
        m_ap_netif = esp_netif_create_default_wifi_ap();
        
        esp_netif_ip_info_t ip_info = {};
        ip_info.ip.addr      = esp_ip4addr_aton(WIFI_AP_IP);
        ip_info.gw.addr      = esp_ip4addr_aton(WIFI_AP_IP);
        ip_info.netmask.addr = esp_ip4addr_aton("255.255.255.0");
        
        esp_netif_dhcps_stop(m_ap_netif);
        esp_netif_set_ip_info(m_ap_netif, &ip_info);
        esp_netif_dhcps_start(m_ap_netif);
    }

    void connect_known_wifi_for_maintenance() {
        if (m_test_sta_active) return;
        m_test_sta_active = true;
        m_sta_got_ip = false;
        m_sta_connect_start_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        ESP_LOGI(TAG, "Suche bekanntes WLAN (Best-RSSI)...");

        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

        wifi_scan_config_t scan_cfg = {};
        if (esp_wifi_scan_start(&scan_cfg, true) == ESP_OK) {
            uint16_t ap_count = 0;
            esp_wifi_scan_get_ap_num(&ap_count);
            if (ap_count > 0) {
                wifi_ap_record_t ap_records[16];
                uint16_t max_aps = (ap_count > 16) ? 16 : ap_count;
                esp_wifi_scan_get_ap_records(&max_aps, ap_records);

                int best_profile = -1;
                int best_rssi = -127;
                for (uint16_t i = 0; i < max_aps; i++) {
                    for (int p = 0; p < KNOWN_WIFI_NETWORKS_COUNT; p++) {
                        if (strcmp(reinterpret_cast<char*>(ap_records[i].ssid), KNOWN_WIFI_PROFILES[p].ssid) == 0) {
                            if (ap_records[i].rssi > best_rssi) {
                                best_rssi = ap_records[i].rssi;
                                best_profile = p;
                            }
                        }
                    }
                }

                if (best_profile >= 0) {
                    wifi_config_t sta_cfg = {};
                    strncpy(reinterpret_cast<char*>(sta_cfg.sta.ssid), KNOWN_WIFI_PROFILES[best_profile].ssid, sizeof(sta_cfg.sta.ssid));
                    strncpy(reinterpret_cast<char*>(sta_cfg.sta.password), KNOWN_WIFI_PROFILES[best_profile].password, sizeof(sta_cfg.sta.password));
                    sta_cfg.sta.pmf_cfg.capable = true;
                    sta_cfg.sta.pmf_cfg.required = false;

                    ESP_LOGI(TAG, "Verbinde mit '%s' (%d dBm)...", KNOWN_WIFI_PROFILES[best_profile].ssid, best_rssi);
                    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta_cfg));
                    esp_wifi_connect();
                    return;
                }
            }
        }
        ESP_LOGW(TAG, "Kein bekanntes WLAN gefunden -> Aktiviere Havarie-AP (%s).", WIFI_AP_IP);
        m_test_sta_active = false;
        enable_emergency_ap();
    }

    void disconnect_maintenance_wifi() {
        if (!m_test_sta_active) return;
        m_test_sta_active = false;
        m_sta_got_ip = false;
        m_emergency_mode = false;
        ESP_LOGI(TAG, "Wartungs-WLAN beendet -> Zurueck auf reinen ESP-NOW-Betrieb.");
        esp_wifi_disconnect();
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        esp_wifi_set_channel(WIFI_NOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
    }

    void enable_emergency_ap() {
        if (m_emergency_mode) return;
        m_emergency_mode = true;
        ESP_LOGW(TAG, "Aktiviere Havarie-AP (%s / %s)...", WIFI_AP_SSID, WIFI_AP_IP);

        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));

        wifi_config_t ap_config = {};
        strncpy(reinterpret_cast<char*>(ap_config.ap.ssid), WIFI_AP_SSID, sizeof(ap_config.ap.ssid));
        strncpy(reinterpret_cast<char*>(ap_config.ap.password), WIFI_AP_PASSWORD, sizeof(ap_config.ap.password));
        ap_config.ap.max_connection = 4;
        ap_config.ap.authmode = WIFI_AUTH_WPA2_PSK;
        ap_config.ap.channel = WIFI_NOW_CHANNEL;

        ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_config));
    }

    void disable_emergency_ap() {
        if (!m_emergency_mode) return;
        m_emergency_mode = false;
        ESP_LOGI(TAG, "Master per ESP-NOW aktiv -> Schalte Havarie-AP ab.");
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        esp_wifi_set_channel(WIFI_NOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
    }

public:
    WLANManager() = default;
    ~WLANManager() = default;

    void init() {
        m_sta_netif = esp_netif_create_default_wifi_sta();
        setup_ap_interface();

        wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
        ESP_ERROR_CHECK(esp_wifi_init(&cfg));

        esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, this, nullptr);
        esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, this, nullptr);

        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());

#if CONFIG_IDF_TARGET_ESP32C3
        esp_wifi_set_max_tx_power(44); // 11 dBm: Verhindert HF-Uebersteuerung auf C3 SuperMini
#endif

        esp_wifi_set_ps(WIFI_PS_NONE);
        esp_wifi_set_channel(WIFI_NOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

        m_boot_timestamp = xTaskGetTickCount() * portTICK_PERIOD_MS;
        ESP_LOGI(TAG, "ESP-NOW Funkmodus bereit auf Kanal %d.", WIFI_NOW_CHANNEL);
    }

    void tick() {
        static bool s_fallback_sta_active = false;
        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        bool maint_active = SlaveLogic::get_state().schalter[5] || EspNowSlave::is_ota_wifi_requested();
        bool master_alive = EspNowSlave::is_master_alive(30000);

        if (maint_active) {
            s_fallback_sta_active = false;
            if (!m_test_sta_active) connect_known_wifi_for_maintenance();
            return;
        }

        if (master_alive) {
            if (m_emergency_mode) disable_emergency_ap();
            if (m_test_sta_active) {
                s_fallback_sta_active = false;
                disconnect_maintenance_wifi();
            }
            return;
        }

        // Falls Router-Verbindung nach 15s keine IP bekommt -> zusaetzlich Havarie-AP aktivieren
        if (m_test_sta_active && !m_sta_got_ip && !m_emergency_mode && (now_ms - m_sta_connect_start_ms) > 15000) {
            enable_emergency_ap();
        }

        // Master ist offline: Nach 10s einmalig bekanntes WLAN (Heimnetz) oder Havarie-AP starten
        if (!m_emergency_mode && !m_test_sta_active && !s_fallback_sta_active && (now_ms - m_boot_timestamp) > 10000) {
            s_fallback_sta_active = true;
            connect_known_wifi_for_maintenance();
        }
    }
};

#endif // WLAN_MANAGER_HPP


