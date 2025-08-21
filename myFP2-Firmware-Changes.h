------------------------------------------------------------
myFocuserPro2, myFP2
Copyright Robert Brown 2014-2024. All Rights Reserved.
This project is protected by International Copyright Law.
Permission is granted for personal and Academic/Educational use only.
Software distributed under MIT License https://opensource.org/licenses/MIT


------------------------------------------------------------
Arduino IDE: The recommended IDE is 2.3.3
------------------------------------------------------------
The firmware zip file contains
 - firmware for all driver boards
 - test programs
 - library files (in the folder "Libraries_To_Install", add using Library Manager

Project URL
https://sourceforge.net/projects/arduinoascomfocuserpro2diy/

Project Documentation
https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/Documentation/

Sample Videos
https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/Documentation/Official%20Videos.txt/download
https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/Documentation/User%20Videos.txt/download

Gerbers for PCB's
Each board type has its own folder. Open the folder to locate the xxx_Gerbers.zip file
https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/BOARDS%20PCB/


------------------------------------------------------------
General changes across all firmware versions are listed here
------------------------------------------------------------


338 11-Oct-2024
Warning: You must run ClearEEPROM before updating to 338
Fix for Display Update error 


337 27-Sep-2024
Fix for RE ignoring moves
Fix for hpsw define error 


TODO
Update all files, hpsw and re changes
#define A4998_M_MT_F_BT 100  // A4998_M_MT_F_BT PCB. BT.BUZ.LEDs.LCD.OLED.HPSW.SPWR.TMP

// myFP2_DRV8825 supports
#define DRV8825_M_MT_F_BT 104  // DRV8825_M_MT_F_BT PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP
#define DRV8825_RE 105         // DRV8825_RE Stripboard: BUZ.LEDs.LCD.OLED.TMP.RE

// myFP2_DRV8825HW203 supports
#define DRV8825HW203_M_MT_F_BT 108  // DRV8825HW203_M_MT_F_BT PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP
#define DRV8825HW203_FRE 109        // DRV8825HW203_FRE PCB: BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP.RE
#define DRV8825HW203_FIRBT 110      // DRV8825HW203_FIRBT PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP.IR
#define DRV8825_HW203_FRE 113       // DRV8825_HW203_FRE Stripboard: BUZ.LEDs.TMP.RE

#define DRV8825HW203_KEYPAD4x4 116  // DRV8825HW203_M_MT_F_BT PCB + DRV8825HW203_KEYPAD4x4 sub-board \
                                    // LCD1602.HPSW.TMP.4x4Keys


// myFP2_EASYDRIVER_M_MT_F_BT supports
#define EASYDRIVER_M_MT_F_BT 117  // EasyDriver PCB M_MT_F_BT: BT.BUZZ.LEDs.LCD.OLED.PB.HPSW.TMP.SPWR

// myFP2_EASYDRIVER_RE supports
#define EASYDRIVER_FRE 119  // EasyDriver PCB + Rotary Encoder: BUZZ.LEDs.LCD.OLED.HPSW.SPWR.TMP.RE
#define EASYDRIVER_RE 120   // EasyDriver Stripboard: BUZ.LEDs.LCD.OLED.TMP.RE

// myFP2_L293DMINI supports
#define L293DMINI_M_MT_F_BT 123  // L293DMINI_M_MT_F_BT PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.TMP.SPWR

// myFP2_L298N supports
#define L298N_M_MT_F_BT 126  // L298N_M_MT_F_BT PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

// myFP2_L9110S supports
#define L9110S_M_MT_F_BT 129   // L9110S_M_MT_F_BT PCB: BT.BUZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP

// myFP2_TB6612FNG supports
#define TB6612FNG_M_MT_F_BT 133  // TB6612FNG_M_MT_F_BT PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.SPWR.TMP


// myFP2_TMC2209SG supports (One PCB supports both TMC2209 and TMC2225 versions)
#define TMC2209 135  // TMC2225-TMC2209 PCB: BUZZ.LEDs.LCD.OLED.PB.HPSW.SPWR.TMP.SG
// myFP2_TMC2225 supports
#define TMC2225 136  // TMC2225-TMC2209 PCB: BUZZ.LEDs.LCD.OLED.PB.HPSW.SPWR.TMP

// myFP2_ULN2003 supports
#define ULN2003_M_MT_F_BT 137           // ULN2003_M_MT_F_BT PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.TMP.SPWR
#define ULN2003_M_MT_F_BT_IR_RE_BT 138  // ULN2003_M_MT_F_BT_IR_RE_BT PCB: BT.BUZZ.LEDs.LCD.OLED.HPSW.IR.PB.RE.TMP.SPWR




336 22-Jul-2024
[Using Arduino IDE 2.3.2]
Add display_found, tempcompavailable
Add bootup messages to display by default
Add update position to jogging, irremote, pushbutton, rotary encoder
Delete SHOWBOOTMSGS
Move display update code into .ino file
Rewrite Push Button code (significant rewrite)
Rewrite DisplayInit(), DisplayUpdatePosition(), DisplayUpdatePages()
Rewrite temperature Update code
Fix coil power not releasing when move ends
Fix errors in move()
Fix for flickering LCD 
Fix undefined error cmdstr when DEBUG is enabled


335 06-Jun-2024
Fix errors in serialcomms.h case 22, case 56
Fix error in myBoards.cpp set_motorpower()


334 08-Apr-2024
All project boards (PCB and Stripboard) rewritten and updated, 
 - Add parts list, cross reference parts
 - Add option lists to each board (BT.BUZZ.LEDs.LCD.OLED.HPSW.PB.TMP.SPWR)
 - Add motor types to ULN2003 firmware
 - Create new board PCB_ULN2003_M_MT_F_IR_RE_BT
 - Create a xx_All.zip file for each board (includes all files for that board)
 - Fix errors and warnings in L298P Keyes Motor Shield
 - Renumber board types in myBoardDefs.h 
 - Updates to the boards using Motor Shields, and more detailed information
    - Adafruit_MotorShield_V2
    - L293D_SHIELD_UNO
    - L298P_SHIELD_UNO
    - L293DMINI_TFT 

.ino
 - Add correct externs for functions
 - Add display update of position to moves, push buttons, jogging
 - Fix state moving to display position changes, NOT page changes
 - Group #defines and associated code together for each major define type
 - Update declarations for driverboard, display type, temperature probe
           
config.h 
  - focuserconfig renamed as config  
  - consistent format and sections used in the config.h file  
  - include warning on program sketch size and data space
  - include list of supported boards 
  - add board description (PCB or Stripboard) and board options (BUZZ.LEDs.LCD.OLED.PB.TMP)
  - change TEMPERATUREPROBE to TEMPERATURE_PROBE
  - rewrite compilation checks to catch board type and board options errors

defines.h 
  - change #define EOFSTR '#' to #define EOC '#'
  - add defines for CELCIUS and FAHRENHEIT

Deprecate following boards/firmware 
  - myFP2F_A4998_GSC_China_334
  - DIY PCB DRV8825_HW203_OLED_RE_REV4
  - RAPS128 
  - TFT and UTF versions  

Display definitions and Display code
  - Add check for Display found when initializing display
  - Add DISPLAYTYPE to hold the type of display being used
  - Modify each display type with the same structure and methods
  - When updating position, check if display is enabled
  - When updating display pages, check for display enabled 
  - Fix errors in Nokia display code
  - Change DISPLAYPAGETIMEMAX to DISPLAY_PAGETIME_MAX
  - Change DISPLAYPAGETIMEMIN to DISPLAY_PAGETIME_MIN

myFP2F_DRV8825HW203_KEYPAD
  - Move some settings from EEPROM to static type in config.h
  - Code rewrite to reduce Program Size requirements
  - Fix for missing #endif in resetdisplay_option()

Serial comms
  - Simplify serial code cases for faster execution and reduction in program size
  - Rewrite temperature and display calls


330 24-Nov-2024
Fix for Temperature Coefficent value having limit of 255, instead of 400

329 09-Oct-2024
Improve hpsw code, move update from loop() to myBoards.cpp
Fix for Compiler warnings

328 06-Jun-2024
Fix for display initialisation

327 30-May-2024
Clean up code in loop()
Change LED mode when moving
Rewrite portions of Motor control code myBoards.cpp
Rewrite Push Button code 
  Except myFP2F_TMC2209SG_327 and myFP2F_TMC2225_327 [Software Serial clash]
Fix for get stepmode
Fix for Write EEPROM
Fix for Delay After Move
Deprecate delayeddisplayupdatestatus

326 05-May-2024
Add Number of display pages to serialcomms.h 
Rewrite logic for Home Position
Fix compiler error for Defines file (Linux)
Fix for NOKIA displays
Fix for incorrect data on LCD2004 (Philippe)
Fix for HomePositionSwitch lag time in updating hpsw state
Fix invalid display checks

325-3 27-03-2024
Add A4998 GSC firmware

325-2 26-03-2024
Fix for ULN2003 firmware compiler error no endif

325-1 20-03-2024
Rewrite Compiler checks in config.h 
Fixes for Coil Power
  myFP2_A4998_325
  myFP2_EASYDRIVER_RE_325
  myFP2_DRV8825HW203_KEYPAD_325
  myFP2_DRV8825HW203_325

325 13-03-2024
Fix for ASCOM driver v287 TempComp Issues
Fix for ULN2003 missing some display defines
Rewrite comms set() function code

324 25-12-2022
Fix backlash move stepper delay
Fix backlash not applied correctly for pushbuttons, jogging, rotary encoder
Fix duplicated code in myBoards.cpp  

322 24-12-2022
Fix for backlash steps, delay after move, pbsteps, temperature coefficient

321
Fix for Reverse Direction

320
Fix related to motor moves and timeouts

319
Improve code logic when focuser is not moving
Fix for L298N firmware move focuser issue
Fix for myFP2_AdafruitMotorShieldV2 move focuser issue

318
Fix for LED issue
Patrick

317
Fix for motor moves (crash, incorrect, not working)
Patrick and Pierre

316
Fix for stepsize
Fix for serial issues
Fix for 'checktprobe' was not declared in this scope error

315
Fix for push button steps
Add push button steps serial port so the value can be changed

314
Fix for Backlash Out enable
Improved stepper motor movement [Joël Collet, move-timer, 2021-2022, All rights reserved]
Improved handling of home position switch
Fix for ST6128, AdafruitMotorShieldV2, TMC2209SG driver boards
Add error codes, remove text messages, simplify debugging
Add push button steps feature - 1 push button = 5 [user specified] motor steps

312-1
Minor fixes to some versions

312
Fix for Home Position Switch Compile Warning 
Fix to TMC2209SG firmware Compilation error

311
Home Position Switch code changes

310
Fix for Bluetooth

309
Fix for Home Position Switch Code

308-1
Fix for Home Position Switch Code

308
Fix for TMC2209 and TMC2225 initialization
Fixes for home position switch
Fix for delayaftermove not working

307
Changes to config.h format/layout
Changes to the way Home Position is detected and handled
Changes to serial code to address issues with INDI
Changes to UTFT code in myFP2_DRV8825HW203
Introduce TMC2225 and TMC2209 support with Stall Guard
Add serial calls to get/set stall guard value for TMC2209
Fixes to some driver board code
Fixes for some code sections being ignored
Fixes for comms.h to be more compatible with INDI driver

THIS IS A MAJOR UPDATE
PLEASE SAVE YOUR CURRENT SETTINGS
AFTER SAVING YOUR SETTINGS, RUN program ClearEEPROM (in Tests folder) BEFORE    installing this firmware

306
Change stepmode to type int
Rewrite stepmode set and get functions
Move struct definition for myfocuser to defines.h
Rewrite machine states to use enum definitions
Remove unneccessary defines in defines.h
Introduce targeted debugging support
Rename controllerboard names to prefix myFP2
Rewrite home position switch code, move to myBoards class
Fix for read/write stepmode for trimac chips
Add special debug modes

305
Add support for the step mode up to 1/256 for TMC2225 driver chip
Fix issue of temp probe not working when temp is less than -10c
Fix dth22 probe not working with myFP2_ST6128
Rewrite temp probe routines
Remove unnessary #ifdef's
Fix for backlash moves associated with home position switch
Fix for backlash being applied in the wrong direction when the home position switch is closed
YOU ARE ADVISED TO FIRST ERASE EEPROM DATA USING ClearEEPROM.ino [in the Tests folder]

304
Fix for stepper power
Add TMC2225 Stepper Driver Board
REMEMBER TO INSTALL THE LIBRARY TMC2208Stepper.zip in Required Libraries folder

303
Fix for pushbuttons and coil power

302
Fix for position not being saved when using pushbuttons, irremote, jogging or rotary encoder

301
Bug Fixes
Fixes for unresponsive keypad and page display option not working

300
Move OLED pg3 to end of pg2
Updated serial comms for display on | off routines
Add case 92: and 93: to serial comms
Add displaypageoption to firmware - user can specify specific display pages to be shown
Add HALT function to IRREMOTE code
Ignore requested moves with IRREMOTE and ROTARY ENCODER if already moving

2.99
Optimize serial code
Redo OLED text display
Reduce overall code size
Fix minor bugs 
Remove define [mymyBoards.h] for backlashspeed - backlash now runs at same speed as a move
Remove define for backlash - not needed as is controlled by backlash_in_enabled and backlash_out_enabled
Remove speed change when using home position code - now runs at same speed as a move

2.98
Fix for lcd display enable/disable

2.97 
Bug fixes for temperature, eeprom and lcd updates not working correctly

2.96
Write new values to EEPROM on start

2.95
Code optimizations 
Introduce DELAYEDDISPLAYUPDATE config parameter to address push button pauses during moves
Replace time updates for temperature probe, eeprom and display with TimeCheck() function

2.94 
Fix for SSH1106 1.3" OLED displays

2.93
Fix isMoving issue with TFT displays
fix issue with lcd enable/disable
fix issue with pushbuttons not working sometimes on uno boards

2.92
reduce code size and improve speed
change to myIRremotemappings.h
implement 55/56 to change motorspeeddelay without reprogramming firmware [see pdf]
Yes/No/On/Off text to defines.h
case 74/76 Backlash status
case 89 stepperpower
Serial and BTSerial - remove fastrreply - now redundant
LCD - remove from c or F one statement, _Display->print(tempString);
move writenow = 0; into writeeeprom()
remove motorspeedchangethreshold and motorspeedchangeenable
remove switch tempprobe precision in setup()
rewrite setfocuserdefaults
case 23 altered
abbreviate debug statements in comms()
change debug in sendpacket ;
remove replystr  from comms()
change all & 0x to decimal
remove redundant test in readswitches
change debug statement in readtemp
when recieve is 0 or 1, shorten code case 36, 12, 14, 18, 23, 61, 65, 67, 73, 75, 88
change case4 in rotary encoder
remove defines for motorspeedchange etc in myBoards.h
use char [] targetpostxt and currentpostxt for oleddisplay
create postxt and startxt for lcd
aggregate initializations in setup()
eeprom start at 0 if not found later
reduce local scope in displaylcd2004pg1()
reduce local scope in displaypg2
()
reduce local scope in displaypg3
()
rename local var void displaypg1()
reduce debounce time in pushbuttons to 10ms 
fix bug in irremote code - updateirremote() 
extract display routines into seperate file
extract serial routines into seperate file
extract temperature routines into seperate file
fix bug in lcd display of pages
fig bug in Nokia 5110 display routines
fix bug in TFT display routines and compiler error

2.91 
Add fast reply to serial event and bt serial event
Fix issues with incorrect step modes
Tidy up redundant stepper motor routines in main file
Fix errorchecking when setting new maxstep value
Stepsize maximum value increased to 100.0
Fix Bluetooth errors

2.90
move pushbuttons and jogging into State_Idle
fix for stepperpower
fix minor error in HomePositionSwitch moves

2.89
Fix issue with INOUT LEDS not working during moves
Move defines to defines.h
Move debuuging defines to defines.h
Fix issue with display state enable/disable
Fix issue with display remaining ON if booting with display having been disabled
Fix issue with Home Position Switch not working
Add optional display messages for Home Position Switch (SHOWHPSWMSGS)
Rename all firmware files as myFP2xxxx to be consistent with other firmware notations (myFP2E, myFP2M, myFP2N)
Add superslowjogging option

2.88 
Port myESP32 firmware as base for myFocuserPro2 moving forward
Implement state machine based on Holger's code
Apply backlash to push buttons, jogging, rotary encoder and infra-red remote
Implement separate myboard.h/cpp file for handling driver boards, allowing easier updating in future releases
Implement driver board class to remove dependance on third party libraries
Improve speed of main loop() and response times for serial comms
Improve stepper speeds
Prevent further move requests if focuser is already moving
Allow changing of most controller functions even if moving (exception obvious things like position), eg motorspeed
Improve handling and processing of Bluetooth commands
Controller can handle higher serial speeds (115200)
Implement range checking of controller settings when loading from EEPROM to recover from possible corruption 
Reduce number of firmware files - eg, ULN2003 now handles all ULN2003 variants, L9110S handles all L9110S variants etc
Break code with section headers - this helps improve PDF document outlining changes required in new firmware
Add a few easter eggs - like being able to specify stepper speed when doing backlash
Not yet working motorspeedchange when nearing target position - code yet to be done
Code size reductions and memory space usage reductions
coilpower changes now handled immediately
Temperature Compensation Fix
Fix for stepper power detection value too high
Fix motor running slow if PushButtons are enabled

2.84
Make changes to moving when temperature compensation is enabled, this will now 
conform to ASCOM Focuser Interface V3, whilst the existing ASCOM driver based on
Interface v2 will still work but will be replaced at a later date with a Interface V3 driver
Alter logic for jogging so jogging test is before test for stepper power
Fix bug in temperature compensation for scopes with positive temperature co-efficients
Bug fix for DRV8825RE not moving correctly
Fix 12V stepper power detection value (change 900 to 700)
Adjust return code in Push Button detect

2.83
Fix error in ismoving response
Add Adafruit Motorshield V2 support

2.82
Make changes to fast reply code

2.81
Allow very small values for step size
DelayAfterMove, backlash IN steps, backlash OUT steps, motor speed change threshold now 0-255
Temperature coefficient steps - value range is now 0 - 400

2.80
Add 12V stepper power detect circuit, if 12V power not present stepper will not move when asked to step
Requires additional circuitry. All Aisler boards changed to add this support dated from 10-Jan-2019
Serial comms fix for Home Position

2.79
Controller remembers motorspeed
Please run the ClearEEPROM.ino file on the controller before programming with v279
Note that running the ClearEEPROM will erase all focuser settings

2.78
Major update - please use with Windows App 2.4.1.9 or higher
This is a MAJOR update.
It is recommended that you follow this procedure
1. Save your focuser settings using the windows application to a file
2. Run the ClearEEPROM ino file in the firmware zip file - \Tests\FocuserUtilPrograms\ClearEEPROM
3. Program the controller with firmware 278
4. Run the windows app, and restore the focuser settings from the file generated in 1. above

What are the changes
Speed improvement.
Better response
Lower memory (ram and eeprom) usage allowing new features to be added later
Add temp compensation direction for some takahaski tubes which require a negative temperature coefficient

As usual, report any issues to me,

2.77
Fixes for speeds s/m/f
Fix for delay after move

2.76 
Fix bug in tempmode C/F

2.75
Add call to get temperature mode setting, Celsius or Fahrenheight
Add call to get if there is a temperature probe
Requires WinApp 2.4.1.1 or higher

2.74
Revert back to move restrictions when in TC mode enabled

2.73 
test more changes to Push Button code
Added NOKIA 5110 LCD option to L293DMini, ULN2003 and L9110S

2.72
Another change in PB code
Remove move restrictions when in TC mode enabled

2.71
Small change in push button code

2.70
Combine Move and Home code together, bug fix for backlash issue when Home, and Home followed by Move

2.69
Changes related to compatibility with recent updates to specific client apps

2.68 
Fix backlash issue
Requires update of Windows application to latest version 2395+ and 2336+

v2.67
Rewrite temp routines to remove wait delay
Remove backlash maxsteps
changes to push button code
eeprom updates consolidated into a method
remove eeprom writes and jogging speed commands
changes to jogging, infrared and rotary encoder

v2.66
Rewrite using defines to make more configurable
Add checks to prevent home position switch never ending if not detected
Reformat display output, add LCD1604, display types now LCD1602, LCD1604 and LCD2004
Allow focuser moves when temperature compensation is enabled to conform to recent ASCOM standard changes

v2.65
Ensure firmware matches new Rev3 PCB boards

v2.64
Changes to processCommand()
Changes to clockwise() and anticlockwise()
Changes to serial events code incl bluetooth
Fix error in delayaftermove for pushbuttons, ir, jogging, re
Implement queue for received serial commands
Changes to LCD Display output
+ Bug fixes to ULN2003 and ULN2003_8S code

v2.63
Add Arduino Micro controller support: IL
Add defines for BUZZER and INOUT LEDS
Wrap include of OneWire into #define as only use for I2C
Fix error for nearinghomepos

v2.62
Backlash routines added for both IN and OUT independently, either can be enabled/disabled
Backlash steps are in range 0-50 and specified seperately for IN and OUT
Backlash settings are remembered by the controller (saved in EEPROM)
Backlash is NOT applied to push buttons or jogging
Backlash is not applied when using HOME POSITION switch

v2.61
Consolidate check code routines
Consolidate serial response routines
myXXXX libraries must be placed in myDocuments/Arduino/libraries
Complier Define Options now used to generate different firmware versions
Enable defines for BLUETOOTH, TEMPERATURE_PROBE, PUSHBUTTONS, DISPLAY, HOMEPOSITION, ROTARYENCODER, INFRARED
Reduce memory footprint
Backlash routines added for both IN and OUT independently, either can be enabled/disabled
Backlash steps are in range 0-200 and specified seperately for IN and OUT
Backlash settings are remembered by the controller (saved in EEPROM)
Backlash is NOT applied to push buttons or jogging
Backlash is not applied when using HOME POSITION switch

v2.59 18112017
Implement DelayAfterMove, provides 0-500ms delay after move and before image is taken so to prevent any blurring of star
caused by any mechanical residual movement or vibration of the stepper or focuser during focusing

v2.58
Fix errors in timer overflows
Change in temp comp

v2.57 20072017
Changes for compatibility with IDE v1.8.3
Changes to halfstepper code for compatibility with IDE v1.8.3
Changes to EEPROM.h code for compatibility with IDE v1.8.3
L293D_F, L293D_M and L293D_MT discontinued as AFMotor Library unsupported now and does not work with IDE v1.8.3
Suggest users migrate to L293DMINI

v2.55 23042017
bug fix for setting maxIncrement

v2.54 28032017
Code changes to reduce memory footprint
Changes to setup() code and add validation on myfocuser EEPROM parameters

v2.51 31122016
Fix for bug in home position switch code

v2.50 ALL VERSIONS 02112016
Changes to code for Home Position switch (use define's which makes it easier to change code later)
Changes to Case 3: programShortVersion
Changed to LCD display page1 (PW and RD moved 1 space to right to accomodate larger values)
Fix issue with saving and restoring motor speed when jogging
Fix errors related to motorspeed setting and motor delays

v2.49_ALL_VERSIONS 29092016
Code improvements for MaxStep, MaxIncrement and focuser limits, improved exception handling
Boundary range checks on focuser position, maxstep and maxIncrement on initialization

v2.48_ALL_VERSIONS 28092016
Fix for small values of stepsize between 0-1

v2.47_ALL_VERSIONS 20092016
Increase maxSteps to a huge number

v2.46_XXXX_F and _MT 01092016 - All Full versions and versions with Temperature Probe
Prevent push buttons working when temperature compensation is ON

v2.45_F FULL VERSIONS ONLY 11082016
Fix issue of speed of motor - caused by changes in v2.44 to PushButtons

v2.44_ ALL VERSIONS 01072016
Small number of fixes related to LED's and PB code

v2.43_ ALL VERSIONS 01072016
Fix bug in Coil Power not disabling

v2.42_ ALL VERSIONS 21062016
Fix for jogging which is not allowed if in temperature compensation mode

v2.41_ ALL VERSIONS 16062016
Added EEPROM_WRITES which keeps a running total for writes to EEPROM

v2.40_ ALL VERSIONS 01062016
Fix for temperature precision state not being remembered (init of temp probe must come after init of focuser settings)
Fix for invalid maxsteps value of 33-------

v2.39_ ALL VERSIONS 31052016
Bug fix for fahrenheit (thanks BJ)

v2.38_ULN2003_F 25052016
Add commands  for jogging control
Add jogging code, modify HALT
Fix for LCD not updating

v2.37_ULN2003_F 25052016
New command :64# to step a number of steps (for jog shuttle control)
Reduce some of delays from home methods to be more responsive and quicker
fix for timeout when homing
fix for motorspeed not changing when homing, when begin set from menu, when motorspeedchange is enabled

v2.36_ULN2003_F 22052016
Try to compensate for positional error in home position switch - settohome()
Also modified HOME call to set 0 if a move to home does not actually hit the mechanical switch

v2.35_ULN2003_F 18052016
Rewrite of some common code to reduce memory footprint
Fix fault in Home Position, would not move OUT after homing (workbench was fine, under the stars no
v2.34 ALL VERSIONS  13052016
Add display_updateonmove, :61, :62 set and get
Add check status of home switch :63
Removed numwrites
Removed :41 to free up space

v2.32 ALL VERSIONS 09052016
Fix reset to position 0 on moves

v2.31 ALL VERSIONS 07052016
Fixed Home Position switch bug
Fixed EEPROM write bug

v2.30 ALL VERSIONS 04052016
Complete protocol change - only works with Arduino Firmware 230 or higher and ASCOM driver 230 or higher and Windows App 230 or higher
Fixed error in not saving EEPROM after moves
Update of focuser position during move deleted (will rewrite this later)
Fix outliers in temperature compensation in case of huge jump in temperature change (or error in reading)
Added new features
   Implement home position switch, on D12, switch sets pin 12 low when activated, pin 12 held high by 470K resistor
   Get motorspeed
   Set motorspeedchange value (threshold) when moving - switches to slowspeed when nearing destination
   Return motorspeedchange value for which stepper slows down at end of its move
   Enable/Disable motorspeedchange when moving
   Get status of motorspeedchange enabled/disabled
   Save settings to EEPROM
