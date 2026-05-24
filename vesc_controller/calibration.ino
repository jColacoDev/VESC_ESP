#include "config.h"

void startCalibration() {

  calibrating = true;

  calibStart = millis();

  calibObservedMin = 4095;

  calibObservedMax = 0;

  Serial.println(
      "CALIBRATION STARTED");
}

void updateCalibration() {

  if (!calibrating)
    return;

  int adc =
      readThrottleADC();

  if (adc < calibObservedMin)
    calibObservedMin = adc;

  if (adc > calibObservedMax)
    calibObservedMax = adc;

  if (millis() - calibStart >= 10000) {

    calibrating = false;

    throttleMin =
        calibObservedMin;

    throttleMax =
        calibObservedMax;

    saveCalibration();

    Serial.println(
        "CALIBRATION COMPLETE");

    Serial.print("MIN: ");

    Serial.println(throttleMin);

    Serial.print("MAX: ");

    Serial.println(throttleMax);
  }
}