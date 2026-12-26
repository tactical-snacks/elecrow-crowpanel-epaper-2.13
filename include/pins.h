#pragma once

// Source: Elecrow schematic "CrowPanel ESP32 Display-2.13(E) Inch_V1.2.sch"

// E-paper
constexpr int PIN_EPD_PWR = 7;  // HIGH = panel power on
constexpr int PIN_EPD_BUSY = 9;
constexpr int PIN_EPD_RST = 10;
constexpr int PIN_EPD_MOSI = 11;
constexpr int PIN_EPD_SCK = 12;
constexpr int PIN_EPD_DC = 13;
constexpr int PIN_EPD_CS = 14;

// Buttons (active LOW, external pull-ups)
constexpr int PIN_BTN_EXIT = 1;
constexpr int PIN_BTN_MENU = 2;
constexpr int PIN_DIAL_DOWN = 4;
constexpr int PIN_DIAL_PRESS = 5;
constexpr int PIN_DIAL_UP = 6;

constexpr int PIN_LED = 19;
