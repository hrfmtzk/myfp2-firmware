// BLUETOOTH
//
// (c) Copyright Robert Brown 2014-2017. All Rights Reserved.
// Permission is granted for personal and Academic/Educational use only.

// BlueTooth HC-05 Module wired as follows
// EN/CMD       // do not connect
// RX to middle of 2K and 1K resistor - other end of 2K resistor to D11 and other end of 1K resistor to ground
// TX to D10
// STATE        // do not connect


#include <Arduino.h>
#include <SoftwareSerial.h>  

// define serial port speed - valid values are 9600, 57600
#define SerialPortSpeed 9600
#define BTPortSpeed 9600

#define btRX 11
#define btTX 10
// define Bluetooth Adapter
SoftwareSerial btSerial(btTX, btRX);

char btinChar;
char inChar;

// Setup
void setup() {
  // initialize serial port
  Serial.begin(SerialPortSpeed);

  // start bt adapter
  btSerial.begin(BTPortSpeed);

  clearSerialPort();
  clearbtPort();
}

// Main Loop
void loop() {
  // anything recieved on BT will then be sent on Serial Port
  // anything recieved on Serial Port will tranmist on BT

  if (btSerial.available()) {
    btinChar = (char)btSerial.read();
    Serial.print(btinChar);
  }

  if (Serial.available()) {
    inChar = (char)Serial.read();
    btSerial.print(inChar);
  }
}

void clearSerialPort() {
  while (Serial.available()) {
    inChar = Serial.read();
  }
}

void clearbtPort() {
  while (btSerial.available()) {
    btinChar = btSerial.read();
  }
}
