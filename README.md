# WoMo-ESPNow-Slave-Template

Universelle, funktionsneutrale **ESP-IDF (C++20) Kopiervorlage** für Slave-Knoten der **Autarken Wohnmobil-Zentrale (V-03)** von *ikarus-1 (P. Reinhardt)*.

Das Template stellt das komplette System-Grundgerüst bereit (ESP-NOW Funkbrücke, Master-Zeitsynchronisation, WLAN-Wartungsmodus, automatischer Havarie-AP, Telegram-Alarme, NVS-Speicher sowie ein lokales 1024×600 Web-UI mit Karussell und OTA-Flasher). Neue Slaves können auf Basis dieser Vorlage ohne Eingriff in die Systembasis erstellt – oder nach dem Flashen komplett kabellos per **OTA** mit ihrer eigentlichen Funktion bespielt werden.

---

## Unterstützte Hardware (Multi-Target)

Das Projekt lässt sich ohne Code-Änderungen für folgende Mikrocontroller kompilieren:
* **ESP32 (WROOM-32)** – Dual-Core (`idf.py set-target esp32`)
* **ESP32-S3** – Dual-Core (`idf.py set-target esp32s3`)
* **ESP32-C3 (z. B. SuperMini)** – Single-Core (`idf.py set-target esp32c3`)

---

## Funktionsumfang der Vorlage

* **ESP-NOW Funkbrücke (`EspNowSlave.hpp`):**
  * Automatische Erkennung der Master-MAC-Adresse.
  * Empfang des 12-Byte `TimeSyncPayload` (Systemzeit-Synchronisation).
  * Zyklische Übermittlung der normierten Datenfelder (`IST_0..5`, `SOLL_0..3`, `MODE_0..3`, `SW_0..5`, `ERR`, `STATUS_TXT`, `WIFI_IP`).
* **Intelligentes WLAN- & Havarie-Konzept (`WLANManager.hpp`):**
  * **Normalbetrieb:** Reines ESP-NOW auf Kanal 1 (kein Router-WLAN aktiv).
  * **Remote-OTA & Testbetrieb:** Verbindet sich auf Anforderung durch den Master (`OTA_WIFI=1`) oder über das Web-UI mit dem stärksten bekannten 2,4-GHz-Netzwerk (Best-RSSI) und meldet seine IP-Adresse.
  * **Havarie-AP:** Bleibt der Master länger als 30 Sekunden aus (und ist kein bekanntes Router-WLAN erreichbar), spannt der Slave automatisch einen lokalen Notfall-Access-Point (`192.168.4.1`) auf.
* **Lokales 1024×600 Web-UI (`slave_web_html.h`):**
  * **3 Platzhalter-Seiten (`SEITE 1` – `SEITE 3`)** über das untere Navigations-Karussell erreichbar.
  * **2 feste System-Seiten (`SYSTEM 1` & `SYSTEM 2`):** Diagnose, Fehlerstatus, Live-Systemzeit, WLAN/IP-Anzeige, Telegram-Test, NVS-Reset, Neustart und geschützter **OTA-Firmware-Upload (`/ota` mit `X-OTA-Pin`)**.

---

## Schnellstart & Installation

### 1. Zugangsdaten anlegen
Kopiere die Vorlage `main/secrets_example.h` nach `main/secrets.h` und trage deine WLAN-Netze, Web-Zugangsdaten, `ADMIN_OTA_PIN` und Telegram-Daten ein (`main/secrets.h` ist über `.gitignore` geschützt).

### 2. Modul-Identität festlegen
Passe in `main/slave_config.h` den Namen des neuen Slaves an:
```cpp
#define SLAVE_MODUL_TAG      "LICHT"          // ESP-NOW Präfix -> "LICHT:STATUS;..."
#define SLAVE_MDNS_HOST      "womo-licht"     // http://womo-licht.local
#define SLAVE_DISPLAY_NAME   "LICHT & RELAIS"
```

### 3. Ziel-Chip wählen, kompilieren & flashen
```bash
# Beispiel für ESP32-C3 (alternativ esp32 oder esp32s3):
idf.py set-target esp32c3
idf.py build
idf.py -p COMx flash monitor
```

---

## Zugehörige Repositories

* **Master-Zentrale (ESP32-P4 / C6):** [WoMo-Zentraler-Master-mit-Display-1024x600](https://github.com)
* **Slave-Kopiervorlage (dieses Repository):** [WoMo-ESPNow-Slave-Template](https://github.com)


## Danksagung & Vorarbeiten (Credits)

Dieses Projekt wäre ohne die hervorragende Open-Source-Vorarbeit der Community nicht möglich gewesen. Ein besonderer Dank gilt:

* **[Havanti (`esphome-truma`)](https://github.com)** sowie allen dort beteiligten Mitwirkenden und Entwicklern (u. a. aus dem *WomoLIN / muccc*-Umfeld) für die Analyse, Dokumentation und Referenz-Implementierung des Truma iNet / LIN-Bus-Protokolls.
* Der **Espressif ESP-IDF & LVGL Community** für die stabilen Treiber- und Grafik-Bibliotheken auf dem ESP32-P4 / C6.
