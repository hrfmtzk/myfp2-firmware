//-----------------------------------------------------------------------
// myFocuserPro2 Focuser Config File EASYDRIVER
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
// The Global variables should be less than 60-70% (if debugging is enabled
// then the Global variable usage will exceed the safety limit and make 
// the sketch unusable). 
// 
// If either these are too high, you will need to disable an option to 
// decrease the Sketch size and Global var size to recommended levels
// 
// Refer to the spreadsheet Options Program Size for more information


//-----------------------------------------------------------------------
// SPECIFY DRIVER BOARD HERE
//-----------------------------------------------------------------------
// DO NOT CHANGE
#define DRVBRD EASYDRIVER_PK


//-----------------------------------------------------------------------
// SOFTWARE OPTIONS
//-----------------------------------------------------------------------
// To enable the super slow jogging, uncomment the next line
//#define SUPERSLOWJOG 1


//-----------------------------------------------------------------------
// USER CONFIGURATION END: DO NOT EDIT BELOW THIS LINE
//-----------------------------------------------------------------------
// check DRVBRD
#if !defined(DRVBRD)
#error "DRVBRD is not defined in config.h"
#endif

#if !defined(PB_STEPS)
#define PB_STEPS 1
#endif


#endif
