#include "CrowPanelEpd.h"

#include <SPI.h>

#include "pins.h"

namespace {

// Controller RAM: 128 x 250 bits, 1 = white. Only 122 of the 128 are visible.
constexpr int RAM_ROW_BYTES = 128 / 8;
constexpr int RAM_ROWS = 250;

constexpr uint32_t BUSY_TIMEOUT_MS = 10000;
const SPISettings SPI_SETTINGS(4000000, MSBFIRST, SPI_MODE0);

// Full-refresh waveforms. Each table is 56 bytes; the rest are zero.
constexpr size_t LUT_SIZE = 56;
const uint8_t LUT_20[LUT_SIZE] = {0x01, 0x00, 0x14, 0x14, 0x01, 0x00, 0x00, 0x01};
const uint8_t LUT_21[LUT_SIZE] = {0x01, 0x60, 0x14, 0x14, 0x01, 0x00, 0x00, 0x01};
const uint8_t LUT_22[LUT_SIZE] = {0x01, 0x20, 0x14, 0x14, 0x01, 0x00, 0x00, 0x01};
const uint8_t LUT_23[LUT_SIZE] = {0x01, 0x10, 0x14, 0x14, 0x01, 0x00, 0x00, 0x01};
const uint8_t LUT_24[LUT_SIZE] = {0x01, 0x90, 0x14, 0x14, 0x01, 0x00, 0x00, 0x01};

}  // namespace

void CrowPanelEpd::send(uint8_t value, bool isData) {
  digitalWrite(PIN_EPD_DC, isData);
  digitalWrite(PIN_EPD_CS, LOW);
  SPI.transfer(value);
  digitalWrite(PIN_EPD_CS, HIGH);
}

void CrowPanelEpd::command(uint8_t cmd, std::initializer_list<uint8_t> data) {
  SPI.beginTransaction(SPI_SETTINGS);
  send(cmd, false);
  for (uint8_t d : data) send(d, true);
  SPI.endTransaction();
}

void CrowPanelEpd::loadWaveforms() {
  auto load = [this](uint8_t reg, const uint8_t *lut) {
    send(reg, false);
    for (size_t i = 0; i < LUT_SIZE; i++) send(lut[i], true);
  };
  SPI.beginTransaction(SPI_SETTINGS);
  load(0x20, LUT_20);
  load(0x21, LUT_21);
  load(0x24, LUT_24);
  // Elecrow's code swaps these two tables on every refresh.
  load(0x22, swapWaveforms_ ? LUT_23 : LUT_22);
  load(0x23, swapWaveforms_ ? LUT_22 : LUT_23);
  SPI.endTransaction();
  swapWaveforms_ = !swapWaveforms_;
}

bool CrowPanelEpd::refresh() {
  command(0x17, {0xA5});  // power on, refresh, power off
  delay(1);
  const uint32_t start = millis();
  while (digitalRead(PIN_EPD_BUSY) == LOW) {  // LOW = busy
    if (millis() - start > BUSY_TIMEOUT_MS) {
      Serial.println("EPD: busy timeout");
      return false;
    }
    delay(1);
  }
  Serial.printf("EPD: refresh took %lu ms\n",
                static_cast<unsigned long>(millis() - start));
  return true;
}

bool CrowPanelEpd::begin() {
  // Must run before the pinMode() calls: with MISO = -1 the ESP32-S3 core sets
  // default MISO GPIO13 as an input, and GPIO13 is the panel DC pin.
  SPI.begin(PIN_EPD_SCK, -1, PIN_EPD_MOSI, -1);

  digitalWrite(PIN_EPD_CS, HIGH);
  pinMode(PIN_EPD_CS, OUTPUT);
  pinMode(PIN_EPD_DC, OUTPUT);
  pinMode(PIN_EPD_RST, OUTPUT);
  pinMode(PIN_EPD_BUSY, INPUT);
  pinMode(PIN_EPD_PWR, OUTPUT);
  digitalWrite(PIN_EPD_PWR, HIGH);

  delay(100);
  digitalWrite(PIN_EPD_RST, HIGH);
  delay(10);
  digitalWrite(PIN_EPD_RST, LOW);
  delay(100);
  digitalWrite(PIN_EPD_RST, HIGH);
  delay(100);
  Serial.printf("EPD: BUSY after reset = %d (expected 1)\n",
                digitalRead(PIN_EPD_BUSY));

  command(0x00, {0xF7, 0x8A});
  command(0x01, {0x03, 0x00, 0x3F, 0x3F, 0x03});
  command(0x03, {0x00});
  command(0x06, {0x27, 0x27, 0x2F});
  command(0x30, {0x0D});
  command(0x60, {0x22});
  command(0x82, {0x07});
  command(0xE3, {0x88});
  command(0x41, {0x00});
  command(0x61, {0x80, 0x00, 0xFA});  // 128 x 250
  command(0x65, {0x00, 0x00, 0x00});
  command(0x50, {0xB7});

  // Clear old and new image RAM to white
  swapWaveforms_ = false;
  SPI.beginTransaction(SPI_SETTINGS);
  for (uint8_t reg : {0x10, 0x13}) {
    send(reg, false);
    for (int i = 0; i < RAM_ROW_BYTES * RAM_ROWS; i++) send(0xFF, true);
  }
  SPI.endTransaction();
  loadWaveforms();
  return refresh();
}

bool CrowPanelEpd::show() {
  command(0x50, {0xD7});
  SPI.beginTransaction(SPI_SETTINGS);
  send(0x13, false);
  // RAM row = canvas x, RAM bit = canvas y
  for (int x = 0; x < RAM_ROWS; x++) {
    for (int byteIdx = 0; byteIdx < RAM_ROW_BYTES; byteIdx++) {
      uint8_t out = 0xFF;
      for (int bit = 0; bit < 8; bit++) {
        const int y = byteIdx * 8 + bit;
        if (y < HEIGHT && getRawPixel(x, y)) out &= ~(0x80 >> bit);
      }
      send(out, true);
    }
  }
  SPI.endTransaction();
  loadWaveforms();
  return refresh();
}

void CrowPanelEpd::sleep() {
  command(0x07, {0xA5});
  delay(20);
}
