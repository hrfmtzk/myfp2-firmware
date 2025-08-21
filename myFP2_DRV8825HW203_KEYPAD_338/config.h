//-----------------------------------------------------------------------
// myFocuserPro2 Focuser Config File DRV8825
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#if !defined(config_h)
#define config_h

#include <Arduino.h>
#include "myBoardDefs.h"
#include "defines.h"


//-----------------------------------------------------------------------
// WARNING: SKETCH AND GLOBAL VARIABLE SIZE LIMITS
//-----------------------------------------------------------------------
// When enabling options in this file, you will need to try and keep the 
// Arduino sketch and Global variables to allow the Arduino chip to 
// work without running out of space, which results in random reboots and 
// the Serial interface not working.
// 
// When the sketch is compiled, these messages are found in the Output 
// Window and looks like
//      Sketch uses 26548 bytes (86%) of program storage space. Maximum is 30720 bytes.
//      Global variables use 973 bytes (47%) of dynamic memory
//
// The sketch usage should be less that 83% most of the time (varies on 
// what is enabled.) Higher sketch usage will result in errors and 
// unexpected values being returned.
//
// The Global variables should be less than 80%. Do not enable debugging
// 
// If either these are too high, you will need to disable an option to 
// decrease the Sketch size and Global var size to recommended levels
// 
// Refer to the spreadsheet Options Program Size for more information


//-----------------------------------------------------------------------
// BOARD SUPPORTED
//-----------------------------------------------------------------------
// DRV8825HW203_M_MT_F_BT PCB + DRV8825HW203_KEYPAD4x4 sub-board
// LCD.HPSW.TMP.4x4Keys
// All other options cannot be used


// -----------------------------------------------------------------------------
// BOARD: DO NOT CHANGE
// -----------------------------------------------------------------------------
#define DRVBRD DRV8825HW203_KEYPAD4x4


//-----------------------------------------------------------------------
// HOME POSITION SWITCH AND STEPPER MOTOR POWER DETECT
//-----------------------------------------------------------------------
// do NOT uncomment HOMEPOSITIONSWITCH if No switch is fitted
// To enable the HOMEPOSITION SWITCH, uncomment the next line
//#define HOMEPOSITIONSWITCH 1


//-----------------------------------------------------------------------
// TEMPERATURE PROBE SETTINGS
//-----------------------------------------------------------------------
// To enable the Temperature probe, uncomment next line
#define TEMPERATURE_PROBE 1


// Define the Temperature refresh rate between temperature conversions (in milliseconds, 3000 = 3s)
#define TEMPERATURE_REFRESHRATE 3000L 

// Define the Temperature Coefficient value, Motor Steps per Degree Celsius
#define TEMPERATURE_COEFFICIENT 33

// Define the Temperature Resolution value, 9=0.5 degree, 10=0.25 degree .. 12
#define TEMPERATURE_RESOLUTION 10

// Define the Temperature mode setting, either Celsius OR Fahrenheit
#define TEMPERATURE_MODE CELCIUS
//or
//#define TEMPERATURE_MODE FAHRENHEIT


//-----------------------------------------------------------------------
// LCD DISPLAY
//-----------------------------------------------------------------------
// The only display supported is LCD1602 // 16 character, 2 lines

// LCD DISPLAY PAGE TIME
// To change the Page Time _DISPLAYPAGETIME, use 2-10 (seconds), default 5
#define _DISPLAYPAGETIME 5


//-----------------------------------------------------------------------
// STEP MODE
// Set the Step Mode, DRV8825 (1,2,4,8,16,32) ULN2003 and L298N (1,2)
//-----------------------------------------------------------------------
#define STEP_MODE STEP1  // STEP1 to STEP32


//-----------------------------------------------------------------------
// STEPSIZE
// Set the Step Size value (0-50)
//-----------------------------------------------------------------------
#define STEP_SIZE 50.0






//-----------------------------------------------------------------------
// USER CONFIGURATION END: DO NOT EDIT BELOW THIS LINE
//-----------------------------------------------------------------------
// check DRVBRD
#if !defined(DRVBRD)
#error "DRVBRD is not defined in config.h"
#endif

#if !defined(_DISPLAYPAGETIME)
#error "_DISPLAYPAGETIME is NOT defined in config.h"
#endif 

#if (_DISPLAYPAGETIME < DISPLAY_PAGETIME_MIN)
#error "_DISPLAYPAGETIME is too low ( < 2 ) in config.h"
#endif

#if (_DISPLAYPAGETIME > DISPLAY_PAGETIME_MAX)
#error "_DISPLAYPAGETIME is too high ( > 10 ) in config.h"
#endif

#if !defined(STEP_MODE)
#error "STEP_MODE is not defined"
#endif

#if !defined(STEP_SIZE)
#error "STEP_SIZE is not defined"
#endif

#if !defined(TEMPERATURE_COEFFICIENT)
#error "TEMPERATURE_COEFFICIENT is not defined"
#endif

#if !defined(TEMPERATURE_RESOLUTION)
#error "TEMPERATURE_RESOLUTION is not defined"
#endif

#if !defined(TEMPERATURE_MODE)
#error "TEMPERATURE_MODE is not defined"
#endif

#if !defined(TEMPERATURE_REFRESHRATE)
#error "TEMPERATURE_REFRESHRATE is not defined. This MUST be defined"
#endif

#if (TEMPERATURE_REFRESHRATE < 2500L)
#error "TEMPERATURE_REFRESHRATE is too tow. Range is 3000-10000"
#endif

#endif 

