//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef myBoards_h
#define myBoards_h

#include <Arduino.h>
#include <Adafruit_MotorShield.h>
#include "config.h"

// Stepper Motor stuff - YOU NEED TO USE THE CORRECT ONES FOR YOUR STEPPER MOTOR
// Motor port on the AMSV2 shield to use
// it is either 1 (M2/M1) or 2 (M3/M4)
// you need to change the line below to reflect which port you are using on the AMSV2 shield
#define MOTORPORT 2  // use M3 and M4 as its easier to connect

// stepper motor steps per full revolution using full steps, uncomment the correct one that matches your stepper motor
//#define STEPSPERREVOLUTION  200           // NEMA17 change this to fit the number of steps per revolution
// you need to change the above line to reflect your stepper motor, examples below
#define STEPSPERREVOLUTION 400  // there are 400 steps for one rotation of the NEMA14 0.9 motor at Full steps
// #define STEPSPERREVOLUTION 1028        // NEMA17-PG5 motor, if half stepping multiply by 2
// #define STEPSPERREVOLUTION 200         // NEMA17 motor, if half stepping multiply by 2
// #define STEPSPERREVOLUTION 5370        // NEMA17-PG25 motor, if half stepping multiply by 2

#if !defined(SLOW)
#define SLOW 0  // motorspeeds
#endif
#if !defined(MED)
#define MED 1
#endif
#if !defined(FAST)
#define FAST 2
#endif

#if !defined(STEP1)
#define STEP1 1
#endif
#if !defined(STEP2)
#define STEP2 2
#endif

#define AMSV2FAST 250  // delays for motorspeed in microseconds [250-1000]
#define AMSV2MED 4000
#define AMSV2SLOW 10000  // do not use values > 15000 due to accuracy issues

#define STEPPERSPEED 100  // RPM

class DriverBoard {
public:
  DriverBoard(byte);

  // Getter
  int getstepmode(void);     //
  byte getmotorspeed(void);  //
  int getstepdelay(void);

  // Setter
  void setstepmode(int);
  void setstepdelay(int);  // this controls the speed of the motor, using delayMicroseconds(int) after each step
  void movemotor(byte);    // move motor one step, takes parameter direction 0 | 1
  void enablemotor(void);
  void releasemotor(void);
  void setmotorspeed(byte);  // Set motorspeed

private:
  Adafruit_MotorShield AFMS = Adafruit_MotorShield();
  Adafruit_StepperMotor *mystepper;
  byte boardtype;  //
  int stepmode;    //
  int stepdelay;   // time in microseconds to wait between pulses when moving
};
#endif
