// -----------------------------------------------------------------------
// myFOCUSERPRO2 OFFICIAL FIRMWARE RELEASE 338 (11-Oct-2024)
// (c) Robert Brown 2014-2024. All Rights Reserved.
// (c) Holger, 2019-2021. All Rights Reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved.
// -----------------------------------------------------------------------


// -----------------------------------------------------------------------
// BOARD INFO:
// DRV8825HW203_M_MT_F_BT + Keypad Board
// https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/BOARDS%20PCB/PCB%20DRV8825HW203_M_MT_F_BT/
//
// 4x4 MEMBRANE KEYPAD PCF8274 I2C BOARD, AND LCD1602 DISPLAY
//
// NO SPACE FOR PUSH BUTTONS
// NO SPACE FOR ROTARY ENCODER
// NO SPACE FOR INFRA RED REMOTE
// NO SPACE FOR BLUETOOTH
// -----------------------------------------------------------------------
// LCD.HPSW.TMP.4x4Keys
// https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/BOARDS%20PCB/PCB%20DRV8825HW203_KEYPAD4x4/


// -----------------------------------------------------------------------
// DONATING A CUP OF COFFEE
// -----------------------------------------------------------------------
// If you wish to express your thanks for this project, please donate the amount of
// a Coffee in thanks for this project, please use PayPal.com and send the amount to
// user rbb1brown@gmail.com (Robert Brown). All contributions are gratefully accepted.


// -----------------------------------------------------------------------
// INSTRUCTIONS : SPECIFY FOCUSER CONFIGURATION
// -----------------------------------------------------------------------
// Go to file config.h and enable the hardware options you have


// -----------------------------------------------------------------------
// INSTRUCTIONS : SPECIFY ARDUINO IDE SETTINGS
// -----------------------------------------------------------------------
// Set Tools-Board as Arduino Nano
// Set Tools-Processor-ATmega328P-ATMega328P (Old Bootloader)
// Set File-Preferences
//   Show Verbose output during compile (checked), upload (checked)
//   Compiler warnings - Default
// MAKE SURE that the libaries for myFP2 firmware have been imported


// -----------------------------------------------------------------------
// FIRMWARE CODE START
// -----------------------------------------------------------------------
/**
  KeyPad Instructions

  Menu options for the keypad are
  User accesses menu by pressing * key
  Menu option displayed on LCD - user can use A or B on keypad to scroll options

  0=Goto Pos
  CPos=value
  user types in the new position using 0-9 digits
  press # to finish

  1=Set Pos
  CPos=value
  user types in the new position using 0-9 digits
  press # to finish

  2=Set maxStep
  maxS=value
  user types in the new position using 0-9 digits
  press # to finish

  3=Set CoilPwr
  CP=state
  user types in digit 0=OFF, 1=ON
  press # to finish

  4=Set Reverse
  RD=state
  user types in digit 0=OFF, 1=ON
  press # to finish

  5=Set MotorSpd
  MS=value
  user types in 0=S, 1=M, 2=F
  press # to finish  

  6=Show Firmware
  ProgramFilename
  ProgramVersion
  press # to finish
*/


// -----------------------------------------------------------------------
// FIRMWARE CODE START
// Timer1 - Moves Motor
// Timer2 - InfraRed Remote - Cannot run with Rotary Encoder
// Timer2 - Rotary Encoder - Cannot run with InfraRed Remote
// -----------------------------------------------------------------------
#include <Arduino.h>
#include <myQueue.h>
#include <myEEPROM.h>
#include <myeepromanything.h>
#include <TimerOne.h>  // https://github.com/PaulStoffregen/TimerOne
#include "config.h"    // includes "myBoardDefs.h"

#include "myBoards.h"
DriverBoard* driverboard;

extern void DisplayUpdatePosition(void);
extern void DisplayUpdatePages(void);
extern void DisplayInit(void);
#include "display.h"
extern LiquidCrystal_I2C* _Display;

#if defined(TEMPERATURE_PROBE)
extern void TemperatureInit(void);
extern float read_temp(void);
extern void update_temp();
#include "temperature.h"
#endif

