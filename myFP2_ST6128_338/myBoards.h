//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------

#ifndef myBoards_h
#define myBoards_h

#include <Arduino.h>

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
#define MAXSTEPMODE 128
#endif

// Set the stepmode on the board using jumpers, define it here, ONLY ONE
#define ST6128STEPMODE STEP16

#ifndef ST6128STEPMODE
#error  "ERROR you must have ST6128STEPMODE defined"
#endif

#define dhtdata 2  // DHT22 sensor connected to pin 2

#define MYDIR 3           // wire to DIR+
#define MYSTEP 4          // wire to PUL+
#define MYENABLE 8        // wire to ENA+
#define MOTORPULSETIME 3  // ST6128 requires minimum 2uS pulse to step

#define MSDELAY 6000

/*
  CONNECTIONS
  Arduino   ST6128
  D8    ENA+
  D4    PUL+
  D3    DIR+
  GND   ENA-, PUL-, DIR-, DC-

  12VDC PSU
  +VE   DC+
  -VE   DC-, Arduino GND

  // ST6128 CONNECTIONS
// DC+ 12V
// DC- GND
// B- STEPPER MOTOR COIL 2 BLACK
// B+ STEPPER MOTOR COIL 2 GREEN
// A- STEPPER MOTOR COIL 1 BLUE
// A+ STEPPER MOTOR COIL 1 RED
// PUL+ D4
// PUL- GND
// DIR+ D3
// DIR- GND
// ENA+ D8
// ENA- GND
*/

class DriverBoard {
public:
  DriverBoard(byte);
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
  int inputPins[4];  // The input pin numbers for ULN2003 and L298N boards
  byte boardtype;    // DRV8825 | ULN2003 | L298N
  bool _motortimerstate;
};

/* The driver is an ST6128 from StepperOnLine Motors&Electronics

  http://www.omc-stepperonline.com/bipolar-stepper-motor-driver-max-2a-current-128-high-subdivision-st6128-p-245.html
  $19.65 + Shipping

  or this unit from ebay
  http://www.ebay.com/itm/New-THB6128-Stepper-Motor-Driver-Board-For-24-28-39-42-Motors-2A-/251244889227?hash=item3a7f5cc48b
  $15.84USD

  or
  http://www.aliexpress.com/item/Thb6128-stepper-motor-driver-board-128-2a-motor/32360806327.html?spm=2114.01020208.3.19.4cgrYF&ws_ab_test=201556_1,201527_4_71_72_73_74_75,201560_2
  $15.42USD

*/

#endif
