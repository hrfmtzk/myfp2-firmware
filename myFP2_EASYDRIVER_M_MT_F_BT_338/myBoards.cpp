//---------------------------------------------------------------------
// myFocuserPro2 Driver Board Code
// (c) R Brown, 2014-2024, All rights reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved
//---------------------------------------------------------------------

#include <Arduino.h>
#include "defines.h"
#include "myBoardDefs.h"
#include "myBoards.h"
#include "config.h"
#if defined(HOMEPOSITIONSWITCH)
#include <Bounce2.h>           // needed to debounce Home Position switch (HPSW)
Bounce hpswbounce = Bounce();  // Setup debouncer for HPSW
#endif
// v1 of the HPSW which has switch normally open to D12 and ground
// when HPSW is NOT activated (contacts open), D12 = 5V = HIGH
// when HPSW is activated (contacts closed), D12 = GND = LOW
// Normal operation, HPSW not activated, contacts open, D12 high, motor can move
// Fault operation, D12 (disconnected switch or power) floats high, motor can move
#include <TimerOne.h>


//-----------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// EXTERNS
//-----------------------------------------------------------------------
extern void MotorStepClockwise(void);
extern void MotorStepAntiClockwise(void);
extern struct config_t myfocuser;
extern long fcurrentposition;  // current focuser position
extern long ftargetposition;   // target position
extern byte isMoving;          // is the motor currently moving
extern byte MainStateMachine;
extern byte movedirection;  // holds direction of new planned move
extern DriverBoard* driverboard;


//-----------------------------------------------------------------------
// LOCAL DATA
//-----------------------------------------------------------------------
volatile bool hpswstate;


//-----------------------------------------------------------------------
// void timer_stepmotor(void)
// Run by Timer1, steps motor till fcurrentposition == ftargetposition
//-----------------------------------------------------------------------
void timer_stepmotor() {
  if (fcurrentposition == ftargetposition)  // must come first else cannot halt
  {
    driverboard->stop_motortimer();
    DebugPrint("MAS013");
    MainStateMachine = State_MoveEnded;
    DebugPrint("MAS010");
  } else {
    // focuser not finished the move yet
    (movedirection == MOVINGIN) ? MotorStepAntiClockwise() : MotorStepClockwise();
    (movedirection == MOVINGIN) ? fcurrentposition-- : fcurrentposition++;
    // no need for validation as target has already been validated before move
  }
}


//-----------------------------------------------------------------------
// DRIVERBOARD CLASS
//-----------------------------------------------------------------------
DriverBoard::DriverBoard(byte brdtype)
  : boardtype(brdtype) {
  pinMode(EASYDRIVERENABLE, OUTPUT);
  pinMode(EASYDRIVERDIR, OUTPUT);
  pinMode(EASYDRIVERSTEP, OUTPUT);
  pinMode(EASYDRIVERMS1, OUTPUT);
  pinMode(EASYDRIVERMS2, OUTPUT);

  // ENABLE : Disable all outputs when high
  // set chip to disabled state
  digitalWrite(EASYDRIVERENABLE, HIGH);

  // not supported
  //hpswstate = false;

  set_stepmode();
  _motortimerstate = false;
}


//-----------------------------------------------------------------------
// INITIALISE HPSW
//-----------------------------------------------------------------------
void DriverBoard::init_hpsw(void) {
  // not supported
}


//-----------------------------------------------------------------------
// GET HOME POSITION SWITCH STATE
// hpsw pin has 470K pullup, hpsw open = high, hpsw closed = low
// return state of hpswstate needs to return high = sw closed, low = sw open
//-----------------------------------------------------------------------
bool DriverBoard::get_hpsw(void) {
  static bool state = false;
  return state;
}


//-----------------------------------------------------------------------
// SET MOTOR POWER
// turn coil power on, turn coil power off
//-----------------------------------------------------------------------
void DriverBoard::set_motorpower(byte state) {
  if (state == true) {
    // power on
    digitalWrite(EASYDRIVERENABLE, LOW);
    delay(1);  // need to wait 1ms before driver chip is ready for stepping
  } else {
    // power off
    digitalWrite(EASYDRIVERENABLE, HIGH);
  }
}


//-----------------------------------------------------------------------
// INITIALISE MOTOR TIMER
//-----------------------------------------------------------------------
void DriverBoard::init_motortimer(void) {
  Timer1.initialize();
  Timer1.attachInterrupt(timer_stepmotor);
  set_motortimerstate(false);
}


