# elecrow-crowpanel-epaper-2.13

PlatformIO (Arduino) project that shows centered text on an Elecrow CrowPanel ESP32 2.13" e-paper display, SKU DIE01021S, hardware V1.2.

## Use

1. Set `upload_port` and `monitor_port` in `platformio.ini` (currently `COM4`).
2. Change the text in `src/main.cpp`.
3. Build and upload with PlatformIO. The serial monitor runs at 115200 baud and prints `done` after the display refreshes.

Pins are in `include/pins.h`. Hardware details and datasheet links are in [docs](docs/board-datasheet.md).

## Display driver

V1.0 and V1.2 boards need different display drivers:

| Board | Driver |
|---|---|
| V1.2 | `CrowPanelEpd` in this project |
| V1.0 | SSD1680, for example GxEPD2 with `GxEPD2_213_GDEY0213B74` (not tested here) |

- The V1.2 panel uses different commands, and BUSY is LOW while busy. SSD1680 code, including Elecrow's V1.0 examples, does not work on it.
- `CrowPanelEpd` is based on Elecrow's [`example/arduino-v1.2`](https://github.com/Elecrow-RD/CrowPanel-ESP32-2.13-E-paper-HMI-Display-with-122-250/tree/HEAD/example/arduino-v1.2). It supports full refresh only.
- Draw with Adafruit GFX calls using `INK` and `PAPER`, then call `show()`.
- Call `SPI.begin()` before setting pin modes. With no MISO pin given, the ESP32-S3 core sets GPIO 13 as an input, and GPIO 13 is the display's DC pin.

## License

[MIT](LICENSE) for the original work in this repository. It does not cover:

- Datasheets in `docs/datasheets`, which belong to their manufacturers.
- Material from Elecrow. `CrowPanelEpd` uses the command sequence and waveform tables from Elecrow's example, which has no stated license.
