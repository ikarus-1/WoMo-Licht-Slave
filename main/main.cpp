#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "mdns.h"
#include <time.h>

#include "slave_config.h"
#include "slave_logic.hpp"
#include "EspNowSlave.hpp"
#include "WLANManager.hpp"

static const char* TAG = SLAVE_MODUL_TAG "_MAIN";
static WLANManager g_wlan_manager;

extern "C" void start_womo_webserver(void);
extern "C" void ws_broadcast_slave_status(void);

#if SLAVE_USE_FAST_HW_TASK == 1
void slave_fast_hw_task(void* pvParameters) {
    while (true) {
        SlaveLogic::tick_fast();
    }
}
#endif

void system_monitoring_task(void* pvParameters) {
    TickType_t last_wake = xTaskGetTickCount();
    const TickType_t freq = pdMS_TO_TICKS(100);
    uint8_t tick_div = 0;

    while (true) {
        SlaveLogic::tick_100ms();
        if (++tick_div >= 10) {
            tick_div = 0;
            g_wlan_manager.tick();
            SlaveLogic::tick_1s();
            EspNowSlave::push_telemetry(false);
            ws_broadcast_slave_status();
        }
        vTaskDelayUntil(&last_wake, freq);
    }
}

static void init_mdns_slave() {
    if (mdns_init() == ESP_OK) {
        mdns_hostname_set(SLAVE_MDNS_HOST);
        mdns_instance_name_set("WoMo Slave " SLAVE_MODUL_TAG);
        mdns_service_add(nullptr, "_http", "_tcp", 80, nullptr, 0);
    }
}

extern "C" void app_main(void) {
    setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
    tzset();

    ESP_LOGI(TAG, "=== WoMo Slave [%s] | MCU: %s | Rev: %s ===",
             SLAVE_MODUL_TAG, SLAVE_HW_ARCH, SLAVE_FIRMWARE_REV);

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NOT_FOUND || ret == ESP_ERR_NVS_NO_FREE_PAGES) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    SlaveLogic::init();

#if SLAVE_USE_FAST_HW_TASK == 1
    constexpr BaseType_t HW_CORE = (portNUM_PROCESSORS > 1) ? 1 : 0;
    xTaskCreatePinnedToCore(slave_fast_hw_task, "hw_fast_task", 3072, nullptr, 5, nullptr, HW_CORE);
#endif

    g_wlan_manager.init();
    EspNowSlave::init();
    init_mdns_slave();
    start_womo_webserver();

    xTaskCreatePinnedToCore(system_monitoring_task, "sys_mon_task", 4096, nullptr, 2, nullptr, 0);
}


