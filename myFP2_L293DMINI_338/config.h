//-----------------------------------------------------------------------
// myFocuserPro2 Focuser Config File L293DMINI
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
// BOARDS SUPPORTED
//-----------------------------------------------------------------------
// PCB L293DMINI_M_MT_F_BT
// BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

// PCB L293DMINI_NOKIA
// BUZZ.LEDs.NOKIA.PB.SPWR.TMP

// Stripboard L293DMINI_M_MT_F
// BUZZ.LEDs.LCD.OLED.PB.TMP


// -----------------------------------------------------------------------------
// SPECIFY DRIVER BOARD HERE
// -----------------------------------------------------------------------------
// DRIVER BOARDS - Please specify your driver board here, only 1 can be defined, see #define DRVBRD lines
// Set DRVBRD to the correct driver board, ONLY ONE!!!! - uncomment the correct line for your controller
#define DRVBRD L293DMINI_M_MT_F_BT  // PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

//#define DRVBRD L293DMINI_NOKIA		// PCB: BUZZ.LEDs.NOKIA.PB.SPWR.TMP

//#define DRVBRD L293DMINI_M_MT_F 	// Stripboard: BUZZ.LEDs.LCD.OLED.PB.TMP


// YOU NEED TO SET STEPSPERREVOLUTION IN myBoards.h


//-----------------------------------------------------------------------
// INPUT DEVICES
// HOME POSITION SWITCH, STEPPER POWER DETECT, TEMPERATURE PROBE, PUSH BUTTONS
//-----------------------------------------------------------------------
// do NOT uncomment HOMEPOSITIONSWITCH if you do not have the switch fitted
// Not available on NOKIA board or TFT22
// To enable the HOMEPOSITION SWITCH, uncomment the nextline
//#define HOMEPOSITIONSWITCH 1

// This prevents the stepper motor moving when 12V to the stepper is OFF - needs special circuitry or has no effect
// Not available on NOKIA board or TFT22
// To enable the 12V power detect to the stepper motor, uncomment the next line  (only available on some boards)
//#define STEPPERPWRDETECT 1

// To enable the temperature probe, uncomment next line
//#define TEMPERATURE_PROBE 1

// To enable the Push Buttons for manual focusing, uncomment the next line
//#define PUSHBUTTONS 1

// To specify the number of motor steps to move for 1 push button press
// change the 1 value for PB_STEPS below. The max value should be 1/2 the
// focuser step size, [1-255 is the range]. If you set PB_STEPS to 0
// then the push buttons will not move the focuser.
//#define PB_STEPS 1


//-----------------------------------------------------------------------
// OUTPUT DEVICES
// BUZZER AND LEDS
//-----------------------------------------------------------------------
// Buzzer is used as a power on boot test, and with push-buttons as a
// feedback for push button operation
// To enable the buzzer, uncomment the next line
//#define BUZZER 1

// To enable the IN-OUT LEDS, uncomment the next line
//#define INOUTLEDS 1


//-----------------------------------------------------------------------
// CONTROLLER CONNECTION OPTIONS: BLUETOOTH, CONTROLLERISAMICRO
//-----------------------------------------------------------------------
// To enable bluetooth, uncomment the next line  (only available on some boards)
//#define BLUETOOTH 1


//-----------------------------------------------------------------------
// SOFTWARE OPTIONS
//-----------------------------------------------------------------------
// To enable the super slow jogging, uncomment the next line
//#define SUPERSLOWJOG 1


//-----------------------------------------------------------------------
// LCD LIQUID CRYSTAL DISPLAY, I2C
// Uncomment one of the following LCDxxxx lines depending upon your lcd type
//-----------------------------------------------------------------------
//#define DISPLAYTYPE  DISPLAY_LCD1602 // 16 character, 2 lines
//#define DISPLAYTYPE  DISPLAY_LCD1604 // 16 character, 4 lines
//#define DISPLAYTYPE  DISPLAY_LCD2004 // 20 character, 4 lines


//-----------------------------------------------------------------------
// OLED DISPLAY I2C
//-----------------------------------------------------------------------
//#define DISPLAYTYPE DISPLAY_OLED12864 // 128x64, 0.96" 16 character, 8 lines

// Select the correct driver chip for the OLED 
//#define USE_SSD1306 1  // For the OLED 128x64 0.96" display using the SSD1306 driver, uncomment this line
//#define USE_SSH1106 2 // For the OLED 128x64 1.3" display using the SSH1106 driver, uncomment this line


//-----------------------------------------------------------------------
// NOKIA DISPLAY 5110
//-----------------------------------------------------------------------
//#define DISPLAYTYPE DISPLAY_NOKIA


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

#if defined(DISPLAYTYPE)
#if (DISPLAYTYPE == DISPLAY_OLED12864)
#if defined(USE_SSD1306) && defined(USE_SSH1106)
#error "Both USE_SSD1306 and USE_SSH1106 is defined, only enable one if using DISPLAY_OLED12864"
#endif
#if !defined(USE_SSD1306) && !defined(USE_SSH1106)
#error "You must enable either USE_SSD1306 or USE_SSH1106 for DISPLAY_OLED12864"
#endif
#endif
#endif

// BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP
#if (DRVBRD == L293DMINI_M_MT_F_BT)
#if (DISPLAY_TYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#endif

// BUZZ.LEDs.NOKIA.PB.SPWR.TMP
#if (DRVBRD == L293DMINI_NOKIA)
#if (DISPLAYTYPE == DISPLAY_LCD1602) || (DISPLAYTYPE == DISPLAY_LCD1604) || (DISPLAYTYPE == DISPLAY_LCD2004)
#error "DISPLAY_LCDxxxx NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_OLED12864)
#error "DISPLAY_OLED12864 NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "BLUETOOTH NOT SUPPORTED"
#endif
#if defined(HOMEPOSITIONSWITCH)
#error "HOMEPOSITIONSWITCH NOT SUPPORTED"
#endif
#endif

// BUZZ.LEDs.LCD.OLED.PB.TMP
#if (DRVBRD == L293DMINI_M_MT_F)
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "BLUETOOTH NOT SUPPORTED"
#endif
#if defined(HOMEPOSITIONSWITCH)
#error "HOMEPOSITIONSWITCH NOT SUPPORTED"
#endif
#if defined(STEPPERPWRDETECT)
#error "STEPPERPWRDETECT NOT SUPPORTED"
#endif
#endif


#endif
