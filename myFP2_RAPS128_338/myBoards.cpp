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
  pinMode(RAPS128enable, OUTPUT);
  pinMode(RAPS128dir, OUTPUT);
  pinMode(RAPS128step, OUTPUT);

  // RAPS128 enable high = enabled, low = disabled
  digitalWrite(RAPS128enable, LOW);

#if defined(HOMEPOSITIONSWITCH)
  hpswstate = false;
  HPSWDebugPrintln("init HPSW");
  init_hpsw();
  HPSWDebugPrintln("Read HPSW");
  hpswbounce.update();
  hpswstate = get_hpsw();
#endif
  
  set_stepmode();  // Sets stepmode
  _motortimerstate = false;
}


//-----------------------------------------------------------------------
// INITIALISE HPSW
//-----------------------------------------------------------------------
void DriverBoard::init_hpsw(void) {
#if defined(HOMEPOSITIONSWITCH)
  // Init Home Position Switch pin as an input
  pinMode(HPSWPIN, INPUT_PULLUP);  
  // Setup defaults for debouncing hp Switch
  hpswbounce.attach(HPSWPIN);      
  // Set debounce time
  hpswbounce.interval(5);          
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
// RAPS128 uses an Inverted logic stste for Coil Power 
// compared to DRV8825
//-----------------------------------------------------------------------
void DriverBoard::set_motorpower(byte state) {
  if (state == true) {
    // power on
    digitalWrite(RAPS128enable, HIGH);
    delay(1);  // need to wait 1ms before driver chip is ready for stepping
  } else {
    // power off
    digitalWrite(RAPS128enable, LOW);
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
  digitalWrite(RAPS128dir, ddir);
  digitalWrite(RAPS128step, HIGH);
  delayMicroseconds(MOTORPULSETIME);
  digitalWrite(RAPS128step, LOW);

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
      digitalWrite(RAPS128M0, 0);
      digitalWrite(RAPS128M1, 0);
      digitalWrite(RAPS128M2, 0);
      break;
    case 2:
      digitalWrite(RAPS128M0, 1);
      digitalWrite(RAPS128M1, 0);
      digitalWrite(RAPS128M2, 0);
      break;
    case 4:
      digitalWrite(RAPS128M0, 0);
      digitalWrite(RAPS128M1, 1);
      digitalWrite(RAPS128M2, 0);
      break;
    case 8:
      digitalWrite(RAPS128M0, 1);
      digitalWrite(RAPS128M1, 1);
      digitalWrite(RAPS128M2, 0);
      break;
    case 16:
      digitalWrite(RAPS128M0, 0);
      digitalWrite(RAPS128M1, 0);
      digitalWrite(RAPS128M2, 1);
      break;
    case 32:
      digitalWrite(RAPS128M0, 1);
      digitalWrite(RAPS128M1, 0);
      digitalWrite(RAPS128M2, 1);
      break;
    case 64:
      digitalWrite(RAPS128M0, 0);
      digitalWrite(RAPS128M1, 1);
      digitalWrite(RAPS128M2, 1);
      break;
    case 128:
      digitalWrite(RAPS128M0, 1);
      digitalWrite(RAPS128M1, 1);
      digitalWrite(RAPS128M2, 1);
      break;
    default:  // full stepping
      digitalWrite(RAPS128M0, 0);
      digitalWrite(RAPS128M1, 0);
      digitalWrite(RAPS128M2, 0);
      break;
  }
}
