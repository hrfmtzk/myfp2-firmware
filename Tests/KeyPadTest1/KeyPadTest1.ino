// TEST1 4x4 MEMBRANE KEYPAD PCF8274 I2C BOARD
// This program requires connecting the Keypad 4x4 matrix to the controller via I2c
// This program requires an LCD1602 display connected to the controller via I2C

// The serial port is set to speed 9600bps
//
// When running
// Any keypress on the keypad is shown in the serial port monitor
// AND
// displayed on the LCD1602

#include <Arduino.h>
#include <Wire.h>  // needed for I2C
#include <LCD.h>
#include <LiquidCrystal_I2C.h>
#include <myi2ckeypad.h>  // courtesy by Angelo Santo - do not change or update, library is in myFocuserPro2libraries

#define ROWS 4
#define COLS 4
#define PCF8574_ADDR 0x20  // With A0, A1 and A2 of PCF8574 to ground I2C address is 0x20
i2ckeypad kpd = i2ckeypad(PCF8574_ADDR, ROWS, COLS);

#define SerialPortSpeed 9600  // define serial port speed - valid values are 9600, 57600

LiquidCrystal_I2C lcd(0x3f, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);

// Setup
void setup() {
  Serial.begin(SerialPortSpeed);  // initialize serial for ASCOM

  Wire.begin();  // initialize keypad
  kpd.init();

  Serial.print("Test1\n");
  lcd.begin(16, 2);
  lcd.setBacklight(HIGH);
  lcd.clear();
  lcd.print("Test1-PCF8574");
}  // end of setup()

// Main Loop
void loop() {
  char key = kpd.get_key();  // read keypad

  if (key != '\0') {
    Serial.print(key);
    lcd.setCursor(0, 1);
    lcd.print("  ");
    lcd.setCursor(0, 1);
    lcd.print(key);
  }
  delay(100);
}
