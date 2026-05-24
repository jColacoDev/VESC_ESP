#include "config.h"

void setup() {

  delay(2000);

  Serial.begin(115200);

  Serial.println("BOOT");

  pinMode(THROTTLE_PIN, INPUT);

  UART.begin(
      115200,
      SERIAL_8N1,
      UART_RX_PIN,
      UART_TX_PIN);

  vesc.setSerialPort(&UART);

  loadCalibration();

  setProfile("legal");

  Serial.println("VESC Controller Started");
}

void loop() {

  updateVescConnection();

  updateCalibration();

  if (vescConnected) {

    updateMotorControl();

    updateTelemetry();
  }

  if (Serial.available()) {

    cmd =
        Serial.readStringUntil('\n');

    cmd.trim();

    processCommand(cmd);
  }

  delay(1);
}