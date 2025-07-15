// ModeStopwatch.h
#pragma once
#include "IMode.h"
#include "StopwatchOLEDTouch.h"

class ModeStopwatch : public IMode {
public:
  ModeStopwatch(StopwatchOLEDTouch& sw) : chrono(sw) {}
  void enter() override { chrono.begin(); }
  void update() override { chrono.tick(); }
  void exit()  override { chrono.destroy(); }  // clears screen / state

private:
  StopwatchOLEDTouch& chrono;
};
