#include "web.h"
#include "storage.h"
#include "musical_rgb.h"
#include <string>

extern MusicalRGB rgb;
AsyncWebServer server(80);
RGBConfig rgbConfig{};

static void updateRGBConfig(bool save = true) {
    rgbConfig.r = rgb.getRedHue();
    rgbConfig.g = rgb.getGreenHue();
    rgbConfig.b = rgb.getBlueHue();
    rgbConfig.brightness = rgb.getBrightness();
    rgbConfig.interval = rgb.getInterval();
    rgbConfig.mode = rgb.getMode();

    if(save) {
        Storage::saveRGBConfig(rgbConfig);
    }
}

void handleRoot(AsyncWebServerRequest *req) {
    updateRGBConfig(false);
    const char *html = R"(<!DOCTYPE html><html lang="en"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0"><title>RGBass</title></head><body><aside id="func-panel"><h3>MODES</h3><div class="button-container"><button id="default" class="func-button button-active">DEFAULT</button><button id="rgb" class="func-button">RGB</button><button id="hue" class="func-button">HUE</button><button id="red" class="func-button">RED</button><button id="green" class="func-button">GREEN</button><button id="blue" class="func-button">BLUE</button><button id="white" class="func-button">WHITE</button><button id="music" class="func-button">MUSIC</button><button id="off" class="func-button">OFF</button></div></aside><main id="info"><div id="mode-info"><h3>CURRENT MODE</h3><div id="curr-func-border"><p id="curr-func">DEFAULT</p></div></div><div id="control"><h3>CONTROL</h3><div id="bright-slider"><p class="slider-label"> BRIGHTNESS <input type="range" min="0" max="100" value="100" class="slider" name="bright" id="bright" /><span id="bright-val">100%</span></p></div><div id="interval-slider"><p class="slider-label"> INTERVAL <input type="range" min="10" max="250" value="10" class="slider" name="interval" id="interval" /><span id="interval-val">10 ms</span></p></div><div id="hue-info" class="hidden"><h4>HUE</h4><div><p class="slider-label"> R <input class="slider" type="range" name="r-hue" id="r-hue" value="127" min="0" max="255" /><span id="r-hue-val">127</span></p><p class="slider-label"> G <input class="slider" type="range" name="g-hue" id="g-hue" value="127" min="0" max="255" /><span id="g-hue-val">127</span></p><p class="slider-label"> B <input class="slider" type="range" name="b-rue" id="b-hue" value="127" min="0" max="255" /><span id="b-hue-val">127</span></p></div></div></div></main><style>*{box-sizing:border-box;}body{display:flex;width:100%;background-color:var(--bg);margin:0;padding:0;color:var(--text);user-select:none;}h1,h2,h3,h4,h5,h6{color:var(--cyan);}:root{--bg:#0b1120;--surface:#111827;--surface-2:#141c2b;--border:#243244;--text:#f8fafc;--text-secondary:#93a3b8;--cyan:#22d3ee;--cyan-hover:#06b6d4;--blue:#16283a;--purple:#a855f7;--pink:#ec4899;--green:#22c55e;--red:#ef4444;--yellow:#facc15;--rgb-gradient:linear-gradient(90deg,var(--purple),var(--pink),var(--cyan),var(--cyan-hover));--button-shadow:0 0 8px var(--cyan),0 0 18px var(--cyan-hover);--glow:0 0 5px var(--cyan);}.func-button{min-width:90%;border-radius:5px;padding:12px 24px 12px 24px;background-color:var(--surface-2);border-color:var(--border);color:var(--text);text-align:left;}.func-button:hover{cursor:pointer;background-color:#172135;border-color:var(--cyan-hover);}.button-active{background-color:var(--blue);border-color:var(--cyan);box-shadow:var(--button-shadow)}.button-container{display:flex;flex-direction:column;justify-content:center;align-items:flex-start;gap:5px;}#func-panel{width:15%;padding:0 15px;height:100vh;position:relative;border-right:solid 1px var(--cyan);box-shadow:var(--glow);}#info{width:80%;padding:0 15px;}#mode-info{padding-bottom:25px;border-bottom:solid 1px var(--cyan);box-shadow:0 4px 2px -2px var(--cyan);}#curr-func-border{max-width:100px;padding:0 10px;position:relative;box-sizing:border-box;color:var(--cyan);background:var(--bg);background-clip:padding-box;border:solid 2px transparent;border-radius:30px;&:before{content:'';position:absolute;top:0;right:0;bottom:0;left:0;z-index:-1;margin:-2px;border-radius:inherit;background:var(--rgb-gradient);box-shadow:var(--glow);}}#curr-func{color:var(--cyan);text-align:center;}.slider-label{color:var(--text-secondary)}[id$="-val"]{border:solid 1px var(--cyan-hover);padding:5px 12px;border-radius:5px;box-shadow:var(--glow);color:var(--text);margin:0 5px;}.slider{-webkit-appearance:none;appearance:none;height:8px;width:250px;border-radius:999px;background:var(--surface-2);}.slider::-webkit-slider-runnable-track{height:8px;background:transparent;}.slider::-webkit-slider-thumb{-webkit-appearance:none;appearance:none;width:18px;height:18px;margin-top:-5px;border-radius:50%;background:var(--cyan);box-shadow:var(--glow);}.hidden{display:none;}@media screen and (max-width:719px){body{flex-direction:column;width:100%;}#func-panel{width:calc(100% - 1px);min-height:fit-content;height:fit-content;padding:15px;padding-top:0;border:none;border-bottom:solid 1px var(--cyan);box-shadow:var(--glow);}.button-container{flex-direction:row;align-items:flex-start;justify-content:flex-start;width:100%;overflow-x:scroll;overflow-y:hidden;scrollbar-width:none;}.func-button{min-width:fit-content;width:100%;}#info{width:100%;}}@media screen and (max-width:480px){.slider{width:200px;}}@media screen and (max-width:420px){.slider{width:150px;}}@media screen and (max-width:365px){.slider{width:100px;}}</style><script> const dev = false; const modes = { default: { text: "default", minInterval: 10, bright: true, hue: false, }, red: { text: "red", bright: true, hue: false, }, green: { text: "green", bright: true, hue: false, }, blue: { text: "blue", bright: true, hue: false, }, white: { text: "white", bright: true, hue: false, }, rgb: { text: "rgb", minInterval: 10, bright: true, hue: false, }, hue: { text: "hue", bright: true, hue: true, }, music: { text: "music", bright: true, hue: false, }, off: { text: "off", bright: false, hue: false, off: true, }, }; let mode = modes.default; const buttons = document.getElementsByClassName("func-button"); const currFunc = document.getElementById("curr-func"); const hueSlider = document.getElementById("hue-info"); const r = document.getElementById("r-hue"); const g = document.getElementById("g-hue"); const b = document.getElementById("b-hue"); const bright = document.getElementById("bright"); const interval = document.getElementById("interval"); const brightSlider = document.getElementById("bright-slider"); const intervalSlider = document.getElementById("interval-slider"); const controlDiv = document.getElementById("control"); function setActive(index) { for (let i = 0; i < buttons.length; i++) { i == index ? buttons[i].classList.add("button-active") : buttons[i].classList.remove("button-active"); } } function checkMode() { currFunc.textContent = mode.text.toUpperCase(); !mode.off ? controlDiv.classList.remove("hidden") : controlDiv.classList.add("hidden"); mode.bright ? brightSlider.classList.remove("hidden") : brightSlider.classList.add("hidden"); mode.hue ? hueSlider.classList.remove("hidden") : hueSlider.classList.add("hidden"); interval.min = mode.minInterval ?? 0; interval.value = Math.max(interval.value, (mode.minInterval ?? 0)); document.getElementById(interval.id + "-val").textContent = interval.value + " ms"; updateSlider(interval); } for (let i = 0; i < buttons.length; i++) { const button = buttons[i]; button.addEventListener('click', function () { setActive(i); mode = modes[this.id]; checkMode(); if (!dev) { try { fetch("/mode?val=" + i); } catch (e) { } } }); } function updateSlider(slider) { const percent = (slider.value - slider.min) / (slider.max - slider.min) * 100; slider.style.background = ` linear-gradient( to right, #A855F7 0%, #EC4899 ${percent / 2}%, #22D3EE ${percent}%, var(--surface-2) ${percent}%, var(--surface-2) 100% ) `; } function rgbSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value; if (!dev) { try { fetch("/rgb?color=" + this.id.replace("-hue", "") + "&val=" + this.value); } catch (e) { } } } function intervalSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value + " ms"; if (!dev) { try { fetch("/interval?val=" + this.value); } catch (e) { } } } function brightnessSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value + "%"; if (!dev) { try { fetch("/brightness?val=" + this.value); } catch (e) { } } } r.addEventListener('input', rgbSliderEvent); updateSlider(r); g.addEventListener('input', rgbSliderEvent); updateSlider(g); b.addEventListener('input', rgbSliderEvent); updateSlider(b); bright.addEventListener('input', brightnessSliderEvent); updateSlider(bright); interval.addEventListener('input', intervalSliderEvent); updateSlider(interval); if (!dev) { try { fetch("/interval") .then(res => res.text()) .then(value => { interval.value = value; document.getElementById(interval.id + "-val").textContent = value + " ms"; updateSlider(interval); }); } catch (e) { } try { fetch("/brightness") .then(res => res.text()) .then(value => { bright.value = value; document.getElementById(bright.id + "-val").textContent = value + "%"; updateSlider(bright); }); } catch (e) { } try { fetch("/mode") .then(res => res.text()) .then(value => { mode = modes[buttons[value].id]; setActive(value); checkMode(); }); } catch (e) { } try { fetch("/rgb?color=r") .then(res => res.text()) .then(value => { r.value = value; document.getElementById(r.id + "-val").textContent = value; updateSlider(r); }); fetch("/rgb?color=g") .then(res => res.text()) .then(value => { g.value = value; document.getElementById(g.id + "-val").textContent = value; updateSlider(g); }); fetch("/rgb?color=b") .then(res => res.text()) .then(value => { b.value = value; document.getElementById(b.id + "-val").textContent = value; updateSlider(b); }); } catch (e) { } } </script></body></html>)";

    req->send(200, "text/html", html);
}

void handleInterval(AsyncWebServerRequest *req) {
    if(req->hasParam("val")) {
        uint8_t val = atoi(req->getParam("val")->value().c_str());
        rgb.setInterval(val);
        updateRGBConfig();
        req->send(200);
    } else {
        char buffer[4];
        itoa(rgb.getInterval(), buffer, 10);
        req->send(200, "text/plain", buffer);
    }
}

void handleMode(AsyncWebServerRequest *req) {
    if(req->hasParam("val")) {
        int mode = atoi(req->getParam("val")->value().c_str());
        rgb.reset();
        (mode < 0 || mode >= MODE_COUNT)? rgb.setMode(MODE_IDLE) : rgb.setMode((ControllerModes)mode);
        updateRGBConfig();
        req->send(200);
        return;
    }
    
    char buffer[3];
    itoa(rgb.getMode(), buffer, 10);
    req->send(200, "text/plain", buffer);
}

void handleRGB(AsyncWebServerRequest *req) {
    if(req->hasParam("color")) {
        char color = req->getParam("color")->value().charAt(0);
        if(req->hasParam("val")) {
            uint8_t val = atoi(req->getParam("val")->value().c_str());
            switch(color) {
                case 'r':
                    rgb.setRedHue(val);
                    break;
                case 'g':
                    rgb.setGreenHue(val);
                    break;
                case 'b':
                    rgb.setBlueHue(val);
                    break;
                default:
                    req->send(400);
                    return;
            }
            updateRGBConfig();
            req->send(200);
            return;
        }

        char buffer[4];
        switch(color) {
            case 'r':
                itoa(rgb.getRedHue(), buffer, 10);
                break;
            case 'g':
                itoa(rgb.getGreenHue(), buffer, 10);
                break;
            case 'b':
                itoa(rgb.getBlueHue(), buffer, 10);
                break;
            default:
                return;
        }
        req->send(200, "text/plain", buffer);
    }
}

void handleBrightness(AsyncWebServerRequest *req) {
    if(req->hasParam("val")) {
        float brightness = min(1.0f, (float)(atof(req->getParam("val")->value().c_str())/100.0));
        rgb.setBrightness(brightness);
        updateRGBConfig();
        req->send(200);
        return;
    }

    char buffer[4];
    itoa((int)(rgb.getBrightness()*100), buffer, 10);
    req->send(200, "text/plain", buffer);
}

void handleWiFi(AsyncWebServerRequest *req) {
    if(req->hasParam("ssid") && req->hasParam("passwd")) {
        Storage::saveWiFiConfig(req->getParam("ssid")->value().c_str(), req->getParam("passwd")->value().c_str());
        req->send(200);
        ESP.restart();
        return;
    }

    if(req->hasParam("q")) {
        char buffer[128];
        WiFiConfig wifi = Storage::getWiFiConfig();
        
        sprintf(buffer, "{\"ssid\": \"%s\", \"passwd\": \"%s\"}", wifi.ssid, wifi.passwd);
        req->send(200, "application/json", buffer);
        return;
    }

    Storage::clearWiFiConfig();
    req->send(200);
    ESP.restart();
}

void InitServer() {
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
    server.on("/", HTTP_GET, handleRoot);
    server.on("/interval", HTTP_GET, handleInterval);
    server.on("/mode", HTTP_GET, handleMode);
    server.on("/rgb", HTTP_GET, handleRGB);
    server.on("/brightness", HTTP_GET, handleBrightness);
    server.on("/wifi", HTTP_GET, handleWiFi);
    
    server.begin();
    Serial.println("Server started.");
}