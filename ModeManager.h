/* ModeManager.h – add gesture refs & new method ----------------------------*/
#pragma once
#include "IMode.h"
#include "TouchGesture.h"

class ModeManager {
public:
  ModeManager(TouchGesture& head, TouchGesture& back) :
      headTouch(head), backTouch(back) {}

  void begin(IMode* firstMode);
  void loop();                                   // call in main loop()

  // register modes (set these before begin())
  IMode* modeDefault = nullptr;
  IMode* modeLove    = nullptr;
  IMode* modeName    = nullptr;
  IMode* modeSW      = nullptr;

private:
  void changeTo(IMode* next);

  IMode* current_  = nullptr;
  TouchGesture& headTouch;
  TouchGesture& backTouch;
  uint8_t index_   = 0;                          // for head cycling
};
