// -----------------------------------------------------------------------------
// myFOCUSERPRO2 OFFICIAL FIRMWARE RELEASE 314-1
// (c) Copyright Robert Brown 2014-2024. All Rights Reserved.
// (c) Copyright Holger, 2019-2021. All Rights Reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved.
// and the help of Jürgen Terpe
// -----------------------------------------------------------------------------
// ONLY FOR USE ADAFRUIT MOTORSHIELD V2 AND ARDUINO UNO

// MUST BE V2 AND MUST USE TB6612 MOSFET

// YOU MUST DOWNLOAD THE FOLLOWING LIBRARY AND INSTALL IT
// USING THE LIBRARY MANAGER
// https://github.com/adafruit/Adafruit_Motor_Shield_V2_Library

// ONCE THE LIBRARY HAS BEEN ADDED, THEN YOU CAN COMPILE AND PROGRAM THE UNO WITH THIS FIRMWARE

// NEMA BIPOLAR STEPPER MOTOR [< 1A]
// M2 PORT [M3/M4]
// LOOKING AT BOARD WITH M3/M4 ON RIGHT SIDE STARTING AT TOP OF M4
// BLACK
// GREEN
// RED
// BLUE
// Make sure you set STEPSPERREVOLUTION properly


#include "defines.h"
#include "myBoards.h"
#include "config.h"

#include <Arduino.h>

DriverBoard* driverboard;

//-----------------------------------------------------------------------
// CODE START
//-----------------------------------------------------------------------

// STEPPER MOTOR ROUTINES
void MotorStepClockwise() {
  driverboard->movemotor(1);
}

void MotorStepAntiClockwise() {
  driverboard->movemotor(0);
}

// Setup
void setup() {
  Serial.begin(SERIALPORTSPEED);

  driverboard = new DriverBoard(DRVBRD);
  driverboard->set_motor_power(false);
}

// Main Loop
void loop() {
  int stepcount = 0;
  driverboard->enablemotor();

  for (stepcount = 0; stepcount < 400; stepcount++) {
    MotorStepClockwise();
  }

  delay(2000);

  for (stepcount = 0; stepcount < 400; stepcount++) {
    MotorStepAntiClockwise();
  }

}  // end Loop()
