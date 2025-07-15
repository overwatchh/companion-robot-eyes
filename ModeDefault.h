#pragma once
#include "IMode.h"
#include <Adafruit_SSD1306.h>

class ModeDefault : public IMode {
public:
  ModeDefault(Adafruit_SSD1306& d) : display(d) {}
  void enter() override;
  void update() override;
  void exit()  override {}

private:
  Adafruit_SSD1306& display;
};