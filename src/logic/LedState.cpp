#include "LedState.hpp"

LedState::LedState(std::chrono::milliseconds holdTime)
    : holdTime_(holdTime), lastSeen_(Clock::now() - holdTime)
{
}

bool LedState::update(bool faceNow)
{
  auto now = Clock::now();

  if (faceNow)
    lastSeen_ = now;

  bool newOn = (now - lastSeen_) < holdTime_;
  bool changed = (newOn != on_);
  on_ = newOn;
  return changed;
}

bool LedState::isOn() const
{
  return on_;
}