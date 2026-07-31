const modes = {
    default: "default",
    red: "red",
    green: "green",
    blue: "blue",
    white: "white",
    rgb: "rgb",
    off: "off",
};

let mode = modes.default;
const buttons = document.getElementsByClassName("func-button");
const currFunc = document.getElementById("curr-func");
const hueSlider = document.getElementById("hue");
const r = document.getElementById("r-hue");
const g = document.getElementById("g-hue");
const b = document.getElementById("b-hue");

for(const button of buttons) {
    button.addEventListener('click', function () {
        mode = modes[this.id];
        currFunc.textContent = mode.toUpperCase();
        mode != modes["rgb"]? hueSlider.classList.add("hidden") : hueSlider.classList.remove("hidden");
    });
}

function sliderEvent() {
    document.getElementById(this.id + "-val").textContent = this.value;
}

r.addEventListener('input', sliderEvent);
g.addEventListener('input', sliderEvent);
b.addEventListener('input', sliderEvent);