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

enum tempprobes { DS18B20, DHT11, DHT21, DHT22, DHT33 };

enum MotorType { MOTOR_28BYJ, MOTOR_28BYJ_S8, MOTOR_35BYJ_412B};

// myFocuserPro2 struct for holding all controller values
struct config_t {
  int validdata;                    // if this is 99 then data is valid
  long fposition;                   // last focuser position
  long maxstep;                     // max steps
  double stepsize;                  // the step size in microns, ie 7.2, minimum value is 0.001 microns
  int  stepmode;                    // stepping mode, full, half, 1/4, 1/8. 1/16. 1/32 [1.2.4.8.16.32.64.128.256]
  byte reversedirection;            // reverse direction
  byte coilpower;                   // coil pwr
  byte tempmode;                    // temperature display mode, Celcius=1, Fahrenheit=0
  byte stepsizeenabled;             // if 1, controller returns step size
  byte delayaftermove;              // delay after movement is finished
  byte backlashsteps_in;            // number of backlash steps to apply for IN moves
  byte backlashsteps_out;           // number of backlash steps to apply for OUT moves
  byte focuserdirection;            // keeps track of last focuser move direction
  byte backlash_in_enabled;         // enable or disable backlash compensation for IN
  byte backlash_out_enabled;        // enable or disable backlash compensation for OUT
  byte motorspeed;                  // speed of stepper motor
  int stepdelay;
};

extern struct config_t myfocuser;

#define FOCUSERUPPERLIMIT 400000L   // arbitary focuser limit up to 400,000
#define FOCUSERLOWERLIMIT 1024L     // lowest value that maxStep can be
#define DEFAULTMAXSTEP 10000L       // default value for maxStep
#define DEFAULTPOSITION 5000L       // default value for Position
#define ENDMOVEDELAY 5000L          // Time to wait after a move before disabling coil power

#define DEFAULTSTEPMODE 1           // Default step mode
#define DEFAULTSTEPSIZE 50.0        // This is the default setting for the step size in microns
#define MAXIMUMSTEPSIZE 100.0       // This is the maximum for stepsize, 100 microns

#define MOVINGIN 0                  // direction of focuser moving inwards towards 0
#define MOVINGOUT 1                 // direction of focuser moving outwards towards maxstep
#define MOTORSPEEDDELAY 5000L       // delay between motor pulses
#define SLOWSPEEDJOGDELAY 250       // milliseconds delay for slow speed jogging

#define EEPROMSIZE 1024             // ATMEGA328P 1024 EEPROM
#define EEPROMWRITEINTERVAL 10000L  // interval in milliseconds to wait after a move before writing settings to EEPROM, 10s
#define VALIDDATAFLAG 99            // valid eeprom data flag

#define CELCIUS 1
#define FAHRENHEIT 0

#define EOC '#'                     // end of command
#define QUEUELENGTH 4               // number of commands that can be saved in the serial queue
#define SERIALPORTSPEED 9600        // 9600, 14400, 19200, 28800, 38400, 57600




//-----------------------------------------------------------------------
// DEBUGGING
//-----------------------------------------------------------------------
// do not change - leave this commented out
//#define DEBUG 1

#if defined(DEBUG)                                     //Macros are usually in all capital letters.
#define DebugPrint(...) Serial.print(__VA_ARGS__)      //DPRINT is a macro, debug print
#define DebugPrintln(...) Serial.println(__VA_ARGS__)  //DPRINTLN is a macro, debug print with new line
#else
#define DebugPrint(...)  //now defines a blank line
#define DebugPrintln(...)
#endif

// do not change - leave this commented out
//#define HPSWDEBUG 1

#if defined(HPSWDEBUG)
#define HPSWDebugPrint(...) Serial.print(__VA_ARGS__)
#define HPSWDebugPrintln(...) Serial.println(__VA_ARGS__)
#else
#define HPSWDebugPrint(...)
#define HPSWDebugPrintln(...)
#endif

#endif