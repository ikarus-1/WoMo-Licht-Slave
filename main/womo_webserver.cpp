// ===================================================================================
// SLAVE-TEMPLATE: WEBSERVER & OTA-HANDLER (womo_webserver.cpp) - Rev. 01.00.00    ===
// by ikarus-1, alias P.Reinhardt                                                  ===
// ===================================================================================
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_system.h"
#include "esp_ota_ops.h"
#include "mbedtls/base64.h"
#include "slave_config.h"
#include "slave_web_html.h"
#include "slave_logic.hpp"
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <array>

static const char* TAG = SLAVE_MODUL_TAG "_WEB";
static httpd_handle_t s_server = nullptr;

static bool check_basic_auth(httpd_req_t *req) {
    char auth_hdr[128] = {0};
    if (httpd_req_get_hdr_value_str(req, "Authorization", auth_hdr, sizeof(auth_hdr)) != ESP_OK) return false;
    if (strncmp(auth_hdr, "Basic ", 6) != 0) return false;

    char expected_plain[96];
    snprintf(expected_plain, sizeof(expected_plain), "%s:%s", SECRET_SLAVE_WEB_USER, SECRET_SLAVE_WEB_PASS);

    unsigned char expected_b64[128] = {0};
    size_t out_len = 0;
    mbedtls_base64_encode(expected_b64, sizeof(expected_b64), &out_len,
                          reinterpret_cast<const unsigned char*>(expected_plain), strlen(expected_plain));

    return (strcmp(auth_hdr + 6, reinterpret_cast<const char*>(expected_b64)) == 0);
}

static std::string get_active_ssid() {
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK && ap_info.ssid[0] != 0) {
        return std::string(reinterpret_cast<char*>(ap_info.ssid));
    }
    return std::string(WIFI_AP_SSID);
}

static std::string get_active_ip() {
    esp_netif_ip_info_t ip_info = {};
    esp_netif_t* netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (netif && esp_netif_get_ip_info(netif, &ip_info) == ESP_OK && ip_info.ip.addr != 0) {
        char buf[32];
        esp_ip4addr_ntoa(&ip_info.ip, buf, sizeof(buf));
        return std::string(buf);
    }
    return std::string(WIFI_AP_IP);
}

static bool json_get_double(const std::string& json, const char* key, double& out) {
    std::string k = std::string("\"") + key + "\":";
    size_t pos = json.find(k);
    if (pos == std::string::npos) return false;
    out = atof(json.c_str() + pos + k.length());
    return true;
}

static bool json_get_string(const std::string& json, const char* key, std::string& out) {
    std::string k = std::string("\"") + key + "\":\"";
    size_t pos = json.find(k);
    if (pos == std::string::npos) return false;
    pos += k.length();
    size_t end = json.find("\"", pos);
    if (end == std::string::npos) return false;
    out = json.substr(pos, end - pos);
    return true;
}

static std::string build_status_json() {
    SlaveState st = SlaveLogic::get_state();
    std::string ip = get_active_ip();

    char buf[512];
    snprintf(buf, sizeof(buf),
        "{\"ist\":[%.1f,%.1f,%.1f,%.1f,%.1f,%.1f],"
        "\"soll\":[%.1f,%.1f,%.1f,%.1f],"
        "\"mode\":[%ld,%ld,%ld,%ld],"
        "\"sw\":[%s,%s,%s,%s,%s,%s],"
        "\"err\":%d,\"txt\":\"%s\",\"ip\":\"%s\"}",
        st.ist_werte[0], st.ist_werte[1], st.ist_werte[2], st.ist_werte[3], st.ist_werte[4], st.ist_werte[5],
        st.soll_werte[0], st.soll_werte[1], st.soll_werte[2], st.soll_werte[3],
        (long)st.betriebs_modi[0], (long)st.betriebs_modi[1], (long)st.betriebs_modi[2], (long)st.betriebs_modi[3],
        st.schalter[0] ? "true" : "false", st.schalter[1] ? "true" : "false",
        st.schalter[2] ? "true" : "false", st.schalter[3] ? "true" : "false",
        st.schalter[4] ? "true" : "false", st.schalter[5] ? "true" : "false",
        st.error_code, st.status_text, ip.c_str()
    );
    return std::string(buf);
}

static void send_ws_text(httpd_req_t* req, const std::string& msg) {
    httpd_ws_frame_t pkt = {};
    pkt.type = HTTPD_WS_TYPE_TEXT;
    pkt.payload = reinterpret_cast<uint8_t*>(const_cast<char*>(msg.c_str()));
    pkt.len = msg.length();
    httpd_ws_send_frame(req, &pkt);
}
static esp_err_t root_get_handler(httpd_req_t *req) {
    if (!check_basic_auth(req)) {
        httpd_resp_set_status(req, "401 Unauthorized");
        httpd_resp_set_hdr(req, "WWW-Authenticate", "Basic realm=\"WoMo Slave\"");
        return httpd_resp_send(req, "Zugriff verweigert", HTTPD_RESP_USE_STRLEN);
    }

    std::string html(SLAVE_INDEX_HTML);
    std::string ssid = get_active_ssid();
    size_t pos = 0;
    while ((pos = html.find("<!-- INJECT_SSID -->", pos)) != std::string::npos) {
        html.replace(pos, 20, ssid);
        pos += ssid.length();
    }

    httpd_resp_set_type(req, "text/html");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store, no-cache, must-revalidate");
    return httpd_resp_send(req, html.c_str(), html.length());
}

