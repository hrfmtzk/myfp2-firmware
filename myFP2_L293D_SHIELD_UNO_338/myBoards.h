//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef myBoards_h
#define myBoards_h

#include <Arduino.h>
#include <myAFMotor.h>  // needed for stepper motor and L293D shield, see https://github.com/adafruit/Adafruit-Motor-Shield-library

// Stepper Motor stuff - YOU NEED TO USE THE CORRECT ONES FOR YOUR STEPPER MOTOR
// Motor port on the L293D shield to use
// it is either 1 (M2/M1) or 2 (M3/M4)
// you need to change the line below to reflect which port you are using on the L293D shield
#define MOTORPORT 2  // use M3 and M4 as its easier to connect

// stepper motor steps per full revolution using full steps, uncomment the correct one that matches your stepper motor
#define STEPSPERREVOLUTION 2048  // 28BYJ-48 Motor
// #define STEPSPERREVOLUTION  200            // NEMA17 change this to fit the number of steps per revolution
// you need to change the above line to reflect your stepper motor, examples below
// #define STEPSPERREVOLUTION  400            // there are 400 steps for one rotation of the NEMA14 0.9 motor at Full steps
// #define STEPSPERREVOLUTION 1028            // NEMA17-PG5 motor, if half stepping multiply by 2
// #define STEPSPERREVOLUTION 200             // NEMA17 motor, if half stepping multiply by 2
// #define STEPSPERREVOLUTION 5370            // NEMA17-PG25 motor, if half stepping multiply by 2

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

#define MSDELAY 5000

#define STEPPERSPEED 100  // RPM

class DriverBoard {
public:
  DriverBoard(byte, byte);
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
  AF_Stepper* mystepper;
  byte boardtype;
  bool _motortimerstate;
};
#endif