#include "serialcomms.h"


// -----------------------------------------------------------------------
// KEYPAD STUFF START
// -----------------------------------------------------------------------
#include <myi2ckeypad.h>
#define ROWS 4
#define COLS 4
#define PCF8574_ADDR 0x20  // With A0, A1 and A2 of PCF8574 to ground the I2C address is 0x20
#define lenkeypadstr 6
i2ckeypad kpd = i2ckeypad(PCF8574_ADDR, ROWS, COLS);
String strhash = "# to exit";
char _plswait[] = "Done. Pls wait.";
char keypadstr[lenkeypadstr];
const char NO_KEY = '\0';
char keypadvalue;
int keypadmenuline;  // line number of keypad menu to display
String keypadmenuitems[] = {
  "0=Goto Pos",
  "1=Set Pos",
  "2=Set maxStep",
  "3=Set CoilPwr",
  "4=Set Reverse",
  "5=Set MotorSpd",
  "6=Show Firmware",
  " "
};

// -----------------------------------------------------------------------
// KEYPAD STUFF END
// -----------------------------------------------------------------------


//-----------------------------------------------------------------------
// GLOBAL DATA - DO NOT CHANGE
//-----------------------------------------------------------------------
struct config_t myfocuser;
char firmwareVersion[] = "338";
char firmwareName[] = "myFP2DRVHW203.KP";
byte MainStateMachine;

long fcurrentposition;  // current position
long ftargetposition;   // target position
byte isMoving;          // is the motor currently moving
byte writenow;          // save settings in EEPROM
byte movedirection;     // direction of new planned move
byte stepperpower;

// TEMPERATURE
byte tprobe1;            // was a temperature probe found?
float temp;              // temperature
byte tempcompstate;      // temperature compensation state, 0=off, 1=on
byte tempcompavailable;  // temperature compensation available
unsigned long lasttempconversion;

// DISPLAY
byte display_pages;               // number of pages for current defined display type
bool display_found;               // true if display is found
unsigned long lastdisplayupdate;  // time that display was last updated

int currentaddr;         // address in EEPROM of the data stored
Queue<String> queue(4);  // queue FIFO for commands from Serial port
String line;             // the recieved data from the Serial port


// -----------------------------------------------------------------------
// REBOOT THE ARDUINO
// -----------------------------------------------------------------------
void software_Reboot() {
  // jump to the start of the program
  asm volatile("jmp 0");
}


// -----------------------------------------------------------------------
// STEPPER MOTOR ROUTINES
// -----------------------------------------------------------------------
void MotorStepClockwise() {
  (!myfocuser.reversedirection) ? driverboard->movemotor(1) : driverboard->movemotor(0);
}

void MotorStepAntiClockwise() {
  (!myfocuser.reversedirection) ? driverboard->movemotor(0) : driverboard->movemotor(1);
}


// -----------------------------------------------------------------------
// CONVERT STRING TO LONG
// -----------------------------------------------------------------------
long decstr2long(String line) {
  char ch_arr[12];
  line.toCharArray(ch_arr, sizeof(ch_arr));
  return atol(ch_arr);
}


// -----------------------------------------------------------------------
// SAVE SETTINGS IN EEPROM
// -----------------------------------------------------------------------
void writeEEPROMNow() {
  EEPROM_writeAnything(currentaddr, myfocuser);
  writenow = 0;
}


// -----------------------------------------------------------------------
// RESET DISPLAY OPTIONS
// -----------------------------------------------------------------------
void resetdisplay_option() {
  // display_option: determines which pages are enabled to display
  // display_pages: the total number of display pages for that display type
#if defined(DISPLAY_LCD1602)
  myfocuser.display_option = 63;  // 111111
  display_pages = 6;              // pg1-pg6
#elif defined(DISPLAY_LCD1604)
  myfocuser.display_option = 7;  // 111
  display_pages = 3;             // pg1-pg3
#elif defined(DISPLAY_LCD2004)
  myfocuser.display_option = 7;  // 111
  display_pages = 3;             // pg1-pg3
#else
  // no display
  myfocuser.display_option = 1;
  display_pages = 0;
#endif
}