static esp_err_t ws_handler(httpd_req_t *req) {
    if (req->method == HTTP_GET) return ESP_OK;

    httpd_ws_frame_t ws_pkt = {};
    ws_pkt.type = HTTPD_WS_TYPE_TEXT;
    if (httpd_ws_recv_frame(req, &ws_pkt, 0) != ESP_OK || ws_pkt.len == 0) return ESP_OK;

    uint8_t* buf = static_cast<uint8_t*>(calloc(1, ws_pkt.len + 1));
    if (!buf) return ESP_ERR_NO_MEM;
    ws_pkt.payload = buf;

    if (httpd_ws_recv_frame(req, &ws_pkt, ws_pkt.len) == ESP_OK) {
        std::string payload(reinterpret_cast<char*>(buf), ws_pkt.len);
        std::string action;
        if (json_get_string(payload, "action", action)) {
            if (action == "ping") {
                send_ws_text(req, "{\"status\":\"pong\"}");
            } else if (action == "get_status") {
                send_ws_text(req, build_status_json());
            } else if (action == "cmd") {
                std::string cmd;
                double val = 0;
                if (json_get_string(payload, "cmd", cmd) && json_get_double(payload, "val", val)) {
                    if (cmd == "main_switch")         SlaveLogic::set_main_switch(val > 0.5);
                    else if (cmd == "test_mode")      SlaveLogic::set_test_mode(val > 0.5);
                    else if (cmd == "tg_test")        SlaveLogic::trigger_telegram_test();
                    else if (cmd == "reset_defaults") SlaveLogic::reset_to_defaults();
                    else if (cmd == "reboot")         esp_restart();
                }
                send_ws_text(req, build_status_json());
            }
        }
    }
    free(buf);
    return ESP_OK;
}

static void ota_reboot_task(void* pv) {
    vTaskDelay(pdMS_TO_TICKS(1500));
    esp_restart();
}

static esp_err_t ota_post_handler(httpd_req_t *req) {
    std::array<char, 16> pin_buf = {};
    if (httpd_req_get_hdr_value_str(req, "X-OTA-Pin", pin_buf.data(), pin_buf.size()) != ESP_OK ||
        strcmp(pin_buf.data(), ADMIN_OTA_PIN) != 0) {
        httpd_resp_send_err(req, HTTPD_401_UNAUTHORIZED, "Falsche ADMIN_OTA_PIN");
        return ESP_FAIL;
    }

    const esp_partition_t *update_partition = esp_ota_get_next_update_partition(nullptr);
    if (!update_partition) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Keine OTA-Partition gefunden");
        return ESP_FAIL;
    }

    esp_ota_handle_t ota_handle = 0;
    if (esp_ota_begin(update_partition, OTA_WITH_SEQUENTIAL_WRITES, &ota_handle) != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "OTA Begin Fehler");
        return ESP_FAIL;
    }

    char *buf = (char*)malloc(4096);
    if (!buf) {
        esp_ota_abort(ota_handle);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Kein RAM");
        return ESP_FAIL;
    }

    int remaining = req->content_len;
    while (remaining > 0) {
        int to_read = (remaining > 4096) ? 4096 : remaining;
        int received = httpd_req_recv(req, buf, to_read);
        if (received <= 0) {
            if (received == HTTPD_SOCK_ERR_TIMEOUT) continue;
            free(buf);
            esp_ota_abort(ota_handle);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Empfang abgebrochen");
            return ESP_FAIL;
        }
        if (esp_ota_write(ota_handle, buf, received) != ESP_OK) {
            free(buf);
            esp_ota_abort(ota_handle);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Flash Schreibfehler");
            return ESP_FAIL;
        }
        remaining -= received;
    }
    free(buf);

    if (esp_ota_end(ota_handle) != ESP_OK || esp_ota_set_boot_partition(update_partition) != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "OTA Validierung fehlgeschlagen");
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "text/plain");
    httpd_resp_sendstr(req, "OTA OK - Neustart...");
    xTaskCreate(ota_reboot_task, "ota_reboot", 2048, nullptr, 5, nullptr);
    return ESP_OK;
}

extern "C" void ws_broadcast_slave_status(void) {
    if (!s_server) return;
    size_t clients = 8;
    std::array<int, 8> client_fds = {};
    if (httpd_get_client_list(s_server, &clients, client_fds.data()) != ESP_OK || clients == 0) return;

    std::string json = build_status_json();
    httpd_ws_frame_t pkt = {};
    pkt.type = HTTPD_WS_TYPE_TEXT;
    pkt.payload = reinterpret_cast<uint8_t*>(const_cast<char*>(json.c_str()));
    pkt.len = json.length();

    for (size_t i = 0; i < clients; i++) {
        int fd = client_fds.at(i);
        if (httpd_ws_get_fd_info(s_server, fd) == HTTPD_WS_CLIENT_WEBSOCKET) {
            httpd_ws_send_frame_async(s_server, fd, &pkt);
        }
    }
}

extern "C" void start_womo_webserver(void) {
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.core_id = 0;
    config.stack_size = 8192;
    config.max_uri_handlers = 6;
    config.recv_wait_timeout = 15;
    config.send_wait_timeout = 15;

    if (httpd_start(&s_server, &config) == ESP_OK) {
        httpd_uri_t root_uri = { "/", HTTP_GET, root_get_handler, nullptr, false, false, nullptr };
        httpd_uri_t ws_uri   = { "/ws", HTTP_GET, ws_handler, nullptr, true, false, nullptr };
        httpd_uri_t ota_uri  = { "/ota", HTTP_POST, ota_post_handler, nullptr, false, false, nullptr };
        httpd_register_uri_handler(s_server, &root_uri);
        httpd_register_uri_handler(s_server, &ws_uri);
        httpd_register_uri_handler(s_server, &ota_uri);
        ESP_LOGI(TAG, "Slave Webserver aktiv auf Port 80.");
    }
}




