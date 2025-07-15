#include "TouchGesture.h"

TouchGesture::Event TouchGesture::update() {
  bool level = digitalRead(pin_);       // HIGH when finger on pad
  uint32_t now = millis();

  // Edge detection ----------------------------------------------------------
  if (level && !prevLevel_) {           // touch down
    downAt_ = now;
  }
  if (!level && prevLevel_) {           // touch up
    uint32_t dur = now - downAt_;
    if (dur >= TAP_MIN && dur < LONG_MS) {
      // A tap – is it part of a double?
      if (now - lastTapUp_ <= DBL_GAP) {
        lastTapUp_ = 0;                 // consume pending single
        prevLevel_ = level;
        return DOUBLE_TAP;
      } else {
        tapQueued_ = true;              // maybe single; wait DBL_GAP
        lastTapUp_ = now;
      }
    }
    if (dur >= LONG_MS) {
      prevLevel_ = level;
      return LONG_PRESS;
    }
  }
  prevLevel_ = level;

  // Deliver delayed single tap if time window expired ----------------------
  if (tapQueued_ && (now - lastTapUp_ > DBL_GAP)) {
    tapQueued_ = false;
    return TAP;
  }
  return NONE;
}