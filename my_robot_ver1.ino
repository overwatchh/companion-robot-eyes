#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "ModeManager.h"
#include "ModeDefault.h"
#include "ModeLove.h"
#include "ModeName.h"
#include "ModeStopwatch.h"
#include "StopwatchOLEDTouch.h"
#include "TouchGesture.h"

// OLED shared
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Touch sensors
TouchGesture tgHead(4);   // head sensor – GPIO4
TouchGesture tgBack(2);   // back sensor – GPIO2

// Stopwatch wrapper
StopwatchOLEDTouch::Pins pins{7, 6, -1, 2};   // touch on pin4 but unused inside SW now
StopwatchOLEDTouch stopwatch(pins);
ModeStopwatch modeSW(stopwatch);

// Face modes
ModeDefault modeDefault(display);
ModeLove    modeLove(display);
ModeName    modeName(display);

// Mode manager
ModeManager mm(tgHead, tgBack);

void setup() {
  Wire.begin(7, 6);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  tgHead.begin();
  tgBack.begin();

  mm.modeDefault = &modeDefault;
  mm.modeLove    = &modeLove;
  mm.modeName    = &modeName;
  mm.modeSW      = &modeSW;
  mm.begin(&modeDefault);
}

void loop() {
  mm.loop();
}
