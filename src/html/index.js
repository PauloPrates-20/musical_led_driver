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
    for(let i = 0; i < buttons.length; i++) {
        i == index? buttons[i].classList.add("button-active") : buttons[i].classList.remove("button-active");
    }
}

for(let i = 0; i < buttons.length; i++) {
    const button = buttons[i];
    button.addEventListener('click', function () {
        setActive(i);
        mode = modes[this.id];
        currFunc.textContent = mode.toUpperCase();
        mode != modes["rgb"]? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden");
        fetch("/mode/" + i);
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

function sliderEvent() {
    updateSlider(this);
    document.getElementById(this.id + "-val").textContent = this.value + (this.id == "bright"? " %" : this.id == "interval"? " ms" : "");
}

r.addEventListener('input', sliderEvent);
updateSlider(r);
g.addEventListener('input', sliderEvent);
updateSlider(g);
b.addEventListener('input', sliderEvent);
updateSlider(b);
bright.addEventListener('input', sliderEvent);
updateSlider(bright);
interval.addEventListener('input', sliderEvent);
updateSlider(interval);