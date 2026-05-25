#include "config.h"

void updateMotorControl() {

  if (calibrating)
    return;

  if (!vescConnected)
    return;

  if (millis() - lastMotorSend < 20)
    return;

  lastMotorSend = millis();

  //
  // THROTTLE CURRENT REQUEST
  //

  float requestedCurrent =
      throttleToCurrent();

  if (requestedCurrent < 0)
    requestedCurrent = 0;

  //
  // NO THROTTLE
  //
  // absolutely no motor drive
  //

  if (requestedCurrent <= 0.05f) {

    currentOutput = 0;

    vesc.setCurrent(0);

    return;
  }

  //
  // SPEED
  //

  float speed =
      calculateSpeedKmh(vesc.data.rpm);

  //
  // POWER LIMIT
  //

  float batteryVoltage =
      vesc.data.inpVoltage;

  float powerLimitedCurrent =
      maxPowerWatts / batteryVoltage;

  float current =
      constrain(
          requestedCurrent,
          0.0f,
          min(MAX_CURRENT, powerLimitedCurrent));

  //
  // SOFT SPEED LIMITER
  //

  float limiterStart =
      maxSpeedKmh - 5.0f;

  if (speed > limiterStart) {

    float range =
        maxSpeedKmh - limiterStart;

    float position =
        speed - limiterStart;

    float factor =
        1.0f - (position / range);

    factor =
        constrain(factor, 0.15f, 1.0f);

    //
    // smooth taper
    //

    factor =
        factor * factor;

    current =
        current * factor;

    //
    // keep tiny torque ONLY
    // if throttle is still active
    //

    if (current < 1.0f)
      current = 1.0f;
  }

  //
  // ABSOLUTE SAFETY LIMIT
  //

  if (speed > maxSpeedKmh + 1.0f) {

    current = 0.5f;
  }

  currentOutput = current;

  vesc.setCurrent(current);
}