#include "config.h"

void updateVescConnection() {

  //
  // only check every 500ms
  //
  if (millis() - lastVescCheck < 500)
    return;

  lastVescCheck = millis();

  bool ok = vesc.getVescValues();

  //
  // newly connected
  //
  if (ok && !vescConnected) {

    vescConnected = true;

    Serial.println("VESC CONNECTED");
  }

  //
  // disconnected
  //
  if (!ok && vescConnected) {

    vescConnected = false;

    Serial.println("VESC DISCONNECTED");
  }
}