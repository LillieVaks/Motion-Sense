#pragma once
#include <stdint.h>

// Pure logic: independent of the Arduino hardware; same code used in host tests.
enum class Passage : uint8_t { None, Enter, Exit };
enum class State : uint8_t { WaitClear, Idle, OutsideFirst, InsideFirst };
class Counter {
public:
  static constexpr uint32_t sequenceTimeoutMs = 2000;
  static constexpr uint16_t maxCount = 9999;
  uint16_t count() const { return occupancy; }
  State state() const { return mode; }
  Passage update(bool outside, bool inside, uint32_t now) {
    switch (mode) {
      case State::WaitClear:
        if (!outside && !inside) mode = State::Idle;
        break;
      case State::Idle:
        if (outside && inside) mode = State::WaitClear; // ambiguous order
        else if (outside) { mode = State::OutsideFirst; started = now; }
        else if (inside) { mode = State::InsideFirst; started = now; }
        break;
      case State::OutsideFirst:
      case State::InsideFirst: {
        if ((uint32_t)(now - started) >= sequenceTimeoutMs) {
          mode = State::WaitClear;
          break;
        }
        if (mode == State::OutsideFirst && inside) {
          mode = State::WaitClear;
          increment();
          return Passage::Enter;
        }
        if (mode == State::InsideFirst && outside) {
          mode = State::WaitClear;
          decrement();
          return Passage::Exit;
        }
        break;
      }
    }
    return Passage::None;
  }
  void increment() { if (occupancy < maxCount) ++occupancy; }
  void decrement() { if (occupancy > 0) --occupancy; }
private:
  uint16_t occupancy = 0;
  State mode = State::WaitClear; // do not count an already-blocked doorway at power-on
  uint32_t started = 0;
};

// Require two consecutive readings that disagree with current stable state.
class Zone {
public:
  bool update(bool present) {
    if (present == stable) disagreement = 0;
    else if (++disagreement >= 2) { stable = present; disagreement = 0; }
    return stable;
  }
  bool active() const { return stable; }
private:
  bool stable = false;
  uint8_t disagreement = 0;
};

// Active-low button: report a single event after 30 ms stable press.
class DebouncedButton {
public:
  bool update(bool pressed, uint32_t now) {
    if (pressed != raw) { raw = pressed; changed = now; }
    if (raw != stable && (uint32_t)(now - changed) >= 30) {
      stable = raw;
      return stable;
    }
    return false;
  }
private:
  bool raw = false, stable = false;
  uint32_t changed = 0;
};
