#include "ModeName.h"
void ModeName::enter() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(30, 12);
  display.println("Phuong");
  display.setCursor(30, 32);
  display.println("Nguyen");
  display.display();
}

void ModeName::update() {
  /* idle animation, blink, etc. */
}