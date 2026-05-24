#include "config.h"

void updateMotorControl() {

  if (calibrating)
    return;

  if (!vescConnected)
    return;

  if (millis() - lastMotorSend < 20)
    return;

  lastMotorSend = millis();

  float current = throttleToCurrent();

  // safety
  if (current < 0)
    current = 0;

  //
  // SOFT SPEED LIMITER
  //
  // instead of cutting power abruptly,
  // progressively reduce current near max speed
  //

  float speed =
      calculateSpeedKmh(vesc.data.rpm);

  // begin limiting 15% before max speed
  float limiterStart =
      maxSpeedKmh * 0.85f;

  // already above limit
  if (speed >= maxSpeedKmh) {

    current = 0;
  }

  // inside limiter zone
  else if (speed > limiterStart) {

    float range =
        maxSpeedKmh - limiterStart;

    float remaining =
        maxSpeedKmh - speed;

    float factor =
        remaining / range;

    factor =
        constrain(factor, 0.0f, 1.0f);

    // smooth curve
    factor =
        factor * factor;

    current *= factor;
  }

  //
  // POWER LIMIT
  //
  // Power(W) = Voltage * Current
  //

  float batteryVoltage =
      vesc.data.inpVoltage;

  float estimatedPower =
      batteryVoltage * current;

  if (estimatedPower > maxPowerWatts) {

    current =
        maxPowerWatts /
        batteryVoltage;
  }

  //
  // CURRENT LIMIT
  //

  current =
      constrain(current, 0.0f, MAX_CURRENT);

  currentOutput = current;

  vesc.setCurrent(current);
}