//-----------------------------------------------------------------------
// ENABLE MOTOR TIMER, STEPPER STARTS MOVING
//-----------------------------------------------------------------------
void DriverBoard::start_motortimer(void) {
  set_motortimerstate(true);
}


//-----------------------------------------------------------------------
// STOP MOTOR TIMER, STEPPER STOPS MOVING
//-----------------------------------------------------------------------
void DriverBoard::stop_motortimer(void) {
  set_motortimerstate(false);
}


//-----------------------------------------------------------------------
// GET MOTOR TIMER STATE
//-----------------------------------------------------------------------
bool DriverBoard::get_motortimerstate(void) {
  return _motortimerstate;
}


//-----------------------------------------------------------------------
// SET STATE OF MOTOR TIMER
//-----------------------------------------------------------------------
void DriverBoard::set_motortimerstate(bool state) {
  if (state == false) {
    Timer1.setPeriod(get_motortimerinterval());
    Timer1.stop();
    _motortimerstate = false;
    DebugPrintln("BRD005");
  } else {
    Timer1.setPeriod(get_motortimerinterval());
    Timer1.start();
    _motortimerstate = true;
  }
}


//-----------------------------------------------------------------------
// MOVE STEPPER MOTOR IN THE SPECIFIED DIRECTION
//-----------------------------------------------------------------------
void DriverBoard::movemotor(byte ddir) {
  digitalWrite(EASYDRIVERDIR, ddir);  // Set Direction of travel
  digitalWrite(EASYDRIVERSTEP, 1);    // Step pin on
  delayMicroseconds(MOTORPULSETIME);
  digitalWrite(EASYDRIVERSTEP, 0);
#if defined(HOMEPOSITIONSWITCH)
  if (ddir == MOVINGIN) {
    hpswstate = get_hpsw();
  }
#endif
}


//-----------------------------------------------------------------------
// GET THE DELAY INTERVAL FOR THE MOTOR TIMER
//-----------------------------------------------------------------------
int DriverBoard::get_motortimerinterval() {
  int stepdelay;

  switch (myfocuser.stepmode) {
    case STEP1:
      stepdelay = driverboard->get_stepdelay();
      break;
    case STEP2:
      stepdelay = driverboard->get_stepdelay() / 2;
      break;
    case STEP4:
      stepdelay = driverboard->get_stepdelay() / 4;
      break;
    case STEP8:
      stepdelay = driverboard->get_stepdelay() / 8;
      break;
    case STEP16:
      stepdelay = driverboard->get_stepdelay() / 8;
      break;
    case STEP32:
      stepdelay = driverboard->get_stepdelay() / 8;
      break;
    default:
      stepdelay = driverboard->get_stepdelay();
      break;
  }
  return stepdelay;
}


//-----------------------------------------------------------------------
// GET THE DELAY INTERVAL BETWEEN STEPS FOR THE MOTOR TIMER
//-----------------------------------------------------------------------
int DriverBoard::get_stepdelay(void) {
  int sdelay = myfocuser.stepdelay;
  switch (myfocuser.motorspeed) {
    case SLOW:
      sdelay = sdelay + sdelay + sdelay;
      break;
    case MED:
      sdelay += sdelay;
      break;
    case FAST:
      //
      break;
    default:
      //
      break;
  }
  return sdelay;
}


//-----------------------------------------------------------------------
// GET STEP MODE
//-----------------------------------------------------------------------
int DriverBoard::get_stepmode(void) {
  return myfocuser.stepmode;
}


//-----------------------------------------------------------------------
// SET STEP MODE
//-----------------------------------------------------------------------
void DriverBoard::set_stepmode() {
  switch (myfocuser.stepmode) {
    case 1:
      digitalWrite(EASYDRIVERMS1, 0);
      digitalWrite(EASYDRIVERMS2, 0);
      break;
    case 2:
      digitalWrite(EASYDRIVERMS1, 1);
      digitalWrite(EASYDRIVERMS2, 0);
      break;
    case 4:
      digitalWrite(EASYDRIVERMS1, 0);
      digitalWrite(EASYDRIVERMS2, 1);
      break;
    case 8:
      digitalWrite(EASYDRIVERMS1, 1);
      digitalWrite(EASYDRIVERMS2, 1);
      break;
    default:  // full stepping
      digitalWrite(EASYDRIVERMS1, 0);
      digitalWrite(EASYDRIVERMS2, 0);
      break;
  }
}
