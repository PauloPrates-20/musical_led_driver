#include "web.h"
#include <WiFi.h>
#include "rgb_controller.h"
#include <string>

WebServer server(80);

void handleRoot() {
    const char *html = R"(<!DOCTYPE html><html lang="en"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0"><title>MUSILED</title></head><body><aside id="func-panel"><h3>MODES</h3><div class="button-container"><button id="default" class="func-button button-active">DEFAULT</button><button id="red" class="func-button">RED</button><button id="green" class="func-button">GREEN</button><button id="blue" class="func-button">BLUE</button><button id="white" class="func-button">WHITE</button><button id="rgb" class="func-button">RGB</button><button id="music" class="func-button">MUSIC</button><button id="off" class="func-button">OFF</button></div></aside><main id="info"><div id="mode-info"><h3>CURRENT MODE</h3><div id="curr-func-border"><p id="curr-func">DEFAULT</p></div></div><div id="control"><h3>CONTROL</h3><div><p class="slider-label"> BRIGHTNESS <input type="range" min="0" max="100" value="100" class="slider" name="bright" id="bright" /><span id="bright-val">100%</span></p></div><div><p class="slider-label"> INTERVAL <input type="range" min="10" max="250" value="10" class="slider" name="interval" id="interval" /><span id="interval-val">10 ms</span></p></div><div id="hue" class="hidden"><h4>HUE</h4><div><p class="slider-label"> R <input class="slider" type="range" name="r-hue" id="r-hue" value="127" min="0" max="255" /><span id="r-hue-val">127</span></p><p class="slider-label"> G <input class="slider" type="range" name="g-hue" id="g-hue" value="127" min="0" max="255" /><span id="g-hue-val">127</span></p><p class="slider-label"> B <input class="slider" type="range" name="b-rue" id="b-hue" value="127" min="0" max="255" /><span id="b-hue-val">127</span></p></div></div></div></main><style>body{display:flex;box-sizing:border-box;width:100%;background-color:var(--bg);margin:0;padding:0;color:var(--text)}h1,h2,h3,h4,h5,h6{color:var(--cyan);}:root{--bg:#0b1120;--surface:#111827;--surface-2:#141c2b;--border:#243244;--text:#f8fafc;--text-secondary:#93a3b8;--cyan:#22d3ee;--cyan-hover:#06b6d4;--blue:#16283a;--purple:#a855f7;--pink:#ec4899;--green:#22c55e;--red:#ef4444;--yellow:#facc15;--rgb-gradient:linear-gradient(90deg,var(--purple),var(--pink),var(--cyan),var(--cyan-hover));--button-shadow:0 0 8px var(--cyan),0 0 18px var(--cyan-hover);--glow:0 0 5px var(--cyan);}.func-button{min-width:90%;border-radius:5px;padding:12px 24px 12px 24px;background-color:var(--surface-2);border-color:var(--border);color:var(--text);text-align:left;}.func-button:hover{cursor:pointer;background-color:#172135;border-color:var(--cyan-hover);}.button-active{background-color:var(--blue);border-color:var(--cyan);box-shadow:var(--button-shadow)}.button-container{display:flex;flex-direction:column;justify-content:center;align-items:flex-start;gap:5px;}#func-panel{width:15%;padding:0 15px;height:100vh;position:relative;border-right:solid 1px var(--cyan);box-shadow:var(--glow);}#info{width:80%;padding:0 15px;}#mode-info{padding-bottom:25px;border-bottom:solid 1px var(--cyan);box-shadow:0 4px 2px -2px var(--cyan);}#curr-func-border{max-width:100px;padding:0 10px;position:relative;box-sizing:border-box;color:var(--cyan);background:var(--bg);background-clip:padding-box;border:solid 2px transparent;border-radius:30px;&:before{content:'';position:absolute;top:0;right:0;bottom:0;left:0;z-index:-1;margin:-2px;border-radius:inherit;background:var(--rgb-gradient);box-shadow:var(--glow);}}#curr-func{color:var(--cyan);text-align:center;}.slider-label{color:var(--text-secondary)}[id$="-val"]{border:solid 1px var(--cyan-hover);padding:5px 12px;border-radius:5px;box-shadow:var(--glow);color:var(--text)}.slider{-webkit-appearance:none;appearance:none;height:8px;width:250px;border-radius:999px;background:var(--surface-2);}.slider::-webkit-slider-runnable-track{height:8px;background:transparent;}.slider::-webkit-slider-thumb{-webkit-appearance:none;appearance:none;width:18px;height:18px;margin-top:-5px;border-radius:50%;background:var(--cyan);box-shadow:var(--glow);}.hidden{display:none;}</style><script> const modes = { default: "default", red: "red", green: "green", blue: "blue", white: "white", rgb: "rgb", music: "music", off: "off", }; let mode = modes.default; const buttons = document.getElementsByClassName("func-button"); const currFunc = document.getElementById("curr-func"); const hueSlider = document.getElementById("hue"); const r = document.getElementById("r-hue"); const g = document.getElementById("g-hue"); const b = document.getElementById("b-hue"); const bright = document.getElementById("bright"); const interval = document.getElementById("interval"); function setActive(index) { for (let i = 0; i < buttons.length; i++) { i == index ? buttons[i].classList.add("button-active") : buttons[i].classList.remove("button-active"); } } for (let i = 0; i < buttons.length; i++) { const button = buttons[i]; button.addEventListener('click', function () { setActive(i); mode = modes[this.id]; currFunc.textContent = mode.toUpperCase(); mode != modes["rgb"] ? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden"); fetch("/mode/" + i); }); } function updateSlider(slider) { const percent = (slider.value - slider.min) / (slider.max - slider.min) * 100; slider.style.background = ` linear-gradient( to right, #A855F7 0%, #EC4899 ${percent / 2}%, #22D3EE ${percent}%, var(--surface-2) ${percent}%, var(--surface-2) 100% ) `; } function rgbSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value; } function intervalSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value + " ms"; fetch("/interval?val=" + this.value); } function brightnessSliderEvent() { updateSlider(this); document.getElementById(this.id + "-val").textContent = this.value + "%"; fetch("/brightness?val=" + this.value); } r.addEventListener('input', rgbSliderEvent); updateSlider(r); g.addEventListener('input', rgbSliderEvent); updateSlider(g); b.addEventListener('input', rgbSliderEvent); updateSlider(b); bright.addEventListener('input', brightnessSliderEvent); updateSlider(bright); interval.addEventListener('input', intervalSliderEvent); updateSlider(interval); fetch("/interval") .then(res => res.text()) .then(value => { interval.value = value; document.getElementById(interval.id + "-val").textContent = value + " ms"; updateSlider(interval); }); fetch("/mode") .then(res => res.text()) .then(value => { mode = modes[buttons[value].id]; setActive(value); currFunc.textContent = mode.toUpperCase(); mode != modes["rgb"] ? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden"); }); </script></body></html>)";
    server.send(200, "text/html", html);
}

void handleModeIdle() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_IDLE);
}

