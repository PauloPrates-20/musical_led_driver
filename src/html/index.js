const modes = {
    default: "default",
    red: "red",
    green: "green",
    blue: "blue",
    white: "white",
    rgb: "rgb",
    music: "music",
    off: "off",
};

let mode = modes.default;
const buttons = document.getElementsByClassName("func-button");
const currFunc = document.getElementById("curr-func");
const hueSlider = document.getElementById("hue");
const r = document.getElementById("r-hue");
const g = document.getElementById("g-hue");
const b = document.getElementById("b-hue");
const bright = document.getElementById("bright");
const interval = document.getElementById("interval");

function setActive(index) {
    for (let i = 0; i < buttons.length; i++) {
        i == index ? buttons[i].classList.add("button-active") : buttons[i].classList.remove("button-active");
    }
}

for (let i = 0; i < buttons.length; i++) {
    const button = buttons[i];
    button.addEventListener('click', function () {
        setActive(i);
        mode = modes[this.id];
        currFunc.textContent = mode.toUpperCase();
        mode != modes["rgb"] ? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden");
        try {
            fetch("/mode/" + i);
        } catch(e) {}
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
}

function intervalSliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value + " ms";
    try {
        fetch("/interval?val=" + this.value);
    } catch(e) {}
}

function brightnessSliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value + "%";
    try {
        fetch("/brightness?val=" + this.value);
    } catch(e) {}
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

try {
    fetch("/interval")
        .then(res => res.text())
        .then(value => {
            interval.value = value;
            document.getElementById(interval.id + "-val").textContent = value + " ms";
            updateSlider(interval);
        });
} catch(e) {}

try {
    fetch("/mode")
        .then(res => res.text())
        .then(value => {
            mode = modes[buttons[value].id];
            setActive(value);
            currFunc.textContent = mode.toUpperCase();
            mode != modes["rgb"] ? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden");
        });
} catch(e) {}