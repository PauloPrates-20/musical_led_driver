#pragma once

#include <Arduino.h>

// Pin definitions
// LEDs
#define R_GATE 32
#define G_GATE 33
#define B_GATE 25

// EQ ADC
#define BASS_IN 39
#define MID_IN 34
#define HIGH_IN 35

// Detect pin
#define DETECT_PIN 18

// RGB Controller defs
enum LedCycles {
    RED,
    GREEN,
    BLUE,
    CYCLES
};

enum ControllerModes {
    MODE_IDLE,
    MODE_RGB,
    MODE_HUE,
    MODE_RED,
    MODE_GREEN,
    MODE_BLUE,
    MODE_WHITE,
    MODE_MUSIC,
    MODE_OFF,
    MODE_COUNT,
};

// Uncomment to enable debug logs
// #define DEBUG_MODE

#ifdef DEBUG_MODE
#define DEBUG(...) do { \
    static uint64_t last_print = 0; \
    char buffer[128]; \
    sprintf(buffer, __VA_ARGS__); \
    if(millis() - last_print >= 1000) { \
        Serial.println(buffer); \
        last_print = millis(); \
    } \
} while(0);
#else
#define DEBUG(...) do { } while(0)
#endif