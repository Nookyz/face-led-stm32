#pragma once

#include <chrono>

// LED turns on immediately when a face is seen and turns off
// only after the face has been missing for the hold time.
class LedState
{
public:
  explicit LedState(std::chrono::milliseconds holdTime);

  // Returns true if the LED state changed
  bool update(bool faceNow);
  bool isOn() const;

private:
  using Clock = std::chrono::steady_clock;

  std::chrono::milliseconds holdTime_;
  Clock::time_point lastSeen_;
  bool on_ = false;
};