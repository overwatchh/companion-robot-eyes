#include "ModeName.h"
void ModeName::enter() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(30, 24);
  display.print("Phuong Nguyen");
  display.display();
}

void ModeName::update() {
  /* idle animation, blink, etc. */
}