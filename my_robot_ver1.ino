#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "StopwatchOLEDTouch.h"
constexpr int SCREEN_WIDTH = 128;     // OLED display width, in pixels
constexpr int SCREEN_HEIGHT = 64;     // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
constexpr int OLED_SDA = 7;
constexpr int OLED_SCL = 8;
constexpr int OLED_RESET = -1;        // Reset pin # (or -1 if sharing Arduino reset pin)
// DFPlayer pins
constexpr int DFP_TX = 5;
constexpr int DFP_DX = 6;
// Touch sensor 
constexpr int TOUCH_PIN = 4;
constexpr uint32_t DEBOUNCE_MS       = 30;
constexpr uint32_t TAP_MAX_MS        = 500;
constexpr uint32_t DOUBLE_GAP_MS     = 400;
constexpr uint32_t LONG_PRESS_MS     = 1000;
enum class Gesture { None, SingleTap, DoubleTap, LongPress };
// Internal state for gesture detection
struct GestureState {
  bool lastState = false;
  uint32_t stateChangeTime = 0;
  uint32_t tapStartTime = 0;
  bool tapWaiting = false;
  uint32_t firstTapEndTime = 0;
};

GestureState gestureState;

// Detect gesture (call this in loop)
Gesture detectTouchGesture() {
  bool current = digitalRead(TOUCH_PIN);
  uint32_t now = millis();

  if (current != gestureState.lastState &&
      (now - gestureState.stateChangeTime) < DEBOUNCE_MS) {
    return Gesture::None;
  }

  if (current != gestureState.lastState) {
    gestureState.stateChangeTime = now;
    gestureState.lastState = current;

    if (current) {
      gestureState.tapStartTime = now;
    } else {
      uint32_t touchDuration = now - gestureState.tapStartTime;

      if (touchDuration >= LONG_PRESS_MS) {
        gestureState.tapWaiting = false;
        return Gesture::LongPress;
      } else if (touchDuration <= TAP_MAX_MS) {
        if (gestureState.tapWaiting &&
            (now - gestureState.firstTapEndTime) <= DOUBLE_GAP_MS) {
          gestureState.tapWaiting = false;
          return Gesture::DoubleTap;
        } else {
          gestureState.tapWaiting = true;
          gestureState.firstTapEndTime = now;
        }
      }
    }
  }

  if (gestureState.tapWaiting &&
      (now - gestureState.firstTapEndTime) > DOUBLE_GAP_MS) {
    gestureState.tapWaiting = false;
    return Gesture::SingleTap;
  }

  return Gesture::None;
}

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#include <FluxGarage_RoboEyes.h>
roboEyes roboEyes; // create RoboEyes instance

void setUpRobotEyes(){
  // Startup robo eyes
  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 300); // screen-width, screen-height, max framerate

  // Define some automated eyes behaviour
  roboEyes.setAutoblinker(ON, 3, 2); // Start auto blinker animation cycle -> bool active, int interval, int variation -> turn on/off, set interval between each blink in full seconds, set range for random interval variation in full seconds
  roboEyes.setIdleMode(ON, 2, 2); // Start idle animation cycle (eyes looking in random directions) -> turn on/off, set interval between each eye repositioning in full seconds, set range for random time interval variation in full seconds
  
  // Define eye shapes, all values in pixels
  roboEyes.setWidth(24, 24); // byte leftEye, byte rightEye
  roboEyes.setHeight(18, 18); // byte leftEye, byte rightEye
  roboEyes.setBorderradius(4, 4); // byte leftEye, byte rightEye
  roboEyes.setSpacebetween(6); // int space -> can also be negative

  // Cyclops mode
  // roboEyes.setCyclops(ON); // bool on/off -> if turned on, robot has only on eye

  // Define mood, curiosity and position
  roboEyes.setMood(DEFAULT); // mood expressions, can be TIRED, ANGRY, HAPPY, DEFAULT
  //roboEyes.setPosition(DEFAULT); // cardinal directions, can be N, NE, E, SE, S, SW, W, NW, DEFAULT (default = horizontally and vertically centered)
  roboEyes.setCuriosity(OFF); // bool on/off -> when turned on, height of the outer eyes increases when moving to the very left or very right

  // Set horizontal or vertical flickering
  // roboEyes.setHFlicker(ON, 2); // bool on/off, byte amplitude -> horizontal flicker: alternately displacing the eyes in the defined amplitude in pixels
  // roboEyes.setVFlicker(ON, 4); // bool on/off, byte amplitude -> vertical flicker: alternately displacing the eyes in the defined amplitude in pixels

  // Play prebuilt oneshot animations
  // roboEyes.anim_confused(); // confused - eyes shaking left and right
  roboEyes.anim_laugh(); // laughing - eyes shaking up and down
  
}

// stop watch mode
StopwatchOLEDTouch::Pins pins{
  .sda   = 7,
  .scl   = 8,
  .rst   = -1,   // tied to MCU reset
  .touch = 4     // TTP223 OUT
};

StopwatchOLEDTouch chrono(pins);

/* ------------------ Robot modes -------------------- */
enum class Mode { Default, Love, Name, StopWatch };
Mode currentMode = Mode::Default;    // <‑‑ NEW MODE VARIABLE
/* -------------- Helper: print text ----------------- */
void scrollText(const char* msg) {
  display.clearDisplay();  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,32);
  display.println(msg);
  display.display();
}
/* -------------- Show current mode ------------------ */
void showMode() {
  switch (currentMode) {
    case Mode::Default: 
      roboEyes.setMood(DEFAULT);
      roboEyes.update(); // update eyes drawings; 
      
      // scrollText("Hello, default  ");
      break;
    case Mode::Love:    
      roboEyes.setMood(HEART);
      roboEyes.update(); // update eyes drawings;       
      // scrollText("Hello, love  ");
      break;
    case Mode::Name:    
      scrollText("Phuong Nguyen");             
      break;
    case Mode::StopWatch:    
      chrono.tick();
      break;    
  }
}
void setup() {
  Serial.begin(9600);
  // Explicitly assign SDA = GPIO12, SCL = GPIO13
  // setup touch sensor
  pinMode(TOUCH_PIN, INPUT);
  Wire.begin(OLED_SDA, OLED_SCL);
  // Startup OLED Display
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C or 0x3D
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  //setup stopwatch
  chrono.begin();
  // setup robot eyes
  setUpRobotEyes();  
  showMode();                         // show initial mode
} // end of setup


void loop() {
  Gesture g = detectTouchGesture();

  /* --- React to gestures --- */
  if (g == Gesture::DoubleTap) {      // CYCLE MODES ON DOUBLE‑TAP
    switch (currentMode) {
      case Mode::Default: currentMode = Mode::Love;   break;
      case Mode::Love:    currentMode = Mode::Name;   break;
      case Mode::Name:    currentMode = Mode::StopWatch;break;
      case Mode::StopWatch:    currentMode = Mode::Default;break;
    }
    
  }
  showMode();
}
