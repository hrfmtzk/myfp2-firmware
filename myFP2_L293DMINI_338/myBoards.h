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
#define SLOW 0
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

#define L293DMIN1 3  // Stepper Motor stuff, control pins for L293D Mini driver board
#define L293DMIN2 4
#define L293DMIN3 5
#define L293DMIN4 6

#define L293DNOKIAIN1 3
#define L293DNOKIAIN2 4
#define L293DNOKIAIN3 5
#define L293DNOKIAIN4 6

#define MSDELAY 5000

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
  int get_motortimerinterval(void);
  int get_stepdelay(void);

  int get_stepmode(void);
  void set_stepmode(void);

private:
  HalfStepper* mystepper;
  int inputPins[4];  // The input pin numbers for L293DMINI boards
  byte boardtype;
  bool _motortimerstate;
};
#endif

// This program requires a Nokia 5110 LCD module.
// It is assumed that the LCD module is connected to
// the following pins using a levelshifter to get the
// correct voltage to the module.
//      SCK  - Pin 8
//      MOSI - Pin 9
//      DC   - Pin 10
//      RST  - Pin 11
//      CS   - Pin 12

// ONLY TO BE USED WITH TFT 2.2" DISPLAY - ILI9341
// TFT2.2 ILI9341 320x240
// these are on the header of the ILI9341 tft
// 2.2-SPI 320x240 TFT MODULE
// VCC=5V
// GND=GND
// HEADER FTF                    Arduino
// Pin1  VCC       3.3-5V        5V
// Pin2  GND                     GND
// Pin3  CS        3.3-5V        5
// Pin4  RESET     3.3-5V        4
// Pin5  DC        3.3-5V        6
// Pin6  SDI/MOSI  3.3-5V        11 MOSI
// Pin7  SCK       3.3V-5V       13 SCLK
// Pin8  LED/BL    3.3-5V        7
// Pin9  SDO/MISO  -   -         FOR SD CARD
