#pragma once
#include "IMode.h"
#include <Adafruit_SSD1306.h>

class ModeName : public IMode {
public:
  ModeName(Adafruit_SSD1306& d) : display(d) {}
  void enter() override;
  void update() override;
  void exit()  override {}

private:
  Adafruit_SSD1306& display;
};