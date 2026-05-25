#include "config.h"

void processCommand(String cmd) {

  cmd.toLowerCase();

  if (cmd == "status") {

    printVescStatus();

    return;
  }

  if (cmd == "calibrate") {

    startCalibration();

    return;
  }

  //
  // PROFILE COMMAND
  //
  if (cmd.startsWith("profile ")) {

    String profile = cmd.substring(8);

    profile.trim();

    setProfile(profile);

    return;
  }

  //
  // CURRENT
  //
  if (cmd.startsWith("current ")) {

    String value =
        cmd.substring(8);

    maxCurrent =
        value.toFloat();

    Serial.print("MAX CURRENT SET TO: ");
    Serial.println(maxCurrent);

    return;
  }

  //
  // SPEED
  //
  if (cmd.startsWith("speed ")) {

    String value =
        cmd.substring(6);

    maxSpeedKmh =
        value.toFloat();

    Serial.print("MAX SPEED SET TO: ");
    Serial.println(maxSpeedKmh);

    return;
  }

  //
  // EXPO
  //
  if (cmd.startsWith("expo ")) {

    String value =
        cmd.substring(5);

    throttleExpo =
        value.toFloat();

    Serial.print("THROTTLE EXPO SET TO: ");
    Serial.println(throttleExpo);

    return;
  }

  Serial.println("UNKNOWN COMMAND");
}