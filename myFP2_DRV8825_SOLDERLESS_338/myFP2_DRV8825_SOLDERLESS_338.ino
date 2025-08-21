//-----------------------------------------------------------------------
// myFOCUSERPRO2 OFFICIAL FIRMWARE RELEASE 338 (11-Oct-2024)
// (c) Robert Brown 2014-2024. All Rights Reserved.
// (c) Holger, 2019-2021. All Rights Reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved.
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// BOARDS SUPPORTED
//-----------------------------------------------------------------------
// DRV8825_SOLDERLESS
// Stripboard: OLED.IR.TMP
// https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/BOARDS%20STRIPBOARDS/DRV8825_SOLDERLESS/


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
// Timer1 - Moves Motor
// Timer2 - InfraRed Remote - Cannot run with Rotary Encoder
// Timer2 - Rotary Encoder - Cannot run with InfraRed Remote
// -----------------------------------------------------------------------
#include <Arduino.h>
#include <myQueue.h> 
#include <myEEPROM.h>           
#include <myeepromanything.h>   
#include <TimerOne.h> 
#include "config.h"

#include "myBoards.h"
DriverBoard* driverboard;
extern void timer_stepmotor(void);
extern volatile bool hpswstate;

#if defined(DISPLAYTYPE)
extern void DisplayUpdatePosition(void);
extern void DisplayUpdatePages(void);
extern void DisplayInit(void);
#include "display.h"
#endif

#if defined(TEMPERATURE_PROBE)
extern void TemperatureInit(void);
extern float read_temp(void);
extern void update_temp();
#include "temperature.h"
#endif

#include "serialcomms.h"

#ifdef INFRARED
#include <myIRremote1.h>
#include "myIRRemotemappings.h"
#endif


//-----------------------------------------------------------------------
// GLOBAL DATA - DO NOT CHANGE
//-----------------------------------------------------------------------
struct config_t myfocuser;
char firmwareVersion[] = "338";
char firmwareName[] = "DRV8825_SOLDERLESS";
byte MainStateMachine;

long fcurrentposition;    // current position
long ftargetposition;     // target position
byte isMoving;            // is the motor currently moving
byte writenow;            // save settings in EEPROM
byte movedirection;       // direction of new planned move
byte jogging;             // jogging in Windows application
byte joggingDirection;    // defined jogging direction, 0 = IN, 1 = OUT
byte stepperpower;        // stepperpower state 0 or 1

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

int currentaddr;          // address in EEPROM of the data stored
Queue<String> queue(4);   // queue FIFO for commands from Serial port
String line;              // received data from the Serial port

#ifdef INFRARED
IRrecv irrecv(RECV_PIN);  // create IR receiver on RECV_PIN [cannot change pin number]
decode_results results;   // decoded result from IR receiver
#endif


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
// EEPROM stuff
// -----------------------------------------------------------------------
void writeEEPROMNow() {
  EEPROM_writeAnything(currentaddr, myfocuser);  // update values in EEPROM
  writenow = 0;
}

// -----------------------------------------------------------------------
// RESET DISPLAY OPTIONS
// -----------------------------------------------------------------------
void resetdisplay_option() {
  // display_option: determines which pages are enabled to display
  // display_pages: the total number of display pages for that display type
#if (DISPLAYTYPE == DISPLAY_OLED12864)
  myfocuser.display_option = 3;  // 11
  display_pages = 2;             // pg1-pg2
#else
  // no display
  myfocuser.display_option = 1;
  display_pages = 0;
#endif
}


// -----------------------------------------------------------------------
// SET FOCUSER SETTINGS TO DEFAULT
// -----------------------------------------------------------------------
void setfocuserdefaults() {
  myfocuser.validdata = VALIDDATAFLAG;
  myfocuser.fposition = DEFAULTPOSITION;
  myfocuser.maxstep = DEFAULTMAXSTEP;
  myfocuser.stepsize = DEFAULTSTEPSIZE;  // default is celsius
  myfocuser.tempcoefficient = 20;
  myfocuser.stepmode = DEFAULTSTEPMODE;
  myfocuser.reversedirection = 0;
  myfocuser.coilpower = 0;
  myfocuser.tempmode = CELCIUS;
  myfocuser.display_pagetime = DEFAULT_PAGETIME;
  myfocuser.stepsizeenabled = 1;
  myfocuser.display_updateonmove = 0;
  myfocuser.tempresolution = TEMPRESOLUTION;
  myfocuser.delayaftermove = 0;
  myfocuser.backlashsteps_in = 0;
  myfocuser.backlashsteps_out = 0;
  myfocuser.focuserdirection = MOVINGIN;
  myfocuser.backlash_in_enabled = 0;
  myfocuser.backlash_out_enabled = 0;  
  myfocuser.tcdirection = MOVINGIN;
  myfocuser.motorspeed = FAST;
  myfocuser.display_enabled = 1;
  myfocuser.pbsteps = 1;
  resetdisplay_option();
  myfocuser.stepdelay = MSDELAY;
  writeEEPROMNow();
  ftargetposition = fcurrentposition = myfocuser.fposition;
}


