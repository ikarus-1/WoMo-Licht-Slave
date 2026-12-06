// ========================================================================================
// ===  Secrets - Rev. 01.00.00 | EINZIGARTIGER SCHLÜSSEL-SPEICHER			===
// ===  SYSTEM: ESP-IDF V5.x (NATIV) | STRIKTE GH-TRENNUNG | START INITIAL CLEAN-STATE  ===
// ===  by ikarus-1, alias P.Reinhardt                                                  ===
// ========================================================================================
#ifndef SECRETS_H
#define SECRETS_H

// --- NETZWERK 1: MOBIL-ROUTER (CAMPER) ---
#define SECRET_WIFI_NET1_24G_SSID "Deine SSID"
#define SECRET_WIFI_NET1_24G_PASS "Dein Passwort"

// --- NETZWERK 2: HEIMNETZWERK (ZU HAUSE) ---
#define SECRET_WIFI_NET2_24G_SSID "Deine SSID"
#define SECRET_WIFI_NET2_24G_PASS "Dein Passwort"

// --- NETZWERK 3: TESTUMGEBUNG ---
#define SECRET_WIFI_NET3_24G_SSID "Deine SSID"
#define SECRET_WIFI_NET3_24G_PASS "Dein Passwort"

// --- Admin-Zugang per Pin gesichert ---
#define SECRET_ADMIN_OTA_PIN      "Admin-Pin"

// --- EINHEITLICHE SYSTEM-ZUGÄNGE (MASTER & SLAVE HAVARIE-AP / WEB-UI) ---
#define SECRET_WOMO_AP_SSID       "WoMo-Zentrale-AP"
#define SECRET_WOMO_AP_PASS       "DeinPasswort"
#define SECRET_WOMO_WEB_USER      "Username"
#define SECRET_WOMO_WEB_PASS      "DeinPasswort"

#define SECRET_TRUMA_AP_SSID    "Truma_AP"
#define SECRET_TRUMA_AP_PASS    "Dein Passwort"
#define SECRET_TRUMA_WEB_USER   "Username"
#define SECRET_TRUMA_WEB_PASS   "Dein Passwort"

// --- TELEGRAM API ---
#define SECRET_TELEGRAM_TOKEN     "Dein Telegram-Token"
#define SECRET_TELEGRAM_CHAT_ID   "Die Telegram-Chat-ID"

// ========================================================================================
// ===  TEST-SLAVE PROFILE (C3-1, C3-2, C3-3)                                           ===
// ========================================================================================

// --- TEST-SLAVE 1: C3-1 ---
#define SECRET_C3_1_TAG           "C3-1"
#define SECRET_C3_1_MDNS          "womo-c3-1"
#define SECRET_C3_1_NAME          "TEST-SLAVE C3-1"
#define SECRET_C3_1_MAC           "00:00:00:00:00:00"

// --- TEST-SLAVE 2: C3-2 ---
#define SECRET_C3_2_TAG           "C3-2"
#define SECRET_C3_2_MDNS          "womo-c3-2"
#define SECRET_C3_2_NAME          "TEST-SLAVE C3-2"
#define SECRET_C3_2_MAC           "00:00:00:00:00:00"


// --- TEST-SLAVE 3: C3-3 ---
#define SECRET_C3_3_TAG           "C3-3"
#define SECRET_C3_3_MDNS          "womo-c3-3"
#define SECRET_C3_3_NAME          "TEST-SLAVE C3-3"
#define SECRET_C3_3_MAC           "00:00:00:00:00:00"

#endif // SECRETS_H

