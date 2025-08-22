//---------------------------------------------------------------------
// myFocuserPro2 Driver Board Code
// (c) R Brown, 2014-2024, All rights reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved
//---------------------------------------------------------------------

#include <Arduino.h>
#include "config.h"
#include "myBoards.h"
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

#if defined(HOMEPOSITIONSWITCH)
    // if moving in. check if hpsw closed or position = 0
    if (movedirection == MOVINGIN) {
      // if switch state = CLOSED and position >= 0
      // need to back OUT a little till switch opens and then set position to 0
      hpswstate = driverboard->get_hpsw();
      if ((hpswstate == true) && (fcurrentposition >= 0)) {
        driverboard->stop_motortimer();
        //isMoving = 1;
        fcurrentposition = ftargetposition = 0;
        MainStateMachine = State_SetHomePosition;
        DebugPrintln("MAS014");
        HPSWDebugPrintln("hpswstate=closed, pos >= 0");
      }
      // else if switchstate = OPEN and Position = 0
      // need to move IN a little till switch CLOSES then
      else if ((hpswstate == false) && (fcurrentposition == 0)) {
        driverboard->stop_motortimer();
        //isMoving = 1;
        fcurrentposition = ftargetposition = 0;
        MainStateMachine = State_FindHomePosition;
        DebugPrintln("MAS015");
        HPSWDebugPrintln("HPSW=Open, position=0");
        HPSWDebugPrintln("State -> State_FindHomePosition");
      }
    }   // if (movedirection == MOVINGIN)
#endif  // home position switch
  }
}

//-----------------------------------------------------------------------
// DRIVERBOARD CLASS
//-----------------------------------------------------------------------
DriverBoard::DriverBoard(byte brdtype)
  : boardtype(brdtype) {
  if (boardtype == DRV8825_M_MT_F_BT || boardtype == DRV8825_RE) {
    pinMode(DRV8825ENABLE, OUTPUT);
    pinMode(DRV8825DIR, OUTPUT);
    pinMode(DRV8825STEP, OUTPUT);

    // set chip to disabled state
    digitalWrite(DRV8825ENABLE, HIGH);
    pinMode(DRV8825M2, OUTPUT);
    pinMode(DRV8825M1, OUTPUT);
    pinMode(DRV8825M0, OUTPUT);
  }

#if defined(HOMEPOSITIONSWITCH)  
  hpswstate = false;
  HPSWDebugPrintln("init HPSW");
  init_hpsw();
  HPSWDebugPrintln("Read HPSW");
  hpswstate = get_hpsw();
#endif

  set_stepmode();
  _motortimerstate = false;
}


//-----------------------------------------------------------------------
// INITIALISE HPSW
//-----------------------------------------------------------------------
void DriverBoard::init_hpsw(void) {
#if defined(HOMEPOSITIONSWITCH)
  pinMode(HPSWPIN, INPUT_PULLUP);  // Init Home Position Switch pin as an input
  hpswbounce.attach(HPSWPIN);      // Setup defaults for debouncing hp Switch
  hpswbounce.interval(5);          // Sets debounce time
  hpswbounce.update();
#endif
}


//-----------------------------------------------------------------------
// GET HOME POSITION SWITCH STATE
// hpsw pin has 470K pullup, hpsw open = high, hpsw closed = low
// return state of hpswstate needs to return high = sw closed, low = sw open
//-----------------------------------------------------------------------
bool DriverBoard::get_hpsw(void) {
#if defined(HOMEPOSITIONSWITCH)
  hpswbounce.update();
  return !(hpswbounce.read());
#else
  // no switch
  return false;
#endif
}


//-----------------------------------------------------------------------
// SET MOTOR POWER
// turn coil power on, turn coil power off
//-----------------------------------------------------------------------
void DriverBoard::set_motorpower(byte state) {
  if (state == true) {
    // power on
    // Fix - Adrian K-B - 2024-06-02
    digitalWrite(DRV8825ENABLE, LOW);
    delay(1);  // need to wait 1ms before driver chip is ready for stepping
  } else {
    // power off
    digitalWrite(DRV8825ENABLE, HIGH);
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
    Timer1.stop();
    Timer1.detachInterrupt();
    _motortimerstate = false;
    DebugPrintln("BRD005 (stopped)");
  } else {
    Timer1.setPeriod(get_motortimerinterval());
    Timer1.attachInterrupt(timer_stepmotor);
    Timer1.start();
    _motortimerstate = true;
    DebugPrintln("BRD006 (started)");
  }
}


//-----------------------------------------------------------------------
// MOVE STEPPER MOTOR IN THE SPECIFIED DIRECTION
//-----------------------------------------------------------------------
void DriverBoard::movemotor(byte ddir) {
  digitalWrite(DRV8825DIR, ddir);
  digitalWrite(DRV8825STEP, HIGH);
  delayMicroseconds(MOTORPULSETIME);
  digitalWrite(DRV8825STEP, LOW);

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
  DebugPrint("StepMode=");
  DebugPrintln(myfocuser.stepmode);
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
  DebugPrint("StepDelay=");
  DebugPrintln(stepdelay);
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
// void driverboard->set_stepdelay(unsigned long);
// deprecated
//-----------------------------------------------------------------------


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
      digitalWrite(DRV8825M0, 0);
      digitalWrite(DRV8825M1, 0);
      digitalWrite(DRV8825M2, 0);
      break;
    case 2:
      digitalWrite(DRV8825M0, 1);
      digitalWrite(DRV8825M1, 0);
      digitalWrite(DRV8825M2, 0);
      break;
    case 4:
      digitalWrite(DRV8825M0, 0);
      digitalWrite(DRV8825M1, 1);
      digitalWrite(DRV8825M2, 0);
      break;
    case 8:
      digitalWrite(DRV8825M0, 1);
      digitalWrite(DRV8825M1, 1);
      digitalWrite(DRV8825M2, 0);
      break;
    case 16:
      digitalWrite(DRV8825M0, 0);
      digitalWrite(DRV8825M1, 0);
      digitalWrite(DRV8825M2, 1);
      break;
    case 32:
      digitalWrite(DRV8825M0, 1);
      digitalWrite(DRV8825M1, 0);
      digitalWrite(DRV8825M2, 1);
      break;
    default:  // full stepping
      digitalWrite(DRV8825M0, 0);
      digitalWrite(DRV8825M1, 0);
      digitalWrite(DRV8825M2, 0);
      break;
  }
}
