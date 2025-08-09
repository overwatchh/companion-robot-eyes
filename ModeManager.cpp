/* ModeManager.cpp ----------------------------------------------------------*/ #include "ModeManager.h"

#include "ModeDefault.h"

#include "ModeLove.h"

bool toggleCycops = false;
void ModeManager::begin(IMode * first) {
  current_ = first;
  if (current_) current_ -> enter();
}

void ModeManager::changeTo(IMode * next) {
  if (current_) current_ -> exit();
  current_ = next;
  if (current_) current_ -> enter();
}

void ModeManager::loop() {
  // ---- handle gestures ----------------------------------------------------
  TouchGesture::Event h = headTouch.update();
  TouchGesture::Event b = backTouch.update();

  bool inSW = (current_ == modeSW);

  if (b == TouchGesture::DOUBLE_TAP && !inSW) { // enter stopwatch
    changeTo(modeSW);
    return;
  }
  if (inSW && (b == TouchGesture::DOUBLE_TAP ||
      h == TouchGesture::DOUBLE_TAP)) { // exit stopwatch
    changeTo(modeDefault);
    index_ = 0;
    return;
  }
  if (h == TouchGesture::DOUBLE_TAP && !inSW) { // cycle default/love/name
    const IMode * order[] = {
      modeDefault,
      modeLove,
      modeName
    };
    index_ = (index_ + 1) % 3;
    changeTo(const_cast < IMode * > (order[index_]));
    return;
  }
  // Head tap plays random expression  
  if (!inSW) {
    RoboEyes * eyes = nullptr;

    // Allow only if ModeDefault or ModeLove
    if (current_ == modeDefault) {
      eyes = & static_cast < ModeDefault * > (modeDefault) -> getEyes();
    } else if (current_ == modeLove) {
      eyes = & static_cast < ModeLove * > (modeLove) -> getEyes();
    }

    if (eyes) {
      int choice = random(0, 2); // 0=confused, 1=laugh

      if (h == TouchGesture::TAP) {
        if (choice == 0) {
          eyes -> anim_confused();
        } else {
          eyes -> anim_laugh();
        }
      }

      if (h == TouchGesture::LONG_PRESS) {
        toggleCycops = !toggleCycops;
        eyes -> setCyclops(toggleCycops);
        // bigger eyes
        if (toggleCycops) {
          eyes -> setWidth(48, 48); // byte leftEye, byte rightEye
          eyes -> setHeight(48, 48); // byte leftEye, byte rightEye
        } else {
          eyes -> setWidth(36, 36); // byte leftEye, byte rightEye
          eyes -> setHeight(36, 36); // byte leftEye, byte rightEye
        }
      }
    }
  }

  // ---- let active mode run -----------------------------------------------
  if (current_) current_ -> update();
}