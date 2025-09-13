#include "Wheel.hpp"
#include <ESP32Wiimote.h>
#include <TinyWiimote.h>

#include "ESP32Wiimote.h"
#include <algorithm>
#include <cmath>

Wheel::Wheel(): angle(0), isBraking(false), minVal(100), maxVal(155), radius(22.5), accel(0.0), brake(0.0) {}

bool Wheel::getIsBraking() {
  return isBraking;
}

float Wheel::getAngle() {
  return angle;
}

float Wheel::getAccel() {
  return accel;
}

float Wheel::getBrake() {
  return brake;
}

int Wheel::correct_coordinate(int c) {
  c = std::min(maxVal, c);
  c = std::max(minVal, c);

  return c; 
}

void Wheel::setAngle(int x, int y) {
  float prevAngle = angle;

  x = correct_coordinate(x);
  y = correct_coordinate(y);

  float normalizedX = (x-minVal-radius)/radius;
  float normalizedY = (y-minVal-radius)/radius;

  float angleRadians = std::atan2(normalizedY,normalizedX);

  float newAngle = angleRadians * 180 / M_PI - 165;

  if (newAngle <= -180.0f) newAngle += 360.0f;

  if (prevAngle == 180.0f && newAngle <= 0){
    return;
  }
  if (prevAngle == -180.0f && newAngle >= 0){
    return;
  }

  if (std::abs(newAngle-prevAngle) > 280) {
    if (prevAngle > 0) {
      newAngle = 180.0f;
    }
    if (prevAngle < 0) {
      newAngle = -180.0f;
    }
  }

  if (newAngle <= 5 && newAngle >= -5) {
    newAngle = 0;
  }

  angle = newAngle;
}

void Wheel::updateState(ButtonState buttons) {
  if ((buttons & BUTTON_TWO) && accel < 1){
    accel += 0.001;
  }
  else {
    accel = 0;
  }

  if ((buttons & BUTTON_ONE) && brake < 1){
    brake += 0.001;
  }
  else {
    brake = 0;
  }
}