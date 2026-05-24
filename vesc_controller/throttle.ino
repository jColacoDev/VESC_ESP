#include "config.h"

int readThrottleADC() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(
        THROTTLE_PIN);

    delay(1);
  }

  return total / 10;
}

float throttleToCurrent() {

  int adc =
      readThrottleADC();

  filteredADC =
      (filteredADC * 0.9f) +
      (adc * 0.1f);

  if (filteredADC <= throttleMin + 20) {

    currentOutput = 0;

    return 0;
  }

  float normalized =
      (filteredADC - throttleMin) /
      (float)(
          throttleMax -
          throttleMin);

  normalized =
      constrain(
          normalized,
          0.0f,
          1.0f);

  normalized =
      pow(
          normalized,
          throttleExpo);

  currentOutput =
      normalized *
      MAX_CURRENT;

  return currentOutput;
}