#pragma once

#include <Adafruit_GFX.h>

// Driver for the CrowPanel 2.13(E) V1.2 e-paper panel (250x122 landscape, b/w).
// Commands, waveforms and refresh order follow Elecrow's example/arduino-v1.2.
// V1.0 boards use an SSD1680, which has a different command set.
//
// Draw with Adafruit_GFX calls (INK / PAPER), then call show().
class CrowPanelEpd : public GFXcanvas1 {
 public:
  static constexpr uint16_t PAPER = 0;
  static constexpr uint16_t INK = 1;

  CrowPanelEpd() : GFXcanvas1(250, 122) {}

  bool begin();  // power on, reset, init, clear to white
  bool show();   // send the canvas and do a full refresh
  void sleep();  // deep sleep; call begin() to wake

 private:
  void send(uint8_t value, bool isData);
  void command(uint8_t cmd, std::initializer_list<uint8_t> data = {});
  void loadWaveforms();
  bool refresh();

  bool swapWaveforms_ = false;
};
