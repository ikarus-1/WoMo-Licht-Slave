// ===================================================================================
// SLAVE-TEMPLATE: ZENTRALE KONFIGURATION (slave_config.h) - Rev. 01.00.00         ===
// KOMPATIBEL MIT: ESP32 (WROOM-32), ESP32-S3, ESP32-C3 (SuperMini)                ===
// PHILOSOPHIE: Saubere Kopiervorlage ohne Hardware-Ballast                        ===
// by ikarus-1, alias P.Reinhardt                                                  ===
// ===================================================================================
#ifndef SLAVE_CONFIG_H
#define SLAVE_CONFIG_H

#include <stdint.h>
#include <stdbool.h>
#include "sdkconfig.h"
#include "secrets.h"

// ===================================================================================
// 1. MODUL-IDENTITÄT (BEIM KOPIEREN FÜR EINEN NEUEN SLAVE ANPASSEN)
// ===================================================================================
#define SLAVE_FIRMWARE_REV   "01.00.00-TEMPLATE"
#define SLAVE_MODUL_TAG      "TEMPLATE"        // ESP-NOW Präfix -> "TEMPLATE:STATUS;..."
#define SLAVE_MDNS_HOST      "womo-template"   // Erreichbar unter http://womo-template.local
#define SLAVE_DISPLAY_NAME   "SLAVE VORLAGE"   // Überschrift im lokalen Web-UI

// ===================================================================================
// 2. TASK-ARCHITEKTUR
//    0 = Single-Task-Betrieb (Standard für fast alle Slaves, spart RAM)
//    1 = Zusätzlicher Echtzeit-Task (nur für schnelle Busse wie UART/LIN nötig)
// ===================================================================================
#define SLAVE_USE_FAST_HW_TASK  0

// ===================================================================================
// 3. AUTOMATISCHE MCU-ERKENNUNG (WROOM / S3 / C3)
// ===================================================================================
#if CONFIG_IDF_TARGET_ESP32
    #define SLAVE_HW_ARCH    "ESP32 (WROOM-32)"
#elif CONFIG_IDF_TARGET_ESP32S3
    #define SLAVE_HW_ARCH    "ESP32-S3"
#elif CONFIG_IDF_TARGET_ESP32C3
    #define SLAVE_HW_ARCH    "ESP32-C3 (SuperMini)"
#else
    #error "Nicht unterstuetztes ESP32-Target! Bitte esp32, esp32s3 oder esp32c3 waehlen."
#endif

// ===================================================================================
// 4. WLAN, ESP-NOW & NOTFALL-AP (NUTZT DIE IDENTISCHE secrets.h WIE DER MASTER)
// ===================================================================================
#define KNOWN_WIFI_NETWORKS_COUNT 3

struct WiFiNetworkProfile {
    const char* ssid;
    const char* password;
};

inline constexpr WiFiNetworkProfile KNOWN_WIFI_PROFILES[KNOWN_WIFI_NETWORKS_COUNT] = {
    { SECRET_WIFI_NET1_24G_SSID, SECRET_WIFI_NET1_24G_PASS },
    { SECRET_WIFI_NET2_24G_SSID, SECRET_WIFI_NET2_24G_PASS },
    { SECRET_WIFI_NET3_24G_SSID, SECRET_WIFI_NET3_24G_PASS }
};

#define WIFI_AP_SSID         "WoMo-Slave-" SLAVE_MODUL_TAG
#define WIFI_AP_PASSWORD     SECRET_SLAVE_AP_PASS
#define WIFI_AP_IP           "192.168.4.1"
#define WIFI_NOW_CHANNEL     1

// ===================================================================================
// 5. GEOMETRIE-MATRIX & SICHERHEIT
// ===================================================================================
inline constexpr int V_SCREEN_WIDTH  = 1024;
inline constexpr int V_SCREEN_HEIGHT = 600;

#ifndef ADMIN_OTA_PIN
#define ADMIN_OTA_PIN SECRET_ADMIN_OTA_PIN
#endif

#endif // SLAVE_CONFIG_H


