#include "config.h"

float calculateSpeedKmh(float rpm) {

  float wheelRPM =
      rpm /
      (motorPolePairs * gearRatio);

  float wheelCircumference =
      PI * wheelDiameter;

  float metersPerMinute =
      wheelRPM * wheelCircumference;

  float kmh =
      (metersPerMinute * 60.0f) / 1000.0f;

  return kmh;
}

float calculateOdometerKm() {

  float wheelRotations =
      vesc.data.tachometerAbs /
      (motorPolePairs * gearRatio);

  float wheelCircumference =
      PI * wheelDiameter;

  float meters =
      wheelRotations * wheelCircumference;

  return meters / 1000.0f;
}

void printVescStatus() {

  if (!vescConnected) {

    Serial.println("VESC NOT CONNECTED");

    return;
  }

  float speed =
      calculateSpeedKmh(vesc.data.rpm);

  Serial.println("==========");

  Serial.print("Voltage: ");
  Serial.println(vesc.data.inpVoltage);

  Serial.print("Current: ");
  Serial.println(vesc.data.avgInputCurrent);

  Serial.print("RPM: ");
  Serial.println(vesc.data.rpm);

  Serial.print("Speed KMH: ");
  Serial.println(speed);

  Serial.print("MOS Temp: ");
  Serial.println(vesc.data.tempMosfet);

  Serial.print("Motor Temp: ");
  Serial.println(vesc.data.tempMotor);

  Serial.print("Odometer KM: ");
  Serial.println(calculateOdometerKm());

  Serial.print("Profile: ");
  Serial.println(activeProfile);

  Serial.print("Profile Max Speed: ");
  Serial.println(PROFILE_MAX_SPEED);

  Serial.print("Profile Max Current: ");
  Serial.println(MAX_CURRENT);

  Serial.println("==========");
}

void updateTelemetry() {

  if (!vescConnected)
    return;

  if (millis() - lastTelemetry < 200)
    return;

  lastTelemetry = millis();

  float speed =
      calculateSpeedKmh(vesc.data.rpm);

  Serial.print("ADC: ");
  Serial.print((int)filteredADC);

  Serial.print(" | Current: ");
  Serial.print(currentOutput, 2);

  Serial.print(" | Speed: ");
  Serial.print(speed);

  Serial.print(" km/h");

  Serial.print(" | RPM: ");
  Serial.print(vesc.data.rpm);

  Serial.print(" rpm");

  Serial.print(" | Voltage: ");
  Serial.print(vesc.data.inpVoltage);

  Serial.print(" V");

  Serial.print(" | Profile: ");
  Serial.print(activeProfile);

  Serial.println();
}