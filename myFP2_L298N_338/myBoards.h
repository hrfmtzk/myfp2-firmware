//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef myBoards_h
#define myBoards_h

#include <Arduino.h>
#include <myHalfStepper.h>  // Author: Tom Biuso <tjbtech@yahoo.com>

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
#if !defined(STEP64)
#define STEP64 64
#endif
#if !defined(STEP128)
#define STEP128 128
#endif
#if !defined(STEP256)
#define STEP256 256
#endif
#if !defined(MAXSTEPMODE)
#define MAXSTEPMODE 2
#endif

// if using l298n pcb
#define IN1L298N 5
#define IN2L298N 6
#define IN3L298N 7
#define IN4L298N 8

// if using uln2003 pcb
//#define IN1L298N                4
//#define IN2L298N                5
//#define IN3L298N                6
//#define IN4L298N                7

#define MSDELAY 4000

#define STEPPERSPEED 100  // RPM

class DriverBoard {
public:
  DriverBoard(byte, int, byte, byte, byte, byte, byte);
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
  int get_motortimerinterval(void);
  int get_stepdelay(void);
 
  int get_stepmode(void);
  void set_stepmode(void);

private:
  HalfStepper* mystepper;
  int inputPins[4];
  byte boardtype;
  bool _motortimerstate;
};
#endif
