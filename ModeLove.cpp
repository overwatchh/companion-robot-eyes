#include "ModeLove.h"
void ModeLove::enter() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(30, 24);
  display.print("love");
  display.display();
}

void ModeLove::update() {
  /* idle animation, blink, etc. */
}