//---------------------------------------------------------------------
// myFocuserPro2 Driver Board Code
// (c) R Brown, 2014-2024, All rights reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved
// (c) Paul Porters, 2020-2021. All rights reserved.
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
// TMC2225 definitions
#define TMCRX               10            // tmc2225 interface
#define TMCTX               11
#define TMC2225CURRENT      300           // 300mA for recommended stepper NEMA motor - you can change this 
#define TMC2225PORTSPEED    57600
#define DRIVER_ADDRESS      0b00          // TMC2225 Driver address according to MS1 and MS2
#define R_SENSE             0.11f         // Match to your driver
                                          // SilentStepStick series use 0.11
                                          // UltiMachine Einsy and Archim2 boards use 0.2
                                          // Panucatt BSD2660 uses 0.1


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
  pinMode(TMC2225ENABLE, OUTPUT);  // init the control pins
  pinMode(TMC2225DIR, OUTPUT);
  pinMode(TMC2225STEP, OUTPUT);
  init_TMC2225();
  digitalWrite(TMC2225ENABLE, LOW);  // Low enables the driver board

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
// INITIALISE TMC2225
//-----------------------------------------------------------------------
void DriverBoard::init_TMC2225(void) {
  mystepper = new TMC2208Stepper(TMCRX, TMCTX);  // Specify the serial interface to the tmc2225
  mystepper->beginSerial(TMC2225PORTSPEED);
  mystepper->pdn_disable(1);  // use PDN/UART pin for communication
  mystepper->mstep_reg_select(true);
  mystepper->I_scale_analog(0);            // adjust current from the registers
  mystepper->rms_current(TMC2225CURRENT);  // Set driver current [recommended NEMA = 400mA, set to 300mA]
  mystepper->toff(2);                      // enable driver
  int sm = myfocuser.stepmode;             // stepmode set
  sm = (sm == STEP1) ? 0 : sm;             // handle full steps
  mystepper->microsteps(sm);               // step mode = 1/4
  mystepper->hysteresis_end(0);
  mystepper->hysteresis_start(0);
  DebugPrint("TMC2225 Status: ");
  DebugPrintln(mystepper->test_connection() == 0 ? "OK" : "NOT OK");
  DebugPrint("Motor is ");
  DebugPrintln(digitalRead(TMC2225ENABLE) ? "DISABLED" : "ENABLED");
  DebugPrint("stepMode is ");
  DebugPrintln(mystepper->microsteps());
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
//-----------------------------------------------------------------------
void DriverBoard::set_motorpower(byte state) {
  if (state == true) {
    // power on
    digitalWrite(TMC2225ENABLE, LOW);
    delay(1);  // need to wait 1ms before driver chip is ready for stepping
  } else {
    // power off
    digitalWrite(TMC2225ENABLE, HIGH);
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
  digitalWrite(TMC2225DIR, ddir);
  digitalWrite(TMC2225STEP, 1);  // step motor on rising edge
  delayMicroseconds(MOTORPULSETIME);
  digitalWrite(TMC2225STEP, 0);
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
  int sm = mystepper->microsteps();
  sm = (sm == 0) ? STEP1 : sm;
  DebugPrint("Driverboard::getmicrosteps() from chip: ");
  DebugPrintln(sm);
  DebugPrintln("Driverboard::set this->stepmode");
  myfocuser.stepmode = sm;
  return sm;
}


//-----------------------------------------------------------------------
// SET STEP MODE
//-----------------------------------------------------------------------
void DriverBoard::set_stepmode() {
  (myfocuser.stepmode == STEP1) ? mystepper->microsteps(0) : mystepper->microsteps(myfocuser.stepmode);
}
