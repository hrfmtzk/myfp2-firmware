// TestHomePositionSwitch
//
// (c) Copyright Robert Brown 2014-2016 All Rights Reserved.
// Permission is granted for personal and Academic/Educational use only.

// Test Home Position Switch v1, switch connected to D12

#include <Arduino.h>
#include <Bounce2.h>  // needed to debounce Home Position switch, see https://github.com/thomasfredericks/Bounce2

#define HOMEPOSITIONSWITCH 1

// define serial port speed - valid values are 9600, 57600
#define SERIALPORTSPEED 9600

#define HPSWPIN 12  // home position switch is on D12

Bounce hpswbounce = Bounce();  // Setup debouncer for hp switch
bool hpswstate;

// Setup
void setup() {
  Serial.begin(SERIALPORTSPEED);

  // Init Home Position Switch pin as an input
  pinMode(HPSWPIN, INPUT_PULLUP);

  hpswstate = false;
  hpswbounce.attach(HPSWPIN);
  hpswbounce.interval(5);
}

// Main Loop
void loop() {
  // check if focuser has hit Mechanical Home switch
  hpswbounce.update();
    hpswstate = !(hpswbounce.read();
    if (hpswstate == true) 
    {
    Serial.println("----------------");
    Serial.println("hpsw closed.....");
    Serial.println("----------------");
    }
    else              
    {
    Serial.println("hpsw open");
    }
    delay(500);     // slow down the loop a bit
}
