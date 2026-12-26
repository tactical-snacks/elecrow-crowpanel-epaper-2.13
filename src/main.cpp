#include <Arduino.h>
#include <Fonts/FreeSansBold12pt7b.h>

#include "CrowPanelEpd.h"

CrowPanelEpd display;

static void drawCentered(const char *text) {
  int16_t x, y;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x, &y, &w, &h);
  display.setCursor((display.width() - w) / 2 - x,
                    (display.height() - h) / 2 - y);
  display.print(text);
}

void setup() {
  Serial.begin(115200);
  Serial.println("hello_world");

  bool ok = display.begin();

  display.fillScreen(CrowPanelEpd::PAPER);
  display.setFont(&FreeSansBold12pt7b);
  display.setTextColor(CrowPanelEpd::INK);
  drawCentered("hello_world :)");
  ok = display.show() && ok;

  display.sleep();
  Serial.println(ok ? "done" : "display failed");
}

void loop() { delay(1000); }
