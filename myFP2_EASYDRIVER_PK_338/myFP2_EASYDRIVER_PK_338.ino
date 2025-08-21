// -----------------------------------------------------------------------------
// myFOCUSERPRO2 OFFICIAL FIRMWARE RELEASE 338 (11-Oct-2024)
// myFP2_EASYDRIVER_PK_319
// SPECIAL VERSION FOR PAUL KIRK
// (c) Robert Brown 2014-2024. All Rights Reserved.
// (c) Holger, 2019-2021. All Rights Reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved.
// -----------------------------------------------------------------------------
// Supports driver board EASYDRIVERPK (Paul Kirk)


// -----------------------------------------------------------------------------
// STRIPBOARD SUPPORTED
// -----------------------------------------------------------------------------
// Supports driver board EASYDRIVERPK 
// https://sourceforge.net/projects/arduinoascomfocuserpro2diy/files/Boards/EASYDRIVER_PK/
// BIPOLAR STEPPER MOTORS ONLY
// NO HOMEPOSITION SWITCH
// NO PUSHBUTTONS
// NO LCD
// NO STEPPER POWER
// NO TEMPERATURE PROBE
// SEE WIRING IN myBoards.h
// NO COIL POWER
// NO IN-OUT LEDS
// NO BUZZER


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


// -----------------------------------------------------------------------------
// FIRMWARE CODE START
// Timer1 - Moves Motor
// Timer2 - InfraRed Remote - Cannot run with Rotary Encoder
// Timer2 - Rotary Encoder - Cannot run with InfraRed Remote
// -----------------------------------------------------------------------------
#include <Arduino.h>
#include <myQueue.h> 
#include <myEEPROM.h>          
#include <myeepromanything.h>  
#include <TimerOne.h>          // https://github.com/PaulStoffregen/TimerOne
#include "config.h"            // includes "myBoardDefs.h"

#include "myBoards.h"          // class Driverboard
DriverBoard* driverboard;      // create pointer to instance of Driverboard class

#include "serialcomms.h"


//-----------------------------------------------------------------------
// EXTERN DATA - DO NOT CHANGE
//-----------------------------------------------------------------------
extern void timer_stepmotor(void);
float temp;


//-----------------------------------------------------------------------
// GLOBAL DATA - DO NOT CHANGE
//-----------------------------------------------------------------------
struct config_t myfocuser;
char firmwareVersion[] = "338";
char firmwareName[] = "EASYDRIVERPK";
byte MainStateMachine;

long fcurrentposition;            // current focuser position
long ftargetposition;
byte isMoving;
int currentaddr;                   // will be address in eeprom of the data stored
byte writenow;                     // should we update values in eeprom
byte jogging;
byte joggingDirection;             // defined jogging direction, 0 = IN, 1 = OUT
byte movedirection;                // holds direction of new planned move
Queue<String> queue(QUEUELENGTH);  // receive serial queue of commands
String line;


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
// SET FOCUSER SETTINGS TO DEFAULT
// -----------------------------------------------------------------------
void setfocuserdefaults() {
  myfocuser.validdata = VALIDDATAFLAG;
  myfocuser.maxstep = DEFAULTMAXSTEP;
  myfocuser.fposition = DEFAULTPOSITION;
  // Set to 1 or ON
  myfocuser.stepmode = 1;
  // Set to 0 or OFF
  isMoving = myfocuser.backlash_out_enabled = myfocuser.backlash_in_enabled = myfocuser.backlashsteps_out = 0;
  myfocuser.backlashsteps_in = myfocuser.delayaftermove = 0;
  myfocuser.stepsizeenabled = myfocuser.reversedirection = 0;
  myfocuser.stepsize = DEFAULTSTEPSIZE;  // default is celsius
  myfocuser.focuserdirection = MOVINGIN;
  myfocuser.motorspeed = FAST;
  myfocuser.stepdelay = MSDELAY;
  writeEEPROMNow();
  ftargetposition = fcurrentposition = myfocuser.fposition;
}

// -----------------------------------------------------------------------
// REBOOT THE ARDUINO
// -----------------------------------------------------------------------
void software_Reboot() {
  asm volatile("jmp 0");  // jump to the start of the program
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
#if defined(SUPERSLOWJOGGING)
  delay(SLOWSPEEDJOGDELAY);
#endif  // SUPERSLOWJOGGING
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

  DebugPrintln("STP001");

  temp = 20.0;

  isMoving = writenow = jogging = joggingDirection = 0;

  currentaddr = 0;  // start at 0 if not found later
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
    // Set defaults because not found
    DebugPrintln("CFG002");
    setfocuserdefaults();
  }

  // range check focuser variables
  movedirection = myfocuser.focuserdirection;

  DebugPrintln("BRD001");
  driverboard = new DriverBoard(DRVBRD);
  DebugPrintln("BRD002");

  driverboard->set_motorpower(false);

  fcurrentposition = ftargetposition = myfocuser.fposition;
  writenow = 1;

  // Set up timer
  driverboard->init_motortimer();

  MainStateMachine = State_Idle;

  DebugPrintln("Setup end");
}

// Main Loop
void loop() {
  static unsigned long timestampdelayaftermove = millis();
  static unsigned long previousMillis = millis();
  static byte backlash_count = 0;
  static byte backlash_enabled = 0;

  if (queue.count() >= 1)  // check for serial command
  {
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

        // update jogging
        if (jogging == 1) {
          updatejogging();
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
