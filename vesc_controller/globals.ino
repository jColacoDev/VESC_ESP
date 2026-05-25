#include "config.h"

HardwareSerial UART(1);

VescUart vesc;

Preferences prefs;

//
// VEHICLE
//

float wheelDiameter = 0.2794f;

int motorPolePairs = 15;

float gearRatio = 1.0f;

//
// PROFILE VALUES
//

float maxCurrent = 6.0f;

float throttleExpo = 1.8f;

float maxSpeedKmh = 25.0f;

float maxPowerWatts = 250.0f;

String activeProfile = "legal";

//
// RUNTIME
//

float filteredADC = 0;

float currentOutput = 0;

unsigned long lastTelemetry = 0;

unsigned long lastMotorSend = 0;

bool vescConnected = false;

unsigned long lastVescCheck = 0;

//
// CALIBRATION
//

bool calibrating = false;

int throttleMin = 1200;

int throttleMax = 2800;

unsigned long calibStart = 0;

int calibObservedMin = 4095;

int calibObservedMax = 0;

//
// SERIAL COMMAND
//

String cmd = "";