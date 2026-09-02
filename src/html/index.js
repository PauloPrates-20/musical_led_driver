const devRoute = "192.168.4.1";
const url = "http://" + (devRoute ?? "127.0.0.1") + "/";

const modes = {
    default: {
        text: "default",
        minInterval: 10,
        bright: true,
        hue: false,
    },
    red: {
        text: "red",
        bright: true,
        hue: false,
    },
    green: {
        text: "green",
        bright: true,
        hue: false,
    },
    blue: {
        text: "blue",
        bright: true,
        hue: false,
    },
    white: {
        text: "white",
        bright: true,
        hue: false,
    },
    rgb: {
        text: "rgb",
        minInterval: 10,
        bright: true,
        hue: false,
    },
    hue: {
        text: "hue",
        bright: true,
        hue: true,
    },
    music: {
        text: "music",
        bright: true,
        hue: false,
    },
    off: {
        text: "off",
        bright: false,
        hue: false,
        off: true,
    },
};

let mode = modes.default;
const buttons = document.getElementsByClassName("func-button");
const currFunc = document.getElementById("curr-func");
const hueSlider = document.getElementById("hue-info");
const r = document.getElementById("r-hue");
const g = document.getElementById("g-hue");
const b = document.getElementById("b-hue");
const bright = document.getElementById("bright");
const interval = document.getElementById("interval");
const brightSlider = document.getElementById("bright-slider");
const intervalSlider = document.getElementById("interval-slider");
const controlDiv = document.getElementById("control");

function setActive(index) {
    for (let i = 0; i < buttons.length; i++) {
        i == index ? buttons[i].classList.add("button-active") : buttons[i].classList.remove("button-active");
    }
}

function checkMode() {
    currFunc.textContent = mode.text.toUpperCase();
    !mode.off? controlDiv.classList.remove("hidden") : controlDiv.classList.add("hidden");
    mode.bright? brightSlider.classList.remove("hidden") : brightSlider.classList.add("hidden");
    mode.hue? hueSlider.classList.remove("hidden") : hueSlider.classList.add("hidden");
    interval.min = mode.minInterval ?? 0;
    interval.value = Math.max(interval.value, (mode.minInterval ?? 0));
    document.getElementById(interval.id + "-val").textContent = interval.value + " ms";
    updateSlider(interval);
}

for (let i = 0; i < buttons.length; i++) {
    const button = buttons[i];
    button.addEventListener('click', function () {
        setActive(i);
        mode = modes[this.id];
        checkMode();

        try {
            fetch(url + "mode?val=" + i);
        } catch (e) { }
    });
}

function updateSlider(slider) {
    const percent = (slider.value - slider.min) / (slider.max - slider.min) * 100;

    slider.style.background = `
        linear-gradient(
            to right,
            #A855F7 0%,
            #EC4899 ${percent / 2}%,
            #22D3EE ${percent}%,
            var(--surface-2) ${percent}%,
            var(--surface-2) 100%
        )
    `;
}

function rgbSliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value;

    try {
        fetch(url + "rgb?color=" + this.id.replace("-hue", "") + "&val=" + this.value);
    } catch (e) { }
}

function intervalSliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value + " ms";

    try {
        fetch(url + "interval?val=" + this.value);
    } catch (e) { }
}

function brightnessSliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value + "%";

    try {
        fetch(url + "brightness?val=" + this.value);
    } catch (e) { }
}

r.addEventListener('input', rgbSliderEvent);
updateSlider(r);
g.addEventListener('input', rgbSliderEvent);
updateSlider(g);
b.addEventListener('input', rgbSliderEvent);
updateSlider(b);
bright.addEventListener('input', brightnessSliderEvent);
updateSlider(bright);
interval.addEventListener('input', intervalSliderEvent);
updateSlider(interval);

async function loadData() {
    try {
        const value = await (await fetch(url + "interval")).text();
        interval.value = value;
        document.getElementById(interval.id + "-val").textContent = value + " ms";
        updateSlider(interval);
    } catch(e) {}

    try {
        const value = await (await fetch(url + "brightness")).text();
        bright.value = value;
        document.getElementById(bright.id + "-val").textContent = value + "%";
        updateSlider(bright);
    } catch(e) {}

    try {
        const value = await (await fetch(url + "mode")).text();
        mode = modes[buttons[value].id];
        setActive(value);
        checkMode();
    } catch(e) {}

    try {
        const value = await (await fetch(url + "rgb?color=r")).text();
        r.value = value;
        document.getElementById(r.id + "-val").textContent = value;
        updateSlider(r);
    } catch(e) {}

    try {
        const value = await (await fetch(url + "rgb?color=g")).text();
        g.value = value;
        document.getElementById(g.id + "-val").textContent = value;
        updateSlider(g);
    } catch(e) {}

    try {
        const value = await (await fetch(url + "rgb?color=b")).text();
        b.value = value;
        document.getElementById(b.id + "-val").textContent = value;
        updateSlider(b);
    } catch(e) {}
}

loadData();