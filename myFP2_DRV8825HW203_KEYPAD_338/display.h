//-----------------------------------------------------------------------
// myFocuserPro2 Display Routines
// (c) R Brown, 2014-2024, All rights reserved.
//-----------------------------------------------------------------------
#ifndef display_h
#define display_h

#include <Arduino.h>
#include "config.h"


// LCD1602 16 characters (0-15), 2 lines (0-1)
// I2C Interface
// LCDADDRESS 0x27
// some LCD displays maybe at 0x3F, use I2Cscanner to find the correct address
#include <Wire.h>  // needed for I2C, installed when installing the Arduino IDE
#include <LCD.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C* _Display;
char _clearstr[] = "               ";
char _postxt[] = "POS=";
char _targtxt[] = "TAR=";
char _coilpwr[] = "CPwr =";
char _reverse[] = "RDir =";
char _maxstep[] = "MaxSt=";
char _stepmode[] = "StepM=";
char _blin[] = "BLIN =";
char _blout[] = "BLOUT=";
char _mspeed[] = "MSpd =";
char _temp[] = "Temp =";
char _dash[] = "--";
char _tempcomp[] = "TComp=";
char _tempmode[] = "TMode=";
char _tcdir[] = "TCDir=";
char _tccoefficient[] = "TCCo#=";
char _Celsius[] = " c";
char _Fahrenheit[] = " f";


//-----------------------------------------------------------------------
// EXTERN DATA AND ROUTINES
//-----------------------------------------------------------------------
extern bool display_found;
extern byte tprobe1;
extern float temp;
extern byte tempcompstate;
extern long fcurrentposition; 
extern long ftargetposition;
extern char firmwareName[];
extern char firmwareVersion[];
extern struct config_t myfocuser;


//-----------------------------------------------------------------------
// VARS
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// CODE
//-----------------------------------------------------------------------
void DisplayInit(void) {

  Wire.begin();

  // check if display is present
  Wire.beginTransmission(LCDADDRESS);
  if (Wire.endTransmission() != 0) {
    //Serial.println("Err-Display not found");
    display_found = false;
    return;
  }

  display_found = true;
  _Display = new LiquidCrystal_I2C(LCDADDRESS, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);

  _Display->begin(16, 2);
  _Display->setBacklight(HIGH);
  _Display->clear();
}


//-----------------------------------------------------------------------
// LCD1602
//-----------------------------------------------------------------------
void displaypg1() {
  _Display->print(_postxt);
  _Display->print(fcurrentposition);

  _Display->setCursor(0, 1);
  _Display->print(_targtxt);
  _Display->print(ftargetposition);
}

void displaypg2() {
  _Display->print(_coilpwr);
  _Display->print(myfocuser.coilpower);

  _Display->setCursor(0, 1);
  _Display->print(_reverse);
  _Display->print(myfocuser.reversedirection);
}

void displaypg3() {
  // display values on LCD1602
  _Display->print(_temp);
  if (tprobe1 == 0) {
    _Display->print(_dash);
  } else {
    float tempval = temp;
    if (TEMPERATURE_MODE == FAHRENHEIT) {
      tempval = (tempval * 1.8) + 32;
    }
    _Display->print(tempval);
  }
  _Display->setCursor(0, 1);
  _Display->print(_maxstep);
  _Display->print(myfocuser.maxstep);
}

void displaypg4() {
  _Display->print(_mspeed);
  _Display->print(myfocuser.motorspeed);

  _Display->setCursor(0, 1);
  _Display->print(_stepmode);
  _Display->print(STEP_MODE);
}

void displaypg5() {
  _Display->print(_blin);
  _Display->print(myfocuser.backlash_in_enabled);
  _Display->setCursor(9, 0);
  _Display->print(myfocuser.backlashsteps_in);

  _Display->setCursor(0, 1);
  _Display->print(_blout);
  _Display->print(myfocuser.backlash_out_enabled);
  _Display->setCursor(9, 1);
  _Display->print(myfocuser.backlashsteps_out);
}

void displaypg6() {
  _Display->print(_tempcomp);
  _Display->print(tempcompstate);

  _Display->setCursor(0, 1);
  _Display->print(_tempmode);
  if (TEMPERATURE_MODE == CELCIUS) {
    _Display->print(_Celsius);
  } else {
    _Display->print(_Fahrenheit);
  }
}


