#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class StopwatchOLEDTouch {
public:
  struct Pins {
    uint8_t sda;       // I²C SDA
    uint8_t scl;       // I²C SCL
    int8_t  rst;       // OLED reset (-1 if tied to EN/RST)
    uint8_t touch;     // TTP223 OUT pin
  };

  StopwatchOLEDTouch(const Pins& p,
                     uint16_t screenW = 128,
                     uint16_t screenH = 64,
                     uint8_t  addr    = 0x3C);

  void begin();        // call from setup()
  void tick();         // call in loop()
  void setRotation(uint8_t r) { display_.setRotation(r); }

private:
  // ─── pins / display ──────────────────────────────────────
  Pins pins_;
  Adafruit_SSD1306 display_;
  uint16_t w_, h_;

  // ─── stopwatch state ─────────────────────────────────────
  bool     running_   = false;
  uint32_t startMs_   = 0;      // millis() at run start / resume
  uint32_t elapsed_   = 0;      // total when paused

  // ─── touch handling ──────────────────────────────────────
  static constexpr uint16_t TAP_MIN   = 20;     // debounce (ms)
  static constexpr uint16_t LONG_MS   = 1300;   // long-press threshold
  bool     touchPrev_   = false;
  uint32_t touchDownAt_ = 0;

  // helpers
  void     handleTouch(bool level);
  void     draw(uint32_t ms);
};