// -----------------------------------------------------------------------
// SET FOCUSER TO DEFAULT SETTINGS
// -----------------------------------------------------------------------
void setfocuserdefaults() {
  myfocuser.validdata = VALIDDATAFLAG;
  myfocuser.fposition = DEFAULTPOSITION;
  myfocuser.maxstep = DEFAULTMAXSTEP;
  myfocuser.reversedirection = 0;
  myfocuser.coilpower = 0;
  myfocuser.display_updateonmove = 0;
  myfocuser.delayaftermove = 0;
  myfocuser.backlashsteps_in = 0;
  myfocuser.backlashsteps_out = 0;
  myfocuser.focuserdirection = MOVINGIN;
  myfocuser.backlash_in_enabled = 0;
  myfocuser.backlash_out_enabled = 0;
  myfocuser.tcdirection = MOVINGIN;
  myfocuser.motorspeed = FAST;
  resetdisplay_option();
  writeEEPROMNow();
  ftargetposition = fcurrentposition = myfocuser.fposition;
}


// -----------------------------------------------------------------------
// keypad stuff START
// -----------------------------------------------------------------------
void mylcdheader(String strmsg, bool nl) {
  _Display->clear();
  if (nl) {
    _Display->print(strmsg);
    _Display->setCursor(0, 1);
  } else
    _Display->print(strmsg);
}

// display keypad menu choices
void keypadmenuchoice(int keypadmenuline) {
  mylcdheader(keypadmenuitems[keypadmenuline], 0);
}

void getkeypadstr() {
  char keyval = NO_KEY;
  memset(keypadstr, 0, lenkeypadstr);
  int index = 0;

  while (keyval != '#') {
    keyval = kpd.get_key();
    if (keyval != NO_KEY) {
      switch (keyval) {
        case 'D':  // clear string
          index = 0;
          memset(keypadstr, 0, lenkeypadstr);
          _Display->clear();
          _Display->print("Enter Value");
          break;
        case '#':  // end of data input
          break;
        case 'A':  // ignore
        case 'B':
        case 'C':
        case '*':
          break;
        default:
          // add number to string
          keypadstr[index] = keyval;
          // print on second line of LCD
          _Display->setCursor(0, 1);
          _Display->print(keypadstr);
          // ensure that buffer is not exceeded
          if (index == lenkeypadstr - 1) {
            index = lenkeypadstr - 1;
          } else
            index++;
      }  // end of switch
      delay(100);
    }  // end of if
  }    // end of while
}
// -----------------------------------------------------------------------
// keypad stuff END
// -----------------------------------------------------------------------


