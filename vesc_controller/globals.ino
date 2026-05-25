#include "config.h"

HardwareSerial UART(1);
VescUart vesc;
Preferences prefs;

float wheelDiameter = 0.2794f;
int motorPolePairs = 15;
float gearRatio = 1.0f;

float MAX_CURRENT = 30.0f;
float throttleExpo = 1.5f;

float maxSpeedKmh = 25.0f;
float maxPowerWatts = 200.0f;

float PROFILE_MAX_SPEED = 25.0f;
String activeProfile = "legal";

float filteredADC = 0;
float currentOutput = 0;

unsigned long lastTelemetry = 0;
unsigned long lastMotorSend = 0;

bool vescConnected = false;
unsigned long lastVescCheck = 0;

bool calibrating = false;

int throttleMin = 1200;
int throttleMax = 2800;

unsigned long calibStart = 0;
int calibObservedMin = 4095;
int calibObservedMax = 0;

String cmd = "";