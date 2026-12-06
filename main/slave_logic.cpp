#include "slave_logic.hpp"
#include "slave_config.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <stdio.h>
#include <string.h>

static const char* TAG = SLAVE_MODUL_TAG "_LOGIC";
static const char* NVS_NS = "slave_cfg";

static SemaphoreHandle_t s_mutex = nullptr;
static SlaveState s_state = {};

void SlaveLogic::init() {
    if (!s_mutex) s_mutex = xSemaphoreCreateMutex();
    memset(&s_state, 0, sizeof(s_state));
    snprintf(s_state.status_text, sizeof(s_state.status_text), "Vorlage bereit (Keine Funktion aktiv)");
    load_from_nvs();
    s_state.schalter[0] = false;
    s_state.schalter[5] = false;
    // TODO: Eigene Hardware-Initialisierung (GPIO, I2C, UART, ADC...) hier einfügen
    ESP_LOGI(TAG, "Logik-Grundgerüst für '%s' initialisiert.", SLAVE_MODUL_TAG);
}

void SlaveLogic::tick_fast() {
    // TODO: Nur bei SLAVE_USE_FAST_HW_TASK == 1 für zeitkritische Busse nutzen
    vTaskDelay(pdMS_TO_TICKS(10));
}

void SlaveLogic::tick_100ms() {
    // TODO: Platz für schnelle zyklische Abfragen (alle 100 ms)
}

void SlaveLogic::tick_1s() {
    // TODO: Platz für Sensor-Auslesung, Automatik & Regelung (alle 1000 ms)
}

SlaveState SlaveLogic::get_state() {
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    SlaveState copy = s_state;
    xSemaphoreGive(s_mutex);
    return copy;
}

void SlaveLogic::set_main_switch(bool on) {
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.schalter[0] = on;
    xSemaphoreGive(s_mutex);
    ESP_LOGI(TAG, "Hauptschalter -> %s", on ? "EIN" : "AUS");
}

void SlaveLogic::set_test_mode(bool enabled) {
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.schalter[5] = enabled;
    xSemaphoreGive(s_mutex);
    ESP_LOGI(TAG, "Testbetrieb -> %s", enabled ? "AKTIV" : "AUS");
}

void SlaveLogic::load_from_nvs() {
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READONLY, &h) == ESP_OK) {
        // TODO: Eigene gespeicherte Parameter aus NVS laden
        nvs_close(h);
    }
}

void SlaveLogic::save_to_nvs() {
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        // TODO: Eigene Parameter dauerhaft im NVS speichern
        nvs_commit(h);
        nvs_close(h);
    }
}

void SlaveLogic::reset_to_defaults() {
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        nvs_erase_all(h);
        nvs_commit(h);
        nvs_close(h);
    }
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    memset(s_state.soll_werte, 0, sizeof(s_state.soll_werte));
    memset(s_state.betriebs_modi, 0, sizeof(s_state.betriebs_modi));
    xSemaphoreGive(s_mutex);
    save_to_nvs();
    ESP_LOGW(TAG, "NVS-Speicher auf Werkseinstellungen zurückgesetzt.");
}

static void telegram_task(void* pvParam) {
    std::string* msg = static_cast<std::string*>(pvParam);
    std::string url = std::string("https://telegram.org") + SECRET_TELEGRAM_TOKEN + "/sendMessage";
    char post_data[512];
    snprintf(post_data, sizeof(post_data), "{\"chat_id\":\"%s\",\"text\":\"%s\"}",
             SECRET_TELEGRAM_CHAT_ID, msg->c_str());

    esp_http_client_config_t config = {};
    config.url = url.c_str();
    config.method = HTTP_METHOD_POST;
    config.crt_bundle_attach = esp_crt_bundle_attach;
    config.timeout_ms = 5000;

    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (client) {
        esp_http_client_set_header(client, "Content-Type", "application/json");
        esp_http_client_set_post_field(client, post_data, strlen(post_data));
        esp_http_client_perform(client);
        esp_http_client_cleanup(client);
    }
    delete msg;
    vTaskDelete(nullptr);
}

void SlaveLogic::send_telegram_async(const std::string& message) {
    std::string* msg_copy = new std::string(message);
    xTaskCreatePinnedToCore(telegram_task, "tg_task", 6144, msg_copy, 1, nullptr, 0);
}

void SlaveLogic::trigger_telegram_test() {
    send_telegram_async("WoMo " SLAVE_MODUL_TAG "-Slave: Telegram-Test erfolgreich!");
}


