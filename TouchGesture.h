#pragma once
#include <Arduino.h>

class TouchGesture {
public:
  enum Event { NONE, TAP, DOUBLE_TAP, LONG_PRESS };

  TouchGesture(uint8_t pin,
               uint16_t tapMin = 20,
               uint16_t longMs = 1300,
               uint16_t dblGap = 400) :
        pin_(pin), TAP_MIN(tapMin), LONG_MS(longMs), DBL_GAP(dblGap) {}

  void begin() { pinMode(pin_, INPUT); }
  Event update();                // call every loop()

private:
  const uint8_t  pin_;
  const uint16_t TAP_MIN, LONG_MS, DBL_GAP;

  bool     prevLevel_   = false;
  uint32_t downAt_      = 0;
  uint32_t lastTapUp_   = 0;
  bool     tapQueued_   = false;
};