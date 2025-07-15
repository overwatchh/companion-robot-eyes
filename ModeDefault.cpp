#include "ModeDefault.h"
void ModeDefault::enter() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(30, 24);
  display.print("default");
  display.display();
}

void ModeDefault::update() {
  /* idle animation, blink, etc. */
}