// -----------------------------------------------------------------------
// REBOOT THE ARDUINO
// -----------------------------------------------------------------------
void software_Reboot() {
  asm volatile("jmp 0"); 
}


// -----------------------------------------------------------------------
// UPDATE INFRA RED REMOTE
// -----------------------------------------------------------------------
void updateirremote() {
#ifdef INFRARED
  // check for temperature compensation first!
  // do not process another move if already moving
  if (tempcompstate == 0) {
    // check IR
    if (irrecv.decode(&results)) {
      int adjpos = 0;
      static long lastcode;
      if (results.value == KEY_REPEAT) {
        results.value = lastcode;  // repeat last code
      } else {
        lastcode = results.value;
      }
      if ((isMoving == 1) && (lastcode == IR_HALT)) {
        // stop a move - like a Halt
        ftargetposition = fcurrentposition;
        isMoving = 0;
#if defined(DISPLAYTYPE)
        if (display_found) {
          DisplayUpdatePosition();
        }
#endif         
        writenow = 1;
      } else {
        switch (lastcode) {
          case IR_SLOW:
            myfocuser.motorspeed = SLOW;
            break;
          case IR_MEDIUM:
            myfocuser.motorspeed = MED;
            break;
          case IR_FAST:
            myfocuser.motorspeed = FAST;
            myfocuser.pbsteps = 1;
            break;
          case IR_IN1:
            adjpos = -1;
            break;
          case IR_OUT1:
            adjpos = 1;
            break;
          case IR_IN10:
            adjpos = -10;
            break;
          case IR_OUT10:
            adjpos = 10;
            break;
          case IR_IN50:
            adjpos = -50;
            break;
          case IR_OUT50:
            adjpos = 50;
            break;
          case IR_IN100:
            adjpos = -100;
            break;
          case IR_OUT100:
            adjpos = 100;
            break;
          case IR_SETPOSZERO:  // 0 RESET POSITION TO 0
            fcurrentposition = ftargetposition = adjpos = 0;
            break;
        }
        irrecv.resume();  // Receive the next value
        long newpos;
        if (adjpos < 0) {
          newpos = fcurrentposition + adjpos;
          newpos = (newpos < 0) ? 0 : newpos;
          ftargetposition = newpos;
        } else if (adjpos > 0) {
          newpos = fcurrentposition + adjpos;
          newpos = (newpos > myfocuser.maxstep) ? myfocuser.maxstep : newpos;
          ftargetposition = newpos;
        }
        writenow = 1;
      }  // switch(last_code)
    }    // if ((isMoving == 1) && (lastcode == IR_HALT))
  }      // if (tempcompstate == 1)
#endif   // #ifdef INFRARED
}


// -----------------------------------------------------------------------
// UPDATE JOGGING
// -----------------------------------------------------------------------
void updatejogging(void) {
  if (joggingDirection == 0) {
    ftargetposition = ftargetposition - 1;
    ftargetposition = (ftargetposition < 0) ? 0 : ftargetposition;
    writenow = 1;
  } else {
    ftargetposition = ftargetposition + 1;
    ftargetposition = (ftargetposition > myfocuser.maxstep) ? myfocuser.maxstep : ftargetposition;
    writenow = 1;
  }
#if defined(DISPLAYTYPE)
    if (display_found) {
      DisplayUpdatePosition();
    }
#endif   
#if defined(SUPERSLOWJOGGING)
  delay(SLOWSPEEDJOGDELAY);
#endif  // SUPERSLOWJOGGING
}


// -----------------------------------------------------------------------
// UPDATE STEPPER POWER
// -----------------------------------------------------------------------
void updatestepperpowerdetect() {
  stepperpower = 1;
}


