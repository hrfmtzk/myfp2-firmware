//Nokia5110-SampleCode.txt

#include <Arduino.h>
#include <LCD5110_Basic.h>

// ---------------------------------------------------------------
// EXTERNS
// ---------------------------------------------------------------
extern uint8_t SmallFont[];


// ---------------------------------------------------------------
// DEFINES
// ---------------------------------------------------------------
#define SLOW 0
#define MED 1
#define FAST 2


// ---------------------------------------------------------------
// DATA
// ---------------------------------------------------------------
long lastdisplayupdate;
long fcurrentposition = 5000;
long ftargetposition = 10000;
bool coilpower = false;
bool reverse = false;
bool tempmode = false;
bool tprobe1 = true;
int motorspeed = SLOW;
float tempval = 20.25;
float temp
 = 20.75;
char yesstr = 'Y';
char nostr = 'N';

LCD5110* nokialcd;


// ---------------------------------------------------------------
// START DISPLAY
// ---------------------------------------------------------------
void DisplayInit(void) {
  lastdisplayupdate = millis();
  _Display = new LCD5110(8, 9, 10, 11, 12);
  _Display->InitLCD();
  _Display->setFont(SmallFont);
  _Display->clrScr();
}

// ---------------------------------------------------------------
// SHOW DISPLAY
// ---------------------------------------------------------------
void displaypg1() {
  String str;
  char tempString[8];
  float tempval = 20.0;

  str = "Posn= " + String(fcurrentposition);
  _Display->print(str, LEFT, 0);
  str = "Targ= " + String(ftargetposition);
  _Display->print(str, LEFT, 8);
  str = "CPwr= ";
  if (coilpower) {
    str = str + yesstr;
  } else {
    str = str + nostr;
  }
  _Display->print(str, LEFT, 16);
  str = "RDir= ";
  if (reverse) {
    str = str + yesstr;
  } else {
    str = str + nostr;
  }
  _Display->print(str, LEFT, 24);

  str = "Temp= ";
  if (tprobe1 == 0) {
    str = str + "--";
  } else {
    tempval = temp;
    if (tempmode == 1) {
      /* 4 is mininum width, 2 is precision; float value is copied onto str_temp*/
      dtostrf(tempval, 4, 2, tempString);
      str = str + tempString;
    } else {
      tempval = (tempval * 1.8) + 32;
      dtostrf(tempval, 4, 2, tempString);
      str = str + tempString;
    }
  }
  _Display->print(str, LEFT, 32);

  switch (motorspeed) {
    case SLOW: str = "MSpd= Slow"; break;
    case MED: str = "MSpd= Med"; break;
    case FAST: str = "MSpd= Fast"; break;
  }
  _Display->print(str, LEFT, 40);
}

void setup() {
  Serial.begin(9600);
  while (!Serial)
    ;
  DisplayInit();

}

void loop() {
  displaypg1();
  delay(5000);
  fcurrentposition += 25;
  temp
 += 0.25;
}
