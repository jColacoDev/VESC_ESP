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
  // THROTTLE
  //

  float requestedCurrent =
      throttleToCurrent();

  if (requestedCurrent < 0)
    requestedCurrent = 0;

  //
  // NO THROTTLE
  //

  if (requestedCurrent <= 0.05f) {

    currentOutput = 0;

    vesc.setCurrent(0);

    return;
  }

  //
  // SPEED
  //

  float speedKmh =
      calculateSpeedKmh(vesc.data.rpm);

  //
  // POWER LIMIT
  //

  float batteryVoltage =
      vesc.data.inpVoltage;

  if (batteryVoltage < 1.0f)
    batteryVoltage = 1.0f;

  float powerLimitedCurrent =
      maxPowerWatts / batteryVoltage;

  //
  // APPLY CURRENT LIMITS
  //

  float current =
      constrain(
          requestedCurrent,
          0.0f,
          min(maxCurrent, powerLimitedCurrent));

  //
  // PROFESSIONAL SOFT SPEED LIMITER
  //
  // Smooth progressive current reduction.
  // No oscillation.
  // No hard cutoff.
  // No RPM mode switching.
  //

  float limiterStart =
      maxSpeedKmh * 0.80f;

  if (speedKmh > limiterStart) {

    //
    // 0.0 → 1.0 within limiter range
    //

    float t =
        (speedKmh - limiterStart) /
        (maxSpeedKmh - limiterStart);

    t =
        constrain(t, 0.0f, 1.0f);

    //
    // smooth exponential taper
    //

    float factor =
        1.0f - (t * t * t);

    //
    // maintain enough torque
    // to prevent surging
    //

    factor =
        constrain(factor, 0.25f, 1.0f);

    current *= factor;
  }

  //
  // HARD SAFETY LIMIT
  //

  if (speedKmh > maxSpeedKmh + 2.0f) {

    current *= 0.15f;
  }

  //
  // FINAL OUTPUT
  //

  currentOutput = current;

  vesc.setCurrent(current);
}