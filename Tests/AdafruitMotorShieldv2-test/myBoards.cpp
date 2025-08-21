//-----------------------------------------------------------------------
// myFocuserPro2 Driver Board Code
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#include <Arduino.h>
#include "defines.h"
#include "myBoardDefs.h"
#include "myBoards.h"
#include "config.h"
// hpsw not supported on this board


//-----------------------------------------------------------------------
// Class
//-----------------------------------------------------------------------
DriverBoard::DriverBoard(byte brdtype)
  : boardtype(brdtype) {
  // The Adafruit examples have things in this sequence order
  //    Adafruit_MotorShield AFMS = Adafruit_MotorShield();
  //    Adafruit_StepperMotor *myMotor = AFMS.getStepper(200, 2);
  //    AFMS.begin();
  //    myMotor->setSpeed(10);

  // coding issue pointed out by
  // Jürgen Terpe

  // This next line is done as part of the myBoards.h code line 92
  // Adafruit_MotorShield AFMS = Adafruit_MotorShield();
  Adafruit_StepperMotor *mystepper = AFMS.getStepper(STEPSPERREVOLUTION, MOTORPORT);
  AFMS.begin();
  this->stepdelay = AMSV2FAST;
  setstepmode(1);
  setmotorspeed(1);
  mystepper->setSpeed(50);
}

int DriverBoard::getstepmode(void) {
  return myfocuser.stepmode;
}

void DriverBoard::setstepmode(int smode) {
  if (smode <= 1) {
    smode = STEP1;
  } else {
    smode = STEP2;
  }
  this->stepmode = smode;
}

void DriverBoard::enablemotor(void) {
  // do nothing
  delay(1);  // need to wait 1ms before driver chip is ready for stepping
}

void DriverBoard::releasemotor(void) {
  mystepper->release();
}

void DriverBoard::movemotor(byte ddir) {
  if (ddir == 0) {
    mystepper->step(1, BACKWARD, DOUBLE);  // one step anticlockwise
  } else {
    mystepper->step(1, FORWARD, DOUBLE);  // one step clockwise
  }
  delayMicroseconds(this->stepdelay);
}

int DriverBoard::getstepdelay(void) {
  return this->stepdelay;
}

void DriverBoard::setstepdelay(int sdelay) {
  this->stepdelay = sdelay;
}

byte DriverBoard::getmotorspeed(void) {
  byte retspd = FAST;

  switch (this->stepdelay) {
    case AMSV2FAST:
      retspd = FAST;
      break;
    case AMSV2MED:
      retspd = MED;
      break;
    case AMSV2SLOW:
      retspd = SLOW;
      break;
    default:
      // do nothing
      break;
  }
  return retspd;
}

void DriverBoard::setmotorspeed(byte spd) {
  switch (spd) {
    case SLOW:
      this->stepdelay = AMSV2SLOW;
      break;
    case MED:
      this->stepdelay = AMSV2MED;
      break;
    case FAST:
      this->stepdelay = AMSV2FAST;
      break;
  }
}
