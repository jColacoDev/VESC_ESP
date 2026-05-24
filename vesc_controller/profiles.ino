#include "config.h"

void setProfile(String profile) {

  profile.toLowerCase();

  //
  // YOUR PROFILE
  //
  if (profile == "me") {

    MAX_CURRENT = 45.0f;
    PROFILE_MAX_SPEED = 50.0f;
    throttleExpo = 1.2f;

    activeProfile = "me";

    Serial.println("PROFILE: ME");

    return;
  }

  //
  // FRIEND PROFILE
  //
  if (profile == "friend") {

    MAX_CURRENT = 18.0f;
    PROFILE_MAX_SPEED = 20.0f;
    throttleExpo = 2.0f;

    activeProfile = "friend";

    Serial.println("PROFILE: FRIEND");

    return;
  }

  //
  // ROAD LEGAL
  //
  if (profile == "legal") {

    MAX_CURRENT = 15.0f;
    PROFILE_MAX_SPEED = 25.0f;
    throttleExpo = 2.2f;

    activeProfile = "legal";

    Serial.println("PROFILE: LEGAL");

    return;
  }

  //
  // VERY SAFE
  //
  if (profile == "slow") {

    MAX_CURRENT = 8.0f;
    PROFILE_MAX_SPEED = 12.0f;
    throttleExpo = 2.8f;

    activeProfile = "slow";

    Serial.println("PROFILE: SLOW");

    return;
  }

  //
  // OFFROAD
  //
  if (profile == "offroad") {

    MAX_CURRENT = 55.0f;
    PROFILE_MAX_SPEED = 35.0f;
    throttleExpo = 1.0f;

    activeProfile = "offroad";

    Serial.println("PROFILE: OFFROAD");

    return;
  }

  //
  // ECO
  //
  if (profile == "eco") {

    MAX_CURRENT = 12.0f;
    PROFILE_MAX_SPEED = 18.0f;
    throttleExpo = 2.5f;

    activeProfile = "eco";

    Serial.println("PROFILE: ECO");

    return;
  }

  Serial.println("UNKNOWN PROFILE");
}