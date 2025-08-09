#pragma once
#include "IMode.h"
#include <Adafruit_SSD1306.h>
#include <RoboEyes.h>

class ModeDefault : public IMode {
public:
  ModeDefault(Adafruit_SSD1306& d)
    : display(d), roboEyes(d) {}  // Initialize both display and RobotEyes
  void enter() override;
  void update() override;
  void exit()  override {}

  // Getter so ModeManager can access RoboEyes
  RoboEyes& getEyes() { return roboEyes; }
private:
  Adafruit_SSD1306& display;
  RoboEyes roboEyes;
};