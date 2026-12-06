// ===================================================================================
// SLAVE-TEMPLATE: WEB-UI MIT 3 PLATZHALTERN + SYSTEM 1 & 2 (slave_web_html.h)     ===
// GEOMETRIE: 1024x600 Querformat (Analog zum Truma-Slave & Master-Display)         ===
// by ikarus-1, alias P.Reinhardt                                                  ===
// ===================================================================================
#ifndef SLAVE_WEB_HTML_H
#define SLAVE_WEB_HTML_H

#include "slave_config.h"

const char SLAVE_INDEX_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
    <title>WoMo Slave - )rawliteral" SLAVE_MODUL_TAG R"rawliteral(</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; user-select: none; }
        body { background-color: #000000; color: #FFFFFF; font-family: sans-serif; display: flex; justify-content: center; align-items: center; min-height: 100vh; }

        #viewport { width: 1024px; height: 600px; background-color: #000000; position: relative; overflow: hidden; border: 2px solid #D4D4D4; }
        #zone1-viewport { position: absolute; top: 0px; left: 0px; width: 1020px; height: 506px; background-color: #000000; overflow: hidden; }
        .view-panel { display: none; width: 1020px; height: 506px; position: absolute; top: 0; left: 0; background: #000000; padding: 10px 14px; flex-direction: column; }

        .status-header { height: 42px; display: flex; justify-content: space-between; align-items: center; border-bottom: 1px solid #D4D4D4; padding-bottom: 4px; margin-bottom: 8px; flex-shrink: 0; }
        .header-title { font-size: 18px; font-weight: bold; color: #FFFFFF; letter-spacing: 0.5px; }
        .net-status { font-size: 14px; color: #00FF00; font-weight: bold; }

        .cols-2 { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; flex-grow: 1; height: 436px; }
        .col-box { display: flex; flex-direction: column; justify-content: flex-start; gap: 10px; height: 100%; }

        .card { background-color: #000000; border: 1px solid #D4D4D4; padding: 10px 12px; }
        .card-grow { flex-grow: 1; display: flex; flex-direction: column; justify-content: center; }
        .card-title { font-size: 12px; color: #D4D4D4; font-weight: bold; border-bottom: 1px solid #444444; padding-bottom: 4px; margin-bottom: 8px; text-transform: uppercase; }

        .xl-val { font-size: 40px; font-weight: bold; color: #FFFFFF; }
        .placeholder-box { text-align: center; padding: 18px; border: 1px dashed #666666; }
        .placeholder-title { font-size: 20px; font-weight: bold; color: #FFFFFF; margin-bottom: 10px; }
        .placeholder-text { font-size: 14px; color: #D4D4D4; line-height: 1.5; }

        .btn-action { width: 100%; height: 44px; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 15px; font-weight: bold; cursor: pointer; }
        .btn-action:active { background-color: #FFFFFF; color: #000000; }
        .btn-opt-active { background-color: #005500 !important; border: 2px solid #00FF00 !important; color: #FFFFFF !important; }
        .btn-danger { background-color: #440000; border-color: #FF4444; }

        .info-line { display: flex; justify-content: space-between; font-size: 14px; padding: 7px 0; border-bottom: 1px solid #222222; }
        .err-box { padding: 12px; border: 1px solid #D4D4D4; font-size: 15px; font-weight: bold; text-align: center; }
        .err-ok { background-color: #003300; color: #00FF00; border-color: #00FF00; }
        .err-bad { background-color: #550000; color: #FFFFFF; border-color: #FF0000; }

        @keyframes hbPulse { 0%, 100% { opacity: 1.0; } 50% { opacity: 0.15; } }
        .hb-dot { color: #00FF00; font-size: 18px; margin-right: 6px; animation: hbPulse 1.2s infinite; }

        #zone2 { position: absolute; top: 508px; left: 0px; width: 1020px; height: 88px; background-color: #000000; display: flex; align-items: center; border-top: 2px solid #D4D4D4; padding: 0 4px; z-index: 200; overflow: hidden; }
        .btn { height: 74px; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 13px; font-weight: bold; display: flex; justify-content: center; align-items: center; cursor: pointer; }
        .btn:active { background-color: #FFFFFF; color: #000000; }
        .btn-home { width: 110px; background-color: #444444; margin-right: 4px; flex-shrink: 0; }
        .btn-pfeil { width: 52px; flex-shrink: 0; font-size: 16px; }
        .carousel-container { width: 786px; height: 74px; display: flex; gap: 4px; overflow: hidden; margin: 0 4px; }
        .btn-tab { width: 127px; height: 74px; flex-shrink: 0; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 13px; font-weight: bold; display: flex; justify-content: center; align-items: center; text-align: center; padding: 4px; cursor: pointer; }
        .btn-tab-active { border-bottom: 4px solid #00FF00 !important; background-color: #111111; }
    </style>
</head>
<body>
<div id="viewport">
    <div id="zone1-viewport">

        <div id="view-seite1" class="view-panel" style="display: flex;">
            <div class="status-header">
                <span class="header-title">)rawliteral" SLAVE_DISPLAY_NAME R"rawliteral( - SEITE 1</span>
                <span>
                    <span id="h-ws-hb" class="hb-dot">&#9679;</span>
                    <span class="net-status" id="net-ind-1">VERBINDET...</span>
                </span>
            </div>
            <div class="cols-2">
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 1 &ndash; LINKE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">SEITE 1 &ndash; HAUPTANSICHT</div>
                            <p class="placeholder-text">
                                Leere Platzhalter-Seite der Slave-Kopiervorlage.<br><br>
                                Hier k&ouml;nnen sp&auml;ter Sensorwerte, Tankst&auml;nde oder Status-Karten eingef&uuml;gt werden.
                            </p>
                        </div>
                    </div>
                </div>
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 1 &ndash; RECHTE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">STEUERUNG &amp; AKTOREN</div>
                            <p class="placeholder-text">
                                Hier k&ouml;nnen Buttons, Stepper (+/-) oder Relais-Schalter platziert werden.<br><br>
                                &Uuml;ber <b>SYSTEM 2</b> kann dieser Slave jederzeit per OTA mit neuer Firmware bespielt werden.
                            </p>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <div id="view-seite2" class="view-panel">
            <div class="status-header">
                <span class="header-title">)rawliteral" SLAVE_DISPLAY_NAME R"rawliteral( - SEITE 2</span>
                <span class="net-status">PLATZHALTER</span>
            </div>
            <div class="cols-2">
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 2 &ndash; LINKE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">SEITE 2 &ndash; ZUSATZFUNKTIONEN</div>
                            <p class="placeholder-text">
                                Leere Unterseite f&uuml;r Timer, Automatik-Regeln oder erweiterte Sensor-Details.<br><br>
                                Datei zum Bearbeiten: <b>slave_web_html.h</b>
                            </p>
                        </div>
                    </div>
                </div>
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 2 &ndash; RECHTE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">PARAMETER &amp; SCHWELLWERTE</div>
                            <p class="placeholder-text">
                                Weitere Seiten lassen sich jederzeit durch Erg&auml;nzen eines <code>&lt;div class="view-panel"&gt;</code> und eines Eintrags in <code>MODULE_NAMES / MODULE_TABS</code> hinzuf&uuml;gen.
                            </p>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <div id="view-seite3" class="view-panel">
            <div class="status-header">
                <span class="header-title">)rawliteral" SLAVE_DISPLAY_NAME R"rawliteral( - SEITE 3</span>
                <span class="net-status">PLATZHALTER</span>
            </div>
            <div class="cols-2">
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 3 &ndash; LINKE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">SEITE 3 &ndash; RESERVE / ERWEITERUNG</div>
                            <p class="placeholder-text">
                                Dritte leere Platzhalter-Seite f&uuml;r optionale Zusatzfunktionen oder Statistik-Werte.
                            </p>
                        </div>
                    </div>
                </div>
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SEITE 3 &ndash; RECHTE SPALTE</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">HINWEIS ZUR ERWEITERUNG</div>
                            <p class="placeholder-text">
                                Alle Systemfunktionen (Diagnose, Uhrzeit, OTA-Flasher, Telegram-Test, NVS-Reset &amp; Reboot) stehen fest auf <b>SYSTEM 1</b> und <b>SYSTEM 2</b> bereit.
                            </p>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <div id="view-system1" class="view-panel">
            <div class="status-header">
                <span class="header-title">SYSTEM 1 - DIAGNOSE</span>
                <span class="net-status">ESP-NOW: AKTIV (CH 1)</span>
            </div>
            <div class="cols-2">
                <div class="col-box">
                    <div class="card">
                        <div class="card-title">MODUL FEHLERSTATUS ()rawliteral" SLAVE_MODUL_TAG R"rawliteral()</div>
                        <div class="err-box err-ok" id="s1-err-box">Kein Fehler (Code 0)</div>
                        <div class="info-line" style="margin-top:6px;"><span>Modul-Tag:</span><span>)rawliteral" SLAVE_MODUL_TAG R"rawliteral(</span></div>
                        <div class="info-line" style="border-bottom:none;"><span>Status-Text:</span><span id="s1-status-txt">Vorlage bereit</span></div>
                    </div>
                    <div class="card">
                        <div class="card-title">HARDWARE-KONFIGURATION</div>
                        <div class="info-line"><span>Ziel-MCU:</span><span>)rawliteral" SLAVE_HW_ARCH R"rawliteral(</span></div>
                        <div class="info-line" style="border-bottom:none;"><span>mDNS-Host:</span><span>http://)rawliteral" SLAVE_MDNS_HOST R"rawliteral(.local</span></div>
                    </div>
                    <div class="card card-grow">
                        <div class="card-title">WLAN- &amp; NETZWERK-VERBINDUNG</div>
                        <div class="info-line"><span>Aktives WLAN:</span><span><!-- INJECT_SSID --></span></div>
                        <div class="info-line" style="border-bottom:none;"><span>IP-Adresse:</span><span id="s2-ip">--.--.--.--</span></div>
                    </div>
                </div>

                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">SYSTEMZEIT (MASTER-SYNC / EUROPE-BERLIN)</div>
                        <div class="xl-val" style="font-size:44px; text-align:center; padding:24px 0;" id="s1-clock">--:--:--</div>
                        <p style="font-size:13px; color:#D4D4D4; text-align:center; line-height:1.45;">
                            Die Systemzeit wird automatisch &uuml;ber den 12-Byte ESP-NOW TimeSync-Broadcast vom Master synchronisiert.
                        </p>
                    </div>
                </div>
            </div>
        </div>

        <div id="view-system2" class="view-panel">
            <div class="status-header">
                <span class="header-title">SYSTEM 2 - EINSTELLUNGEN &amp; SYSTEM</span>
                <span class="net-status">)rawliteral" SLAVE_FIRMWARE_REV R"rawliteral(</span>
            </div>
            <div class="cols-2">
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">PLATZHALTER SYSTEM-PARAMETER</div>
                        <div class="placeholder-box">
                            <div class="placeholder-title">MODUL-KONFIGURATION</div>
                            <p class="placeholder-text">
                                Hier k&ouml;nnen sp&auml;ter Kalibrierungs-Offsets, Grenzwerte oder Timer-Parameter des Slaves platziert werden.
                            </p>
                        </div>
                    </div>
                    <div class="card">
                        <div class="card-title" id="ota-title">OTA FIRMWARE-UPDATE (.BIN)</div>
                        <div style="display:flex; gap:6px; align-items:center;">
                            <input type="password" id="ota-pin" maxlength="6" placeholder="OTA-PIN" style="width:92px; height:40px; background:#000; color:#FFF; border:1px solid #D4D4D4; border-radius:4px; text-align:center; font-size:15px;">
                            <input type="file" id="ota-file" accept=".bin" style="flex:1; color:#D4D4D4; font-size:12px;">
                            <button class="btn-action" style="width:95px; height:40px; font-size:14px;" onclick="startOtaUpload()">FLASH</button>
                        </div>
                    </div>
                </div>

                <div class="col-box">
                    <div class="card">
                        <div class="card-title">TELEGRAM ALARM-BOT</div>
                        <button class="btn-action" style="height:44px;" onclick="sendCmd('tg_test',1)">TELEGRAM SAMMELTEST SENDEN</button>
                    </div>
                    <div class="card">
                        <div class="card-title">ENTWICKLUNG / WARTUNGS-WLAN</div>
                        <button class="btn-action" id="btn-test-mode" style="height:44px;" onclick="toggleTestMode()">TESTBETRIEB / WARTUNGS-WLAN: AUS</button>
                    </div>
                    <div class="card">
                        <div class="card-title">WERKSEINSTELLUNGEN (CONFIG)</div>
                        <button class="btn-action" style="height:44px;" onclick="if(confirm('Alle NVS-Werte auf Werkseinstellungen zuruecksetzen?')) sendCmd('reset_defaults',1)">DEFAULTS AUS CONFIG LADEN</button>
                    </div>
                    <div class="card card-grow">
                        <div class="card-title">SYSTEMSTEUERUNG</div>
                        <button class="btn-action btn-danger" style="height:44px;" onclick="if(confirm('ESP32 wirklich neu starten?')) sendCmd('reboot',1)">ESP32 NEUSTART AUSL&Ouml;SEN</button>
                    </div>
                </div>
            </div>
        </div>

    </div>

    <div id="zone2">
        <button class="btn btn-home" onclick="triggerHomeButton()">HOME</button>
        <button class="btn btn-pfeil" onclick="scrollCarousel(-1)">&#9664;</button>
        <div class="carousel-container" id="carousel-wrapper"></div>
        <button class="btn btn-pfeil" onclick="scrollCarousel(1)">&#9654;</button>
    </div>
</div>

<script>
    const MODULE_NAMES = ["SEITE 1", "SEITE 2", "SEITE 3", "SYSTEM 1", "SYSTEM 2"];
    const MODULE_TABS  = ["seite1",  "seite2",  "seite3",  "system1",  "system2"];
    const CAROUSEL_VISIBLE_TABS = 6;

    let currentTab = "seite1";
    let karussellStartIndex = 0;
    let websocket, heartbeatTimer, watchdogTimer;
    let geladeneSSID = "<!-- INJECT_SSID -->";
    let testMode = false;

    function initWebSocket() {
        let proto = (window.location.protocol === "https:") ? "wss://" : "ws://";
        websocket = new WebSocket(proto + window.location.host + "/ws");
        websocket.onopen = () => {
            setOnlineStatus(true);
            websocket.send(JSON.stringify({action: "get_status"}));
            heartbeatTimer = setInterval(() => {
                if (websocket && websocket.readyState === WebSocket.OPEN) {
                    websocket.send(JSON.stringify({action: "ping"}));
                    clearTimeout(watchdogTimer);
                    watchdogTimer = setTimeout(() => setOnlineStatus(false), 1800);
                }
            }, 2000);
        };
        websocket.onclose = () => {
            clearInterval(heartbeatTimer);
            setOnlineStatus(false);
            setTimeout(initWebSocket, 2000);
        };
        websocket.onmessage = (e) => {
            let d = JSON.parse(e.data);
            if (d.status === "pong") { clearTimeout(watchdogTimer); return; }
            updateUI(d);
        };
    }

    function setOnlineStatus(online) {
        let el = document.getElementById("net-ind-1");
        if (el) {
            el.innerText = online ? geladeneSSID : "OFFLINE";
            el.style.color = online ? "#00FF00" : "#FF0000";
        }
        let hb = document.getElementById("h-ws-hb");
        if (hb) {
            hb.style.color = online ? "#00FF00" : "#FF0000";
            hb.style.animation = online ? "hbPulse 1.2s infinite" : "none";
        }
    }

    function updateUI(d) {
        if (d.sw && d.sw.length >= 6) {
            testMode = !!d.sw[5];
            let tBtn = document.getElementById("btn-test-mode");
            if (tBtn) {
                tBtn.innerText = testMode ? "TESTBETRIEB / WARTUNGS-WLAN: AKTIV" : "TESTBETRIEB / WARTUNGS-WLAN: AUS";

                tBtn.className = testMode ? "btn-action btn-opt-active" : "btn-action";
            }
        }
        if (d.err !== undefined) {
            let eb = document.getElementById("s1-err-box");
            if (eb) {
                eb.innerText = (d.err === 0) ? "Kein Fehler (Code 0)" : ("Fehler Code " + d.err);
                eb.className = (d.err === 0) ? "err-box err-ok" : "err-box err-bad";
            }
        }
        if (d.txt !== undefined) {
            let stEl = document.getElementById("s1-status-txt");
            if (stEl) stEl.innerText = d.txt;
        }
        if (d.ip !== undefined) {
            let ipEl = document.getElementById("s2-ip");
            if (ipEl) ipEl.innerText = d.ip;
        }
    }

    function sendCmd(cmd, val) {
        if (websocket && websocket.readyState === WebSocket.OPEN) {
            websocket.send(JSON.stringify({action: "cmd", cmd: cmd, val: val}));
        }
    }

    function toggleTestMode() {
        sendCmd("test_mode", testMode ? 0 : 1);
    }

    function switchTab(tabId) {
        currentTab = tabId;
        document.querySelectorAll(".view-panel").forEach(p => p.style.display = "none");
        let target = document.getElementById("view-" + tabId);
        if (target) target.style.display = "flex";
        renderCarousel();
    }

    function renderCarousel() {
        let wrapper = document.getElementById("carousel-wrapper");
        wrapper.innerHTML = "";
        for (let i = 0; i < CAROUSEL_VISIBLE_TABS; i++) {
            let idx = karussellStartIndex + i;
            if (idx < MODULE_NAMES.length) {
                let btn = document.createElement("button");
                btn.className = "btn-tab";
                btn.innerText = MODULE_NAMES[idx];
                btn.onclick = () => switchTab(MODULE_TABS[idx]);
                if (MODULE_TABS[idx] === currentTab) btn.classList.add("btn-tab-active");
                wrapper.appendChild(btn);
            }
        }
    }

    function scrollCarousel(dir) {
        if (dir === -1 && karussellStartIndex > 0) {
            karussellStartIndex = Math.max(0, karussellStartIndex - CAROUSEL_VISIBLE_TABS);
        } else if (dir === 1 && (karussellStartIndex + CAROUSEL_VISIBLE_TABS) < MODULE_NAMES.length) {
            karussellStartIndex += CAROUSEL_VISIBLE_TABS;
        }
        renderCarousel();
    }

    function triggerHomeButton() {
        karussellStartIndex = 0;
        switchTab("seite1");
    }

    function startOtaUpload() {
        let pin = document.getElementById("ota-pin").value.trim();
        let fileInput = document.getElementById("ota-file");
        let titleEl = document.getElementById("ota-title");
        if (pin.length < 4) { alert("Bitte gueltige ADMIN_OTA_PIN eingeben!"); return; }
        if (!fileInput.files || fileInput.files.length === 0) { alert("Bitte eine .bin Firmware-Datei auswaehlen!"); return; }

        let file = fileInput.files[0];
        let xhr = new XMLHttpRequest();
        xhr.open("POST", "/ota", true);
        xhr.setRequestHeader("X-OTA-Pin", pin);

        xhr.upload.onprogress = (e) => {
            if (e.lengthComputable && titleEl) {
                let pct = Math.round((e.loaded / e.total) * 100);
                titleEl.innerText = "OTA UPLOAD: " + pct + " %";
                titleEl.style.color = "#FFFF00";
            }
        };
        xhr.onload = () => {
            if (xhr.status === 200) {
                if (titleEl) { titleEl.innerText = "OTA ERFOLGREICH! NEUSTART..."; titleEl.style.color = "#00FF00"; }
                setTimeout(() => location.reload(), 4000);
            } else {
                if (titleEl) { titleEl.innerText = "OTA FEHLER (" + xhr.status + "): " + xhr.responseText; titleEl.style.color = "#FF0000"; }
            }
        };
        xhr.onerror = () => {
            if (titleEl) { titleEl.innerText = "OTA VERBINDUNGSFEHLER!"; titleEl.style.color = "#FF0000"; }
        };
        xhr.send(file);
    }

    window.addEventListener("load", () => {
        renderCarousel();
        initWebSocket();
        setInterval(() => {
            let el = document.getElementById("s1-clock");
            if (el) el.innerText = new Date().toLocaleTimeString("de-DE");
        }, 1000);
    });
</script>
</body>
</html>
)rawliteral";

#endif // SLAVE_WEB_HTML_H



