#include "config.h"

void saveCalibration() {

  prefs.begin(
      "throttle",
      false);

  prefs.putInt(
      "min",
      throttleMin);

  prefs.putInt(
      "max",
      throttleMax);

  prefs.end();

  Serial.println(
      "Calibration Saved");
}

void loadCalibration() {

  prefs.begin(
      "throttle",
      true);

  throttleMin =
      prefs.getInt(
          "min",
          1200);

  throttleMax =
      prefs.getInt(
          "max",
          2800);

  prefs.end();

  Serial.println(
      "Calibration Loaded");

  Serial.print("MIN: ");

  Serial.println(throttleMin);

  Serial.print("MAX: ");

  Serial.println(throttleMax);
}