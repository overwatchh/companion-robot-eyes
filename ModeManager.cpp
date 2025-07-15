/* ModeManager.cpp ----------------------------------------------------------*/
#include "ModeManager.h"

void ModeManager::begin(IMode* first) {
  current_ = first;
  if (current_) current_->enter();
}

void ModeManager::changeTo(IMode* next) {
  if (current_) current_->exit();
  current_ = next;
  if (current_) current_->enter();
}

void ModeManager::loop() {
  // ---- handle gestures ----------------------------------------------------
  TouchGesture::Event h = headTouch.update();
  TouchGesture::Event b = backTouch.update();

  bool inSW = (current_ == modeSW);

  if (b == TouchGesture::DOUBLE_TAP && !inSW) {      // enter stopwatch
    changeTo(modeSW);
    return;
  }
  if (inSW && (b == TouchGesture::DOUBLE_TAP ||
               h == TouchGesture::DOUBLE_TAP)) {     // exit stopwatch
    changeTo(modeDefault);
    index_ = 0;
    return;
  }
  if (h == TouchGesture::DOUBLE_TAP && !inSW) {      // cycle default/love/name
    const IMode* order[] = { modeDefault, modeLove, modeName };
    index_ = (index_ + 1) % 3;
    changeTo(const_cast<IMode*>(order[index_]));
    return;
  }

  // ---- let active mode run -----------------------------------------------
  if (current_) current_->update();
}