// -----------------------------------------------------------------------
// SETUP
// -----------------------------------------------------------------------
void setup() {
  int datasize;    // will hold size of the struct myfocuser - 6 bytes
  int nlocations;  // number of storage locations available in EEPROM
  byte found;

  line = "";

  Serial.begin(SERIALPORTSPEED);  // initialize serial port
  delay(500);
  clearSerialPort();  // clear any garbage from serial buffer

  // KEYPAD STUFF START
  // initialize keypad
  Wire.begin();
  kpd.init();
  keypadmenuline = 0;
  // KEYPAD STUFF END

  isMoving = 0;
  writenow = 0;

  // RESTORE SETTINGS
  currentaddr = 0;
  found = 0;
  datasize = sizeof(myfocuser);
  nlocations = EEPROMSIZE / datasize;
  for (int lp1 = 0; lp1 < nlocations; lp1++) {
    int addr = lp1 * datasize;
    EEPROM_readAnything(addr, myfocuser);
    if (myfocuser.validdata == VALIDDATAFLAG)  // check to see if the data is valid
    {
      currentaddr = addr;  // data was erased so write some default values
      found = 1;
      break;
    }
  }
  if (found == 1) {
    // Set the focuser back to the previous settings
    // done after this in one hit
    // mark current eeprom address as invalid and use next one
    // each time focuser starts it will read current storage, set it to invalid, goto next location and
    // write values to there and set it to valid - so it doesnt always try to use same locations over and
    // over and destroy the eeprom
    // using it like an array of [0-nlocations], ie 100 storage locations for 1k EEPROM
    EEPROM_readAnything(currentaddr, myfocuser);
    myfocuser.validdata = 0;
    EEPROM_writeAnything(currentaddr, myfocuser);
    currentaddr += datasize;  // goto next free address and write data
    // bound check the eeprom storage and if greater than last index [0-EEPROMSIZE-1] then set to 0
    if (currentaddr >= (nlocations * datasize)) {
      currentaddr = 0;
    }
    myfocuser.validdata = VALIDDATAFLAG;
    writeEEPROMNow();
  } else {
    setfocuserdefaults();  // Set defaults because not found
  }

  movedirection = myfocuser.focuserdirection;

  driverboard = new DriverBoard(DRVBRD);

  if (myfocuser.coilpower == 0) {
    driverboard->set_motorpower(false);
  }

  fcurrentposition = ftargetposition = myfocuser.fposition;
  writenow = 1;

  // Set up timer
  driverboard->init_motortimer();

  stepperpower = 1;

  // temperature probe
  temp = 20.0;            // dummy temp value
  tprobe1 = 0;            // disable tprobe state
  tempcompstate = 0;      // disable temperature compensation on
  tempcompavailable = 0;  // disable temperature compensation off
  lasttempconversion = millis();
#if defined(TEMPERATURE_PROBE)
  // Init will set tprobe1, tempcompstate and tempcompavailable
  TemperatureInit();  // start temperature probe
  if (tprobe1 == 1) {
    read_temp();  // read temperature
  }
#endif

  // check display option and reset if necessary
  if (myfocuser.display_option == 0) {
    resetdisplay_option();
  }

  display_found = false;
#if defined(DISPLAYTYPE)
  // If display not found, then DisplayInit()
  // will set display_found to 0
  DisplayInit();
  if (display_found) {
    //Serial.println("display found");
  } else {
    //Serial.println("display NOT found");
  }
  lastdisplayupdate = millis();
#endif

  MainStateMachine = State_Idle;
}  // end of setup()


