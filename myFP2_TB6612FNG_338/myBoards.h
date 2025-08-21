//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#include <Arduino.h>
#include <myHalfStepper.h>  // Author: Tom Biuso <tjbtech@yahoo.com>
#include "config.h"

#ifndef myBoards_h
#define myBoards_h

// stepper motor steps per full revolution using full steps, uncomment the correct one that matches your stepper motor
//#define STEPSPERREVOLUTION  200           // NEMA17 change this to fit the number of steps per revolution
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
#define STEP1 1  // stepmodes
#endif
#if !defined(STEP2)
#define STEP2 2
#endif
#if !defined(STEP4)
#define STEP4 4
#endif
#if !defined(STEP8)
#define STEP8 8
#endif
#if !defined(STEP16)
#define STEP16 16
#endif
#if !defined(STEP32)
#define STEP32 32
#endif

#if !defined(MAXSTEPMODE)
#define MAXSTEPMODE 2
#endif

#define IN1TB6612FNG 5  // define TB6612FNG inputs
#define IN2TB6612FNG 6
#define IN3TB6612FNG 7
#define IN4TB6612FNG 8

#define MSDELAY 6000

#define STEPPERSPEED 100  // RPM

class DriverBoard {
public:
  DriverBoard(byte, byte, byte, byte, byte);
  void init_hpsw(void);
  bool get_hpsw(void);
  
  void set_motorpower(byte);

  void init_motortimer(void);
  void start_motortimer(void);
  void stop_motortimer(void);
  bool get_motortimerstate(void);
  void set_motortimerstate(bool);  
  // move motor one step, takes parameter direction 0 | 1
  void movemotor(byte);

  // this controls the speed of the motor, using delayMicroseconds(int) after each step
  //void set_stepdelay(unsigned long);
  int get_motortimerinterval(void);
  int get_stepdelay(void);

  int get_stepmode(void);
  void set_stepmode(void);

private:
  HalfStepper* mystepper;
  int inputPins[4];  // The input pin numbers for ULN2003 and L298N boards
  byte boardtype;    // DRV8825 | ULN2003 | L298N
  bool _motortimerstate;
};

// TB16612FNG BOARD
// VMOTOR to 12V
// VCC to 5V
// GND to GND
// AIN2 to D6
// AIN1 to D5
// BIN1 to D7
// BIN2 to D8
// PWMA and PWMB and STNDBY to VCC/5V
// STEPPER MOTOR WIRING
// One coil pair to MOTOR A
// One coil pair to MOTOR B

#endif
