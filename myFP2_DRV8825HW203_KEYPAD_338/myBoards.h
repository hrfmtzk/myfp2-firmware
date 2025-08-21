//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef myBoards_h
#define myBoards_h

#include <Arduino.h>

// motorspeeds
#if !defined(SLOW)
#define SLOW 0  
#endif
#if !defined(MED)
#define MED 1
#endif
#if !defined(FAST)
#define FAST 2
#endif

// stepmodes
#if !defined(STEP1)
#define STEP1 1  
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
#define MAXSTEPMODE 32
#endif

#define DRV8825DIR 3
#define DRV8825STEP 4
#define DRV8825ENABLE 8
#define DRV8825M2 5
#define DRV8825M1 6
#define DRV8825M0 7

#define MOTORPULSETIME 3  // drv8825 driver board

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

  int get_motortimerinterval(void);
  int get_stepdelay(void);

  int get_stepmode(void);
  void set_stepmode(void);

private:
  byte boardtype;  // DRV8825HW203KEYPAD
  bool _motortimerstate;
};


#endif
