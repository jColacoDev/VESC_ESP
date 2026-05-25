#pragma once

#include <Arduino.h>
#include <VescUart.h>
#include <Preferences.h>
#include <math.h>

//
// PINS
//
#define THROTTLE_PIN 0
#define UART_RX_PIN 20
#define UART_TX_PIN 21

//
// CONFIG
//
extern float wheelDiameter;
extern int motorPolePairs;
extern float gearRatio;

extern float MAX_CURRENT;
extern float throttleExpo;

extern float maxSpeedKmh;
extern float maxPowerWatts;

extern float PROFILE_MAX_SPEED;
extern String activeProfile;

//
// GLOBAL OBJECTS
//
extern HardwareSerial UART;
extern VescUart vesc;
extern Preferences prefs;

//
// GLOBAL VARIABLES
//
extern float filteredADC;
extern float currentOutput;

extern unsigned long lastTelemetry;
extern unsigned long lastMotorSend;

extern bool vescConnected;
extern unsigned long lastVescCheck;

extern bool calibrating;

extern int throttleMin;
extern int throttleMax;

extern unsigned long calibStart;
extern int calibObservedMin;
extern int calibObservedMax;

extern String cmd;

//
// FUNCTIONS
//
float calculateSpeedKmh(float rpm);
float calculateOdometerKm();

void printVescStatus();
void updateTelemetry();

void startCalibration();
void updateCalibration();

void saveCalibration();
void loadCalibration();

int readThrottleADC();
float throttleToCurrent();

void updateMotorControl();

void processCommand(String cmd);

void updateVescConnection();

void setProfile(String profile);