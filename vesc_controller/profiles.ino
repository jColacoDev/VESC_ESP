#include "config.h"

void setProfile(String profile) {

  profile.toLowerCase();

  //
  // LEGAL
  //

  if (profile == "legal") {

    maxCurrent = 6.0f;

    maxSpeedKmh = 25.0f;

    maxPowerWatts = 250.0f;

    throttleExpo = 1.8f;

    activeProfile = "legal";

    Serial.println("PROFILE: LEGAL");

    return;
  }

  //
  // FRIEND
  //

  if (profile == "friend") {

    maxCurrent = 12.0f;

    maxSpeedKmh = 20.0f;

    maxPowerWatts = 400.0f;

    throttleExpo = 2.0f;

    activeProfile = "friend";

    Serial.println("PROFILE: FRIEND");

    return;
  }

  //
  // SLOW
  //

  if (profile == "slow") {

    maxCurrent = 4.0f;

    maxSpeedKmh = 15.0f;

    maxPowerWatts = 150.0f;

    throttleExpo = 2.5f;

    activeProfile = "slow";

    Serial.println("PROFILE: SLOW");

    return;
  }

  //
  // OFFROAD
  //

  if (profile == "offroad") {

    maxCurrent = 55.0f;

    maxSpeedKmh = 35.0f;

    maxPowerWatts = 3000.0f;

    throttleExpo = 1.0f;

    activeProfile = "offroad";

    Serial.println("PROFILE: OFFROAD");

    return;
  }

  //
  // ME
  //

  if (profile == "me") {

    maxCurrent = 80.0f;

    maxSpeedKmh = 50.0f;

    maxPowerWatts = 6000.0f;

    throttleExpo = 0.9f;

    activeProfile = "me";

    Serial.println("PROFILE: ME");

    return;
  }

  Serial.println("UNKNOWN PROFILE");
}