// -----------------------------------------------------------------------
// SETUP
// -----------------------------------------------------------------------
void setup() {
  int datasize;    // will hold size of the struct myfocuser - 6 bytes
  int nlocations;  // number of storage locations available in EEPROM
  byte found;

  line = "";

  Serial.begin(SERIALPORTSPEED);  // initialize serial port
  clearSerialPort();              // clear any garbage from serial buffer

  stepperpower = 1;
  DebugPrintln("STP001");
  updatestepperpowerdetect();

  isMoving = writenow = jogging = joggingDirection = tprobe1 = 0;

  found = currentaddr = 0;  // start at 0 if not found later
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
    EEPROM_writeAnything(currentaddr, myfocuser);
  } else {
    DebugPrintln("CFG002");
    setfocuserdefaults();  // Set defaults because not found
  }

  // temperature probe
  DebugPrintln("TMP001");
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
    DebugPrintln("display found");
  } else {
    DebugPrintln("display NOT found");
  }
  lastdisplayupdate = millis();
#endif

  movedirection = myfocuser.focuserdirection;

  DebugPrintln("BRD001");
  driverboard = new DriverBoard(DRVBRD);
  myfocuser.stepmode = STEPMODE;
  DebugPrintln("BRD002");

  if (myfocuser.coilpower == 0) {
    driverboard->set_motorpower(false);
  }

  fcurrentposition = ftargetposition = myfocuser.fposition;
  writenow = 1;

  // Set up timer
  driverboard->init_motortimer();

#ifdef INFRARED
  irrecv.enableIRIn();  // Start the IR
#endif  

  MainStateMachine = State_Idle;

  DebugPrintln("Setup end");
}

// Main Loop
void loop() {
  static unsigned long timestampdelayaftermove = millis();
  static unsigned long previousMillis = millis();
  static unsigned long DisplayUpdate = millis();
  static unsigned long TempUpdate = millis();
  static byte backlash_count = 0;
  static byte backlash_enabled = 0;
  static byte updatecount = 0;

  DebugPrintln("STP001");
  updatestepperpowerdetect();

  // check for serial command
  if (queue.count() >= 1) {
    ser_comms();
  }

  switch (MainStateMachine) {
    case State_Idle:
      if (fcurrentposition != ftargetposition) {
        isMoving = 1;  // due to timing issue with TFT must be set here
        driverboard->set_motorpower(true);
        driverboard->set_motortimerstate(false);
        MainStateMachine = State_InitMove;
      } else {
        isMoving = 0;
#if defined(TEMPERATURE_PROBE)
        if (tprobe1 == 1) {
          TempUpdate = millis();
          if (((TempUpdate - lasttempconversion) > TEMP_REFRESHRATE) || (TempUpdate < lasttempconversion)) {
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
        if (stepperpower == 1) {
          // update infra red remote
          updateirremote();

          // update jogging
          if (jogging == 1) {
            updatejogging();
          }
        }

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
          DebugPrintln("MAS001");
        } else {
          // do not apply backlash, go straight to moving
          MainStateMachine = State_Moving;
          DebugPrintln("MAS002");
        }
      } else {
        MainStateMachine = State_Moving;
        DebugPrintln("MAS002");
      }
      break;

    case State_ApplyBacklash:
      if (backlash_count) {
        (movedirection == MOVINGIN) ? MotorStepAntiClockwise() : MotorStepClockwise();
        delayMicroseconds(driverboard->get_stepdelay());
        backlash_count--;
      } else {
        MainStateMachine = State_Moving;
        DebugPrintln("MAS002");
      }
      break;

    case State_Moving:
      if (driverboard->get_motortimerstate() == false) {
        // enable motor timer, start moving
        driverboard->set_motorpower(true);
        driverboard->start_motortimer();
      }
#if defined(DISPLAYTYPE)
      if (display_found)
      {
        if (myfocuser.display_updateonmove == 1) {
          updatecount++;
          if (updatecount > DISPLAY_STEPCOUNT) {
            updatecount = 0;
            DisplayUpdatePosition();
          }
        }  // if (myfocuser.display_updateonmove == 1)
      }
  #endif
      break;

    case State_FindHomePosition:
      // Not supported
      MainStateMachine = State_SetHomePosition;
      break;

    case State_SetHomePosition:
      // Not supported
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
          DebugPrintln("MAS013");
        }
      }
      break;

    case State_FinishedMove:
      if (myfocuser.coilpower == 0) {
        DebugPrintln("PAR000");
        driverboard->set_motorpower(false);
      } 
      isMoving = 0;
      writenow = 1;
      previousMillis = millis();
      MainStateMachine = State_Idle;
      DebugPrintln("MAS014");
      break;

    default:
      MainStateMachine = State_Idle;
      break;
  }
}  // end Loop()