// -----------------------------------------------------------------------
// LOOP
// -----------------------------------------------------------------------
void loop() {
  static unsigned long timestampdelayaftermove = millis();
  static unsigned long previousMillis = millis();
  static unsigned long DisplayUpdate = millis();
  static unsigned long TempUpdate = millis();
  static byte backlash_count = 0;
  static byte backlash_enabled = 0;
  static byte updatecount = 0;

#if defined(HOMEPOSITIONSWITCH)
  // used with physical home position switch
  static int stepstaken = 0;
#endif

  // check for serial command
  if (queue.count() >= 1) {
    ser_comms();
  }

  // KEYPAD STUFF START
  char cpkey = NO_KEY;
  // read keypad
  keypadvalue = kpd.get_key();
  // if no key then keypadvalue = '\0';

  if (keypadvalue == '*') {
    // first halt the focuser
    ftargetposition = fcurrentposition;
    isMoving = 0;

    while (keypadvalue != '#') {
      // clear LCD and display menu
      keypadmenuchoice(keypadmenuline);

      // switch depending upon value
      switch (keypadvalue) {
        case 'A':
          keypadmenuline--;
          if (keypadmenuline < 0) {
            keypadmenuline = 9;
          }
          break;  // scroll menu up and wrap around
        case 'B':
          keypadmenuline++;
          if (keypadmenuline > 9) {
            keypadmenuline = 0;
          }
          break;   // scroll menu down and wrap around
        case '0':  // goto position
          {
            long number;
            cpkey = NO_KEY;
            while (cpkey != '#') {
              // a generic get number from keypad is needed as its common for cases 1-3
              mylcdheader("CPos=", 0);
              _Display->print(fcurrentposition);
              getkeypadstr();
              cpkey = '#';
            }
            if (String(keypadstr) != "") {
              number = decstr2long(keypadstr);
              // range check
              if (number <= 0) {
                number = 0;
              }
              if (number >= myfocuser.maxstep) {
                number = myfocuser.maxstep;
              }
              // update position to move to
              ftargetposition = number;
            }
          }
          cpkey = '#';
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          break;

        case '1':  // Set position to new value
          {
            long number;
            cpkey = NO_KEY;
            while (cpkey != '#') {
              // a generic get number from keypad is needed as its common for cases 1-3
              mylcdheader("CPos=", 0);
              _Display->print(fcurrentposition);
              getkeypadstr();
              cpkey = '#';
            }  // end of while cpkey != #
            if (String(keypadstr) != "") {
              number = decstr2long(keypadstr);
              // range check
              if (number <= 0) {
                number = 0;
              }
              if (number >= myfocuser.maxstep) {
                number = myfocuser.maxstep;
              }
              // update position only
              fcurrentposition = number;
              ftargetposition = number;
            }
          }
          cpkey = '#';
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          break;

        case '2':  // Set maxstep to new value
          {
            long number;
            cpkey = NO_KEY;
            while (cpkey != '#') {
              // a generic get number from keypad is needed as its common for cases 1-3
              mylcdheader("maxS=", 0);
              _Display->print(myfocuser.maxstep);
              getkeypadstr();
              cpkey = '#';
            }  // end of while cpkey != #
            number = decstr2long(keypadstr);
            // range check
            if (number <= 0) {
              number = 0;
            }
            if (number >= FOCUSERUPPERLIMIT) {
              number = FOCUSERUPPERLIMIT;
            }
            if (number <= fcurrentposition) {
              number = fcurrentposition;
            }
            if (number < FOCUSERLOWERLIMIT) {
              number = FOCUSERLOWERLIMIT;
            }
            // update maxstep
            myfocuser.maxstep = number;
            writenow = 1;
          }
          cpkey = '#';
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          break;

        case '3':  // Set coilpower
          {
            mylcdheader("CP=", 0);
            if (myfocuser.coilpower == 0) {
              _Display->print("OFF");
            } else {
              _Display->print("ON ");
            }
            cpkey = NO_KEY;
            _Display->setCursor(0, 1);
            _Display->print("0=OFF 1=ON");
            while (cpkey != '#') {
              cpkey = kpd.get_key();
              switch (cpkey) {
                case '0':  // cp disable
                  myfocuser.coilpower = 0;
                  mylcdheader("CP=OFF", 1);
                  _Display->print(strhash);
                  break;
                case '1':  // cp enable
                  myfocuser.coilpower = 1;
                  mylcdheader("CP=ON", 1);
                  _Display->print(strhash);
                  break;
              }  // end of switch 0,1 CP
            }    // end of wait for # key
          }      // end of case 3
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          writenow = 1;
          cpkey = '#';
          break;

        case '4':  // Set Reverse Direction
          {
            mylcdheader("RD=", 0);
            if (myfocuser.reversedirection == 0) {
              _Display->print("OFF");
            } else {
              _Display->print("ON");
            }
            cpkey = NO_KEY;
            _Display->setCursor(0, 1);
            _Display->print("0=OFF 1=ON");
            while (cpkey != '#') {
              cpkey = kpd.get_key();
              switch (cpkey) {
                case '0':  // rd disable
                  myfocuser.reversedirection = 0;
                  mylcdheader("RD=OFF", 1);
                  _Display->print(strhash);
                  break;
                case '1':  // rd enable
                  myfocuser.reversedirection = 1;
                  mylcdheader("RD=ON", 1);
                  _Display->print(strhash);
                  break;
              }  // end of switch 0,1 RD
            }    // end of wait for # key
          }      // end of case 4
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          writenow = 1;
          cpkey = '#';
          break;

        case '5':  // Set MotorSpeed
          {
            mylcdheader("MS=", 0);
            switch (myfocuser.motorspeed) {
              case 0: _Display->print("S"); break;
              case 1: _Display->print("M"); break;
              case 2: _Display->print("F"); break;
            }
            _Display->setCursor(0, 1);
            _Display->print("0=S 1=M 2=F");
            cpkey = NO_KEY;
            while (cpkey != '#') {
              cpkey = kpd.get_key();
              switch (cpkey) {
                case '0':  // Slow
                  myfocuser.motorspeed = SLOW;
                  mylcdheader("MS=S", 1);
                  _Display->print(strhash);
                  break;
                case '1':  // Medium
                  myfocuser.motorspeed = MED;
                  mylcdheader("MS=M", 1);
                  _Display->print(strhash);
                  break;
                case '2':  // Fast
                  myfocuser.motorspeed = FAST;
                  mylcdheader("MS=F", 1);
                  _Display->print(strhash);
                  break;
              }  // end of switch for motorspeed
            }    // end of wait for # key
          }      // end of case 6
          _Display->setCursor(0, 1);
          _Display->print(_plswait);
          // necessary because motorSpeed is restored in loop()
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          cpkey = '#';
          break;

        case '6':  // Display Firmware
          {
            // print the version then exit immediately
            mylcdheader(firmwareName, 0);
            _Display->setCursor(0, 1);
            _Display->print(firmwareVersion);
            cpkey = '#';
          }                              // end of case 7
          lastdisplayupdate = millis();  // use a delay by resetting the LCD display timer
          break;

          // more case statements here

      }           // end of switch
      delay(40);  // prevents lcd flashing
      // read keypad
      if (cpkey != '#') {
        keypadvalue = kpd.get_key();
      } else {
        keypadvalue = '#';
      }
    }  //while keypadchar != #
    // it is a #
  }
  // KEYPAD STUFF END

  switch (MainStateMachine) {
    case State_Idle:
      if (fcurrentposition != ftargetposition) {
        // due to timing issue with TFT must be set here
        isMoving = 1;
        driverboard->set_motorpower(true);
        driverboard->set_motortimerstate(false);
        MainStateMachine = State_InitMove;
      } else {
        isMoving = 0;
#if defined(TEMPERATURE_PROBE)
        if (tprobe1 == 1) {
          TempUpdate = millis();
          if (((TempUpdate - lasttempconversion) > TEMPERATURE_REFRESHRATE) || (TempUpdate < lasttempconversion)) {
            update_temp();
            lasttempconversion = TempUpdate;  // update time stamp
          }
        }
#endif
#if defined(DISPLAYTYPE)
        if (display_found) {
          unsigned long DisplayUpdate = millis();
          if ((DisplayUpdate - lastdisplayupdate) > ((unsigned long)(myfocuser.display_pagetime * 1000)) || (DisplayUpdate < lastdisplayupdate)) {
            // update timestamp
            lastdisplayupdate = DisplayUpdate;
            DebugPrintln("DIS002");
            DisplayUpdatePages();
          }
        }  // if (display_found)
#endif

        // is it time to update EEPROM settings?
        if (writenow == 1) {
          // decide if we have waited 10s after the last move, if so, update the EEPROM
          static unsigned long currentMillis;
          currentMillis = millis();
          if (((currentMillis - previousMillis) > EEPROMWRITEINTERVAL) || (currentMillis < previousMillis)) {
            //Serial.println("Writing to eeprom");
            previousMillis = currentMillis;
            // copy current settings and write the data to EEPROM
            myfocuser.validdata = 99;
            myfocuser.fposition = fcurrentposition;
            // update values in EEPROM
            EEPROM_writeAnything(currentaddr, myfocuser);
            writenow = 0;
            if (myfocuser.coilpower == 0) {
              driverboard->set_motorpower(false);
            }
          }
        }
      }  // if (fcurrentposition != ftargetposition)
      break;

    case State_InitMove:
      isMoving = 1;
      if (ftargetposition < fcurrentposition) {
        movedirection = MOVINGIN;
        backlash_count = myfocuser.backlashsteps_in;
        backlash_enabled = myfocuser.backlash_in_enabled;
      } else {
        movedirection = MOVINGOUT;
        backlash_count = myfocuser.backlashsteps_out;
        backlash_enabled = myfocuser.backlash_out_enabled;
      }
      if (movedirection != myfocuser.focuserdirection) {
        if (backlash_enabled == 1) {
          // apply backlash
          myfocuser.focuserdirection = movedirection;
          MainStateMachine = State_ApplyBacklash;
        } else {
          // do not apply backlash, go straight to moving
          MainStateMachine = State_Moving;
        }
      } else {
        MainStateMachine = State_Moving;
      }
      break;

    case State_ApplyBacklash:
      if (backlash_count) {
        (movedirection == MOVINGIN) ? MotorStepAntiClockwise() : MotorStepClockwise();
        delayMicroseconds(driverboard->get_stepdelay());
        backlash_count--;
      } else {
        MainStateMachine = State_Moving;
      }
      break;

    case State_Moving:
      if (driverboard->get_motortimerstate() == false) {
        // enable motor timer, start moving
        driverboard->set_motorpower(true);
        driverboard->start_motortimer();
      }
      if (myfocuser.display_updateonmove == 1) {
        updatecount++;
        if (updatecount > DISPLAY_STEPCOUNT) {
          updatecount = 0;
          DisplayUpdatePosition();
        }
      }
      break;

    case State_FindHomePosition:
      // move in till home position switch closes
#if defined(HOMEPOSITIONSWITCH)
      stepstaken = 0;
      //Serial.println("State_FindHomePosition: MoveIN till closed");
      static bool swstate = driverboard->get_hpsw();
      while (swstate == false) {
        // step IN till switch closes
        MotorStepAntiClockwise();
        delayMicroseconds(driverboard->get_stepdelay());
        stepstaken++;
        //Serial.println(".");
        // this prevents the endless loop if the hpsw is not connected or is faulty
        if (stepstaken > HOMESTEPS) {
          //Serial.println("HPSW MoveIN ERROR: HOMESTEPS exceeded");
          break;
        }
        swstate = driverboard->get_hpsw();
      }
#endif  // HOMEPOSITIONSWITCH
      MainStateMachine = State_SetHomePosition;
      //Serial.println("State -> SetHomePosition");
      break;

    case State_SetHomePosition:
      // move out till home position switch opens
#if defined(HOMEPOSITIONSWITCH)
      stepstaken = 0;
      //Serial.println("State_SetHomePosition Move out till HPSW is OPEN");
      // if the previous moveIN failed at HOMESTEPS and HPSWITCH is still open then the
      // following while() code will drop through and have no effect and position = 0
      myfocuser.focuserdirection = !movedirection;
      while (driverboard->get_hpsw() == true) {
        // step out till switch opens
        MotorStepClockwise();
        delayMicroseconds(driverboard->get_stepdelay());
        stepstaken++;
        //Serial.println(".");
        if (stepstaken > HOMESTEPS)  // this prevents the endless loop if the hpsw is not connected or is faulty
        {
          //Serial.println("HP MoveOUT ERROR: HOMESTEPS exceeded");
          break;
        }
      }
#endif  // HOMEPOSITIONSWITCH
      timestampdelayaftermove = millis();
      MainStateMachine = State_MoveEnded;
      break;

    case State_MoveEnded:
      timestampdelayaftermove = millis();
      MainStateMachine = State_DelayAfterMove;
      break;

    case State_DelayAfterMove:
      {
        static unsigned long timenow;
        timenow = millis();
        if (((timenow - timestampdelayaftermove) > myfocuser.delayaftermove) || (timenow < timestampdelayaftermove)) {
          timestampdelayaftermove = timenow;
          MainStateMachine = State_FinishedMove;
        }
      }
      break;

    case State_FinishedMove:
      if (myfocuser.coilpower == 0) {
        driverboard->set_motorpower(false);
      } 
      isMoving = 0;
      writenow = 1;
      previousMillis = millis();
      MainStateMachine = State_Idle;
      break;

    default:
      MainStateMachine = State_Idle;
      break;
  }
}  // end Loop()
