# CrowPanel ESP32 E-Paper 2.13(E), hardware V1.2

Unofficial datasheet for Elecrow SKU DIE01021S. Elecrow publishes no board datasheet, so this one is compiled from:

- **SCH / BRD**: Elecrow's V1.2 schematic and layout ([Eagle files](https://github.com/Elecrow-RD/CrowPanel-ESP32-2.13-E-paper-HMI-Display-with-122-250/tree/HEAD/Eagle_SCH%26PCB/V1.2))
- **Elecrow**: the readme in [Elecrow's repository](https://github.com/Elecrow-RD/CrowPanel-ESP32-2.13-E-paper-HMI-Display-with-122-250)
- the part datasheets, cited by PDF page. Most are in [datasheets/](datasheets/); the rest are linked

Nothing here was measured on a board. Items marked *derived* are calculated or read from the circuit.

Product images (Elecrow): [front](https://www.elecrow.com/media/catalog/product/2/_/2.13inch_hmi_e_paper_display.png), [back](https://www.elecrow.com/media/catalog/product/t/h/the_backside_of_the_2.13inch_hmi_e_paper_display.jpg), [labelled overview](https://www.elecrow.com/media/catalog/product/h/a/hardware_overview_of_2.13inch_hmi_e_paper_display.jpg). The back photo shows an earlier board marked V0.4, so parts may differ from V1.2 (the flash chip package does).

## Summary

| Item | Value | Source |
|---|---|---|
| MCU | ESP32-S3R8, dual-core LX7, up to 240 MHz | SCH, Elecrow |
| PSRAM | 8 MB octal, in the MCU package | ESP32-S3 p13 |
| Flash | 8 MB, W25Q64JV, external | SCH |
| Display | 2.13", 122 x 250, black and white, JD79661 controller | Elecrow |
| USB | Type-C to CH340K USB-serial | SCH |
| Battery | Single-cell Li-ion/LiPo, on-board charger | SCH |
| Board outline | 63.2 x 31.2 mm | BRD |
| Operating temperature | 0 to 50 °C | Elecrow |
| Storage temperature | -25 to 70 °C | Elecrow |

Elecrow lists 31.2 x 63.19 mm as the display's active area. That is the board outline, not the active area.

## Semiconductors

| Ref | Part | Function | Datasheet |
|---|---|---|---|
| U7 | ESP32-S3R8 | MCU | [ESP32-S3 v2.2](datasheets/ESP32-S3_v2.2.pdf) |
| U10 | W25Q64JVSIQ | 8 MB (64 Mbit) SPI flash | [W25Q64JV rev M](datasheets/W25Q64JV_revM.pdf) |
| U4 | CH340K | USB-serial | [CH340 v3C](datasheets/CH340_v3C.pdf) |
| U2 | RY3420 | 3.3 V buck converter | [RY3420](datasheets/RY3420.pdf) |
| U6 | "4054A" | Battery charger | [TP4054](datasheets/TP4054_reference-for-U6.pdf), **reference only** |
| U5 | UMH3N | Auto-reset dual transistor | [UMH3N](https://fscdn.rohm.com/en/products/databook/datasheet/discrete/transistor/digital/emh3t2r-e.pdf) (external) |
| U8, U9 | HXY2101EI | Power-path P-MOSFETs | [HXY2101EI](https://atta.szlcsc.com/upload/public/pdf/source/20260612/688C3FCACBD532F04E27856868F8D353.pdf) (external) |
| Q4 | Si1308EDL | E-paper boost switch | [Si1308EDL](datasheets/Si1308EDL.pdf) |
| Q1, Q2, Q7, Q8 | 2N7002W | UART level shifters | [2N7002W](datasheets/2N7002W.pdf) (Diodes Inc.) |
| Q9 | 2N7002 | E-paper power switch | Same family as 2N7002W |
| D2, D3, D7-D11 | B5819WS | Schottky diodes | Not included |
| D4-D6 | MBR0530WS | E-paper boost diodes | Not included |
| Panel | JD79661 | E-paper controller | [JD79661AA v1.0.4](https://github.com/Elecrow-RD/CrowPanel-ESP32-2.13-E-paper-HMI-Display-with-122-250/blob/HEAD/Datasheet/EK79029DS-JD79661_Datasheet.pdf) (external) |

- **U6:** the schematic gives only "4054A", with no manufacturer. The TP4054 is a similar part whose pinout matches the schematic. Read the marking on the chip to identify the fitted part.
- **2N7002W:** the schematic names no manufacturer.
- **U10:** the schematic value "W25Q64JVSIQ" is the package marking. The order code is W25Q64JVSSIQ (W25Q64JV p78).

## GPIO

| GPIO | Function | Notes |
|---|---|---|
| 0 | BOOT button | Strapping pin, also driven by auto-reset |
| 1 | EXIT button | Active LOW, 4.7k pull-up |
| 2 | MENU button | Active LOW, 4.7k pull-up |
| 4 | Dial down | Active LOW, 4.7k pull-up |
| 5 | Dial press | Active LOW, 4.7k pull-up |
| 6 | Dial up | Active LOW, 4.7k pull-up |
| 7 | E-paper power | HIGH = on |
| 9 | E-paper BUSY | |
| 10 | E-paper RES | |
| 11 | E-paper SDA (MOSI) | |
| 12 | E-paper SCL | |
| 13 | E-paper D/C | |
| 14 | E-paper CS | |
| 19 | LED, red | HIGH = on, 4.7k series |
| 40, 41 | Connector P1 | JTAG pins by default (ESP32-S3 p26) |
| 43 | UART0 TX | CH340K and connector P2 |
| 44 | UART0 RX | CH340K and connector P2 |

**Not usable:** GPIO 26-32 serve flash and PSRAM, and 33-37 serve the octal PSRAM (ESP32-S3 p26).

**Not connected:** GPIO 3, 8, 15-18, 20, 21, 38, 39, 42 and 45-48. They reach no connector.

**Strapping pins** (ESP32-S3 p32): GPIO 0 defaults to pull-up, 45 and 46 to pull-down, and 3 floats. The board adds no resistors to them.

**Download mode:** GPIO 0 and 46 both LOW at reset (ESP32-S3 p33). Hold BOOT and press RESET.

## Connectors

Pin order follows the schematic. Check the silkscreen before wiring.

### P1: GPIO, HY2.0 4-pin

| Pin | Signal |
|---|---|
| 1 | GND |
| 2 | 3V3 |
| 3 | GPIO 41 |
| 4 | GPIO 40 |

### P2: UART0, XH2.54 4-pin, silkscreen "Power in"

| Pin | Signal | Silkscreen |
|---|---|---|
| 1 | GND | GND |
| 2 | 5V input | 5V |
| 3 | UART0 TX, from MCU | TXD |
| 4 | UART0 RX, to MCU | RXD |

- The 5V pin is an input. USB power does not reach it (*derived*).
- TX and RX are pulled up to the 5V pin through 5.6k, so they need 5 V on that pin to reach a high level (*derived*).
- UART0 is shared with the CH340K. Do not drive RX from both at once.

### B1: battery, SH1.0 2-pin

| Pin | Signal | Silkscreen |
|---|---|---|
| 1 | Battery + | + |
| 2 | Battery - | - |

Battery leads have no standard polarity. Check yours against the `+` and `-` silkscreen.

### J2: USB Type-C

Power and USB data. The data lines go only to the CH340K. The ESP32-S3 native USB pins (GPIO 19, 20) are not connected to it.

### U3: e-paper FPC, 24-pin, 0.5 mm

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | NC | 13 | SCL (GPIO 12) |
| 2 | GDR | 14 | SDA (GPIO 11) |
| 3 | RESE | 15 | 3V3 |
| 4 | NC | 16 | 3V3 |
| 5 | VDHR | 17 | LCD_GND |
| 6 | LCD_GND | 18 | VDD |
| 7 | LCD_GND | 19 | NC |
| 8 | LCD_GND (BS) | 20 | VSH |
| 9 | BUSY (GPIO 9) | 21 | PREVGH |
| 10 | RES (GPIO 10) | 22 | VSL |
| 11 | D/C (GPIO 13) | 23 | PREVGL |
| 12 | CS (GPIO 14) | 24 | VCOM |

## Power

```
USB VBUS --- D2 ------+
P2 5V ------ D7, U8 --+-- VIN -- U2 RY3420 -- 3V3
Battery ---- D3, U9 --+
   |
   +-- U6 charger <-- USB VBUS
```

| Item | Value | Source |
|---|---|---|
| 3V3 rail | 3.32 V nominal (0.6 V x (1 + 45.3k / 10k)) | *derived*, RY3420 p3 |
| RY3420 input | 2.5 to 5.5 V, 6.0 V absolute maximum | RY3420 p3 |
| RY3420 output | 2 A continuous (chip rating, not a board rating) | RY3420 p1 |
| Charge voltage | 4.2 V | TP4054 p1, *assumed for U6* |
| Charge current | About 330 mA (1000 V / 3k) | *derived, assumed for U6* |

- The battery charges from USB only, not from P2.
- The schematic shows no battery protection circuit. Use a cell with built-in protection.
- Check that the cell accepts the charge current.

### Battery life and voltage sensing

- **Life:** about 5 weeks (range 25 to 53 days). *Calculated, not measured*, for a 1000 mAh cell (800 mAh usable), a Wi-Fi update every 10 minutes and deep sleep otherwise.
- **Main unknown:** sleep current, 0.11 to 0.8 mA, due to possible leakage into the unpowered CH340K.
- **Voltage sensing:** none; the battery is not wired to the MCU. To add it, connect an I2C fuel gauge to P1 and battery + (test pad P7).

## E-paper interface

- 4-wire SPI, write only. BS is tied to LCD_GND.
- Set GPIO 7 HIGH before using the panel. Q9 switches the panel's ground, not its 3.3 V supply.
- Minimum write clock period is 40 ns, or 25 MHz (JD79661 p68). The same table lists SCL high and low times that add up to more than 40 ns, so do not rely on 25 MHz. This project uses 4 MHz.
- BUSY is LOW while busy.
- V1.0 boards use an SSD1680 controller, which needs a different driver.

## Part limits

| Part | Limit | Source |
|---|---|---|
| ESP32-S3R8 | -40 to 65 °C ambient | ESP32-S3 p13 |
| CH340K | -20 to 70 °C ambient | CH340 p8 |
| CH340K VCC (USB 5 V) | 4.0 to 5.3 V | CH340 p8 |
| W25Q64JV VCC | 3.0 to 3.6 V at 133 MHz, 2.7 to 3.6 V at 104 MHz | W25Q64JV p60 |

## Datasheet sources

| File | Downloaded from |
|---|---|
| ESP32-S3_v2.2 | [Espressif](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf) |
| W25Q64JV_revM | [Winbond](https://www.winbond.com/resource-files/W25Q64JV%20RevM%2012242024%20Plus.pdf) |
| CH340_v3C | [Kamami mirror](https://wiki.kamamilabs.com/images/2/29/CH340DS1.PDF) of the WCH document |
| RY3420 | [ChipDip mirror](https://static.chipdip.ru/lib/402/DOC014402816.pdf) of the RYCHIP document |
| TP4054_reference-for-U6 | [DigiKey](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/6128/TP4054-5272.pdf) |
| JD79661AA v1.0.4 | Not included. Available from [Elecrow's repository](https://github.com/Elecrow-RD/CrowPanel-ESP32-2.13-E-paper-HMI-Display-with-122-250/blob/HEAD/Datasheet/EK79029DS-JD79661_Datasheet.pdf) |
| UMH3N | Not included. Available from [ROHM](https://fscdn.rohm.com/en/products/databook/datasheet/discrete/transistor/digital/emh3t2r-e.pdf) |
| HXY2101EI | Not included. Available from the [LCSC mirror](https://atta.szlcsc.com/upload/public/pdf/source/20260612/688C3FCACBD532F04E27856868F8D353.pdf) of the HXY document |
| Si1308EDL | [Vishay](https://www.vishay.com/docs/63399/si1308edl.pdf) |
| 2N7002W | [Diodes Inc.](https://www.diodes.com/assets/Datasheets/ds30099.pdf) |

The ESP32-S3 [Technical Reference Manual](https://www.espressif.com/sites/default/files/documentation/esp32-s3_technical_reference_manual_en.pdf) covers registers and peripherals. It is not included.