void handleModeRed() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_RED);
}

void handleModeGreen() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_GREEN);
}

void handleModeBlue() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_BLUE);
}

void handleModeWhite() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_WHITE);
}

void handleModeRGB() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_RGB);
}

void handleModeMusic() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_MUSIC);
}

void handleModeOff() {
    rgb.reset();
    rgb.setMode(ControllerModes::MODE_OFF);
}

void handleInterval() {
    if(server.hasArg("val")) {
        uint8_t val = atoi(server.arg("val").c_str());
        rgb.setInterval(val);
    } else {
        char buffer[4];
        itoa(rgb.getInterval(), buffer, 10);
        server.send(200, "text/plain", buffer);
    }
}

void handleMode() {
    char buffer[3];
    itoa(rgb.getMode(), buffer, 10);
    server.send(200, "text/plain", buffer);
}

void InitServer(const char *ssid, const char *password) {
    Serial.print("Connecting to WiFi ");
    Serial.print(ssid);
    WiFi.begin(ssid, password);
    while(!WiFi.status == WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("Connected!");

    server.on("/", handleRoot);
    server.on("/mode/0", handleModeIdle);
    server.on("/mode/1", handleModeRed);
    server.on("/mode/2", handleModeGreen);
    server.on("/mode/3", handleModeBlue);
    server.on("/mode/4", handleModeWhite);
    server.on("/mode/5", handleModeRGB);
    server.on("/mode/6", handleModeMusic);
    server.on("/mode/7", handleModeOff);
    server.on("/interval", handleInterval);
    server.on("/mode", handleMode);
    
    server.begin();
    Serial.println("Server started!");
}