//-----------------------------------------------------------------------
// myFocuserPro2 Definitions
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef myDefines_h
#define myDefines_h

#include <Arduino.h>


//-----------------------------------------------------------------------
// GLOBAL DEFINES - DO NOT CHANGE
//-----------------------------------------------------------------------

// Machine states
enum StateMachineStates { State_Idle,
                          State_InitMove,
                          State_ApplyBacklash,
                          State_Moving,
                          State_SetHomePosition,
                          State_FindHomePosition,
                          State_MoveEnded,
                          State_DelayAfterMove,
                          State_FinishedMove };

// myFocuserPro2 struct for holding all controller values
struct config_t {
  int validdata;              // if this is 99 then data is valid
  long fposition;             // last focuser position
  long maxstep;               // max steps
  byte reversedirection;      // reverse direction
  byte coilpower;             // coil pwr
  byte display_updateonmove;  // update position on lcd when moving
  byte delayaftermove;        // delay after movement is finished
  byte backlashsteps_in;      // number of backlash steps to apply for IN moves
  byte backlashsteps_out;     // number of backlash steps to apply for OUT moves
  byte focuserdirection;      // keeps track of last focuser move direction
  byte backlash_in_enabled;   // enable or disable backlash compensation for IN
  byte backlash_out_enabled;  // enable or disable backlash compensation for OUT
  byte tcdirection;           // temperature compensation in or out
  byte motorspeed;            // speed of stepper motor
  byte display_option;        // which display pages to show. pg0-pg6 [7 pages]
  int stepdelay;
};

extern struct config_t myfocuser;

#define HPSWPIN 12  // home position switch is on D12
#define TEMPPIN 2   // temperature probe on pin 2, use 4.7k pullup
// BUZZER
#define BUZZERPIN A3
// HOME POSITION SWITCH
#define HPSWPIN 12  // home position switch is on D12
// IN OUT LEDs
#define INLED A1   // in led
#define OUTLED A2  // out led
// STEPPER POWER
#define STEPPERDETECTPIN A7  // determine if 12V stepper power in ON or


#define EOC '#'               // end of command
#define QUEUELENGTH 3         // number of commands that can be saved in the serial queue
#define SERIALPORTSPEED 9600  // 9600, 14400, 19200, 28800, 38400, 57600


#define FOCUSERUPPERLIMIT 400000L  // arbitary focuser limit up to 400,000
#define FOCUSERLOWERLIMIT 1024L    // lowest value that maxStep can be
#define DEFAULTMAXSTEP 10000L      // default value for maxStep
#define DEFAULTPOSITION 5000L      // default value for Position
#define ENDMOVEDELAY 5000L         // Time to wait after a move before disabling coil power

#define DEFAULTSTEPMODE 1      // Default step mode
#define DEFAULTSTEPSIZE 50.0   // This is the default setting for the step size in microns
#define MAXIMUMSTEPSIZE 100.0  // This is the maximum for stepsize, 100 microns
#define HOMESTEPS 200          // Prevent searching for home position switch never returning, this should be > than # of steps between closed and open

#define MOVINGIN 0             // direction of focuser moving inwards towards 0
#define MOVINGOUT 1            // direction of focuser moving outwards towards maxstep
#define MOTORSPEEDDELAY 5000L  // delay between motor pulses

#define EEPROMSIZE 1024             // ATMEGA328P 1024 EEPROM
#define EEPROMWRITEINTERVAL 10000L  // interval in milliseconds to wait after a move before writing settings to EEPROM, 10s
#define VALIDDATAFLAG 99            // valid eeprom data flag

#define DEFAULT_PAGETIME 5      // in seconds, the time that a page is displayed before a new page is shown
#define DISPLAY_PAGETIME_MAX 7  // 7s
#define DISPLAY_PAGETIME_MIN 2  // 2s
#define DISPLAY_STEPCOUNT 15    // the number of steps moved which triggers an lcd update when moving, do not make too small
#define LCDADDRESS 0x27         // some LCD displays maybe at 0x3F, use I2Cscanner to find the correct address

#define CELCIUS 1
#define FAHRENHEIT 0

#define DISPLAY_LCD1602 1  // 16 character, 2 lines


#endif