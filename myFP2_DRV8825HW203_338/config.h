//-----------------------------------------------------------------------
// myFocuserPro2 Focuser Config File DRV8825HW203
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
// PCB  DRV8825HW203_FIRBT
// BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP.IR

// PCB  DRV8825HW203_FRE
// BUZ.LEDs.LCD.OLED.HPSW.SPWR.TMP.RE

// PCB DRV8825HW203_M_MT_F_BT 
// BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

// Stripboard DRV8825_HW203_FIR
// BUZ.LEDs.TMP.IR

// Stripboard DRV8825_HW203_FRE_S
// BUZ.LEDs.TMP.RE

// Stripboard DRV8825_HW203_MT
// BUZ.LEDs.TMP

// Stripboard DRV8825_HW203_TFT2_2
// BUZ.LEDs.TMP.TFT


//-----------------------------------------------------------------------
// SPECIFY DRIVER BOARD HERE
//-----------------------------------------------------------------------
//#define DRVBRD	 DRV8825HW203_FIRBT
// PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP.IR

#define DRVBRD	 DRV8825HW203_FRE
// PCB: BUZ.LEDs.LCD.OLED.HPSW.SPWR.TMP.RE

//#define DRVBRD   DRV8825HW203_M_MT_F_BT
// PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

//#define DRVBRD  DRV8825_HW203_FIR
// Stripboard: BUZ.LEDs.TMP.IR

//#define DRVBRD  DRV8825_HW203_FRE
// Stripboard: BUZ.LEDs.LCD.OLED.TMP.RE

//#define DRVBRD  DRV8825_HW203_MT
// Stripboard: BUZ.LEDs.TMP


//-----------------------------------------------------------------------
// INPUT DEVICES
// HOME POSITION SWITCH, STEPPER POWER DETECT, TEMPERATURE PROBE, PUSH BUTTONS
//-----------------------------------------------------------------------
// do NOT uncomment HOMEPOSITIONSWITCH if you do not have the switch fitted
// To enable the HOMEPOSITION SWITCH, uncomment the nextline
//#define HOMEPOSITIONSWITCH 1

// This prevents the stepper motor moving when 12V to the stepper is OFF
// and needs special circuitry or has no effect. To enable the 12V power
// detect to the stepper motor, uncomment the next line (only available on some boards)
//#define STEPPERPWRDETECT 1

// To enable the temperature probe, uncomment next line
//#define TEMPERATURE_PROBE 1

// To enable a Rotary encoder. uncomment the next line (only available on some boards)
//#define ROTARYENCODER 1

// To enable an Infra-red Remote, uncomment the next line (only available on some boards)
//#define INFRARED 1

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

// provided by IL, enables the serialEventRun function for a Micro
// To enable support when usng a Micro instead of a Nano, uncomment the next line
//#define CONTROLLERISAMICRO 1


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
// CHECKS: DO NOT CHANGE
//-----------------------------------------------------------------------
// check DRVBRD
#if !defined(DRVBRD)
#error "DRVBRD is not defined in config.h"
#endif

#if !defined(PB_STEPS)
#define PB_STEPS 1
#endif

// PCB  DRV8825HW203_FIRBT
// BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP.IR
#if (DRVBRD == DRV8825HW203_FIRBT)
#if defined(ROTARYENCODER)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#endif

// PCB  DRV8825HW203_FRE
// BUZ.LEDs.LCD.OLED.HPSW.SPWR.TMP.RE
#if (DRVBRD == DRV8825HW203_FRE)
#if defined(INFRARED)
#error "INFRARED NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#if defined(PUSHBUTTONS)
#error "PUSHBUTTONS NOT SUPPORTED"
#endif
#endif

// PCB DRV8825HW203_M_MT_F_BT 
// BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP
#if (DRVBRD == DRV8825HW203_M_MT_F_BT)
#if defined(INFRARED)
#error "INFRARED NOT SUPPORTED"
#endif
#if defined(ROTARYENCODER)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#endif

// Stripboard DRV8825_HW203_FIR
// BUZ.LEDs.TMP.IR
#if (DRVBRD == DRV8825_HW203_FIR)
#if defined(HOMEPOSITIONSWITCH)
#error "HOMEPOSITIONSWITCH NOT SUPPORTED"
#endif
#if defined(PUSHBUTTONS)
#error "PUSHBUTTONS NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "BLUETOOTH NOT SUPPORTED"
#endif
#if defined(STEPPERPWRDETECT)
#error "STEPPERPWRDETECT NOT SUPPORTED"
#endif
#if defined(ROTARYENCODER)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#endif

// Stripboard DRV8825_HW203_FRE
// BUZ.LEDs.TMP.RE
#if (DRVBRD == DRV8825_HW203_FRE)
#if defined(HOMEPOSITIONSWITCH)
#error "HOMEPOSITIONSWITCH NOT SUPPORTED"
#endif
#if defined(PUSHBUTTONS)
#error "PUSHBUTTONS NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "BLUETOOTH NOT SUPPORTED"
#endif
#if defined(STEPPERPWRDETECT)
#error "STEPPERPWRDETECT NOT SUPPORTED"
#endif
#if defined(INFRARED)
#error "INFRARED NOT SUPPORTED"
#endif
#if (DISPLAYTYPE == DISPLAY_NOKIA)
#error "DISPLAY_NOKIA NOT SUPPORTED"
#endif
#endif

// Stripboard DRV8825_HW203_MT
// BUZ.LEDs.TMP
#if (DRVBRD == DRV8825_HW203_MT)
#if defined(HOMEPOSITIONSWITCH)
#error "HOMEPOSITIONSWITCH NOT SUPPORTED"
#endif
#if defined(PUSHBUTTONS)
#error "PUSHBUTTONS NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "BLUETOOTH NOT SUPPORTED"
#endif
#if defined(STEPPERPWRDETECT)
#error "STEPPERPWRDETECT NOT SUPPORTED"
#endif
#if defined(INFRARED)
#error "INFRARED NOT SUPPORTED"
#endif
#if defined(ROTARYENCODER)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if defined(DISPLAYTYPE)
#error "DISPLAYS NOT SUPPORTED"
#endif
#endif

// rotary encoder
#if defined(ROTARYENCODER)
#if defined(INFRARED)
#error "ROTARYENCODER together with INFRARED NOT SUPPORTED"
#endif
#if defined(BLUETOOTH)
#error "ROTARYENCODER together with BLUETOOTH NOT SUPPORTED"
#endif
#if defined(PUSHBUTTONS)
#error "ROTARYENCODER together with PUSHBUTTONS NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825HW203_FIRBT)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825HW203_M_MT_F_BT)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825_HW203_FIR)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825_HW203_MT)
#error "ROTARYENCODER NOT SUPPORTED"
#endif
#endif

// infrared
#if defined(INFRARED)
#if (DRVBRD == DRV8825HW203_FRE)
#error "INFRARED NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825HW203_M_MT_F_BT)
#error "INFRARED NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825_HW203_FRE)
#error "INFRARED NOT SUPPORTED"
#endif
#if (DRVBRD == DRV8825_HW203_MT)
#error "INFRARED NOT SUPPORTED"
#endif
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


#endif
