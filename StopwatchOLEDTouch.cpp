#include "StopwatchOLEDTouch.h"

// ───────── constructor (now *only* stores state) ─────────
StopwatchOLEDTouch::StopwatchOLEDTouch(const Pins& p,
                                       uint16_t screenW,
                                       uint16_t screenH,
                                       uint8_t  addr)
  : pins_(p),
    display_(screenW, screenH, &Wire, p.rst),
    w_(screenW), h_(screenH),
    i2cAddr_(addr)
{}

// ───────── public ─────────
void StopwatchOLEDTouch::begin() {
  // 1) Bring up I²C *before* the display
  Wire.begin(pins_.sda, pins_.scl);

  if (!display_.begin(SSD1306_SWITCHCAPVCC, i2cAddr_)) {
    // Optional: blink an LED or endless loop if OLED not found
    for(;;);
  }

  pinMode(pins_.touch, INPUT);          // TTP223
  display_.clearDisplay();
  display_.setTextWrap(false);
  draw(0);
  // Mark as initialised  ────────────
  setBegin(true);
}

void StopwatchOLEDTouch::tick() {
  // read touch
  bool level = digitalRead(pins_.touch);   // HIGH = finger on pad
  if (level != touchPrev_) {               // edge
    handleTouch(level);
    touchPrev_ = level;
  }

  // refresh 20 fps
  static uint32_t lastDraw = 0;
  uint32_t now = millis();
  if (now - lastDraw >= 50) {
    uint32_t show = running_
                    ? elapsed_ + (now - startMs_)
                    : elapsed_;
    draw(show);
    lastDraw = now;
  }
}

void StopwatchOLEDTouch::destroy(){
    running_  = false;
    elapsed_  = 0;
    display_.clearDisplay();
    display_.display();
    setBegin(false);    // optional
}

// ───────── private ─────────
void StopwatchOLEDTouch::handleTouch(bool level) {
  uint32_t now = millis();

  if (level) {                             // touch down
    touchDownAt_ = now;
  } else {                                 // touch up
    uint32_t d = now - touchDownAt_;
    if (d >= TAP_MIN && d < LONG_MS) {     // short tap
      if (running_) {
        elapsed_ += now - startMs_;
        running_  = false;
      } else {
        startMs_  = now;
        running_  = true;
      }
    } else if (d >= LONG_MS) {             // long press
      running_ = false;
      elapsed_ = 0;
    }
  }
}

void StopwatchOLEDTouch::draw(uint32_t ms) {
  uint32_t cs = (ms / 10)       % 100;
  uint32_t s  = (ms / 1000)     % 60;
  uint32_t m  = (ms / 60000)    % 60;
  uint32_t h  =  ms / 3600000UL;

  char buf[20];
  snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu.%02lu",
           h, m, s, cs);

  display_.clearDisplay();
  display_.setTextSize(2);
  display_.setTextColor(SSD1306_WHITE);

  int16_t x1, y1; uint16_t tw, th;
  display_.getTextBounds(buf, 0, 0, &x1, &y1, &tw, &th);
  display_.setCursor((w_ - tw) / 2, (h_ - th) / 2);
  display_.print(buf);

  display_.setTextSize(1);
  display_.setCursor(0, h_ - 8);
  display_.print(running_ ? "Running. Tap to pause"
                          : "Paused. Tap to start");
  display_.display();
}
