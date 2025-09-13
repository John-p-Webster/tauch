#pragma once

// Forward declaration or include for ButtonState
#include <ESP32Wiimote.h>

class Wheel { 
  private:

    float angle;
    bool isBraking;
    float accel;
    float brake;
    const int minVal;
    const int maxVal;
    const float radius;

    int correct_coordinate(int c);

  public:

    Wheel();

    bool getIsBraking();
    float getAngle();
    float getAccel();
    float getBrake();

    void setAngle(int x, int y);  // Changed from updateAngle to setAngle
    void setIsBraking(bool isBraking);
    void updateState(ButtonState buttonState);
};