//-----------------------------------------------------------------------
// UPDATE FOCUSER POSITION AND TARGET POSITION
//-----------------------------------------------------------------------
void DisplayUpdatePosition() {
  if (display_found == false) {
    return;
  }

  _Display->setCursor(0, 0);
  _Display->print(_clearstr);

  _Display->setCursor(0, 0);
  _Display->print(_postxt);
  _Display->print(fcurrentposition);

  _Display->setCursor(0, 1);
  _Display->print(_clearstr);

  _Display->setCursor(0, 1);
  _Display->print(_targtxt);
  _Display->print(ftargetposition);
}

//-----------------------------------------------------------------------
// UPDATE DISPLAY PAGE
//-----------------------------------------------------------------------
void DisplayUpdatePages(void) {
  unsigned static int displaybitmask = 1;

  if (display_found == false) {
    //Serial.println("display NOT Found");
    return;
  }

  //Serial.println("DIS002");

  _Display->clear();  // clrsc
  unsigned int page = 0;
  String mypage = String(myfocuser.display_option, BIN);

#if (DISPLAYTYPE == DISPLAY_LCD1602)
  for (unsigned int i = 0; i < mypage.length(); i++) {
    page *= 2;
    if (mypage[i] == '1') {
      page++;
    }
  }
  // find the next page to display
  // mask off one bit at a time
  while ((page & displaybitmask) == 0) {
    displaybitmask *= 2;  // skip this page as it is not enabled
    // pages 1 to 6 [note: displaybitmask is multiples of 2]
    if (displaybitmask > 32) {
      displaybitmask = 1;
      break;
    }
  }  // while((screenmask & displaybitmask) == 0)

  // displaybitmask is now the page to display, 1=pg1, 2=pg2, 4=pg3, 8=pg4 etc
  switch (displaybitmask) {
    case 1: displaypg1(); break;
    case 2: displaypg2(); break;
    case 4: displaypg3(); break;
    case 8: displaypg4(); break;
    case 16: displaypg5(); break;
    case 32: displaypg6(); break;
    default: displaypg1(); break;
  }
  displaybitmask *= 2;  // next page
#endif                  // lcd 1602

#if (DISPLAYTYPE == DISPLAY_LCD1604)
  for (unsigned int i = 0; i < mypage.length(); i++) {
    page *= 2;
    if (mypage[i] == '1') {
      page++;
    }
  }
  // find the next page to display
  while ((page & displaybitmask) == 0)  // mask off one bit at a time
  {
    displaybitmask *= 2;  // skip this page as it is not enabled
    // pages 1 to 3
    if (displaybitmask > 4) {
      displaybitmask = 1;
      break;
    }
  }                        // while((screenmask & displaybitmask) == 0)
  switch (displaybitmask)  // displaybitmask is now the page to display, 1=pg1, 2=pg2, 4=pg3, 8=pg4 etc
  {
    case 1: displaypg1(); break;
    case 2: displaypg2(); break;
    case 4: displaypg3(); break;
    default: displaypg1(); break;
  }
  displaybitmask *= 2;  // next page
#endif                  // lcd1604

#if (DISPLAYTYPE == DISPLAY_LCD2004)
  for (unsigned int i = 0; i < mypage.length(); i++) {
    page *= 2;
    if (mypage[i] == '1') {
      page++;
    }
  }
  // find the next page to display
  while ((page & displaybitmask) == 0)  // mask off one bit at a time
  {
    displaybitmask *= 2;     // skip this page as it is not enabled
    if (displaybitmask > 4)  // pages 1 to 3
    {
      displaybitmask = 1;
      break;
    }
  }                        // while((screenmask & displaybitmask) == 0)
  switch (displaybitmask)  // displaybitmask is now the page to display, 1=pg1, 2=pg2, 4=pg3, 8=pg4 etc
  {
    case 1: displaypg1(); break;
    case 2: displaypg2(); break;
    case 4: displaypg3(); break;
    default: displaypg1(); break;
  }
  displaybitmask *= 2;  // next page
#endif                  // lcd2004
}
#endif
