#pragma once
#include <Arduino.h>

/** Pure‑virtual base for all modes. */
class IMode {
public:
  virtual ~IMode() {}

  /** Called once when mode becomes active. */
  virtual void enter() = 0;

  /** Called every loop iteration. */
  virtual void update() = 0;

  /** Called once when mode is about to be replaced. */
  virtual void exit() = 0;
};
