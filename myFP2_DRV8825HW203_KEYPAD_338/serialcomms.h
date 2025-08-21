//-----------------------------------------------------------------------
// myFocuserPro2 Serial Comms
// (c) R Brown, 2014-2024, All rights reserved.
// (c) Holger Manz, 2019-2021, All rights reserved.
// (c) Joel Collet, move-timer, 2021-2022, All rights reserved
//-----------------------------------------------------------------------
#ifndef serialcomms_h
#define serialcomms_h


//-----------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------
#include <Arduino.h>
#include "config.h"
#include <myQueue.h>  // Steven de Salas


//-----------------------------------------------------------------------
// EXTERNS
//-----------------------------------------------------------------------
extern void software_Reboot(void);
extern void setfocuserdefaults(void);
extern void writeEEPROMNow(void);

extern long ftargetposition;
extern long fcurrentposition;
extern byte isMoving;
extern volatile bool hpswstate;
extern byte stepperpower;

extern byte display_pages;
extern byte display_option;

extern byte tprobe1;
extern float temp;
extern byte tempcompstate;

extern byte writenow;
extern char firmwareName[];
extern char firmwareVersion[];

extern Queue<String> queue;
extern String line;

extern void DisplayUpdatePosition();


//-----------------------------------------------------------------------
// SERIAL COMMUNICATIONS
//-----------------------------------------------------------------------
void SendMessage(const char *str) {
  Serial.print(str);
}

void SendPacket(const char token, const char *str) {
  char buff[32];
  snprintf(buff, sizeof(buff), "%c%s%c", token, str, EOC);
  SendMessage(buff);
}

void SendPacket(const char token, const int val) {
  char buff[32];
  snprintf(buff, sizeof(buff), "%c%d%c", token, val, EOC);
  SendMessage(buff);
}

void SendPacket(const char token, double val) {
  char result[8];
  dtostrf(val, 2, 2, result);
  SendPacket(token, result);
}

void SendPacket(const char token, const long val) {
  char buff[32];
  snprintf(buff, sizeof(buff), "%c%lu%c", token, val, EOC);
  SendMessage(buff);
}

void SendPacket(const char token, const unsigned long val) {
  char buff[32];
  snprintf(buff, sizeof(buff), "%c%lu%c", token, val, EOC);
  SendMessage(buff);
}


//-----------------------------------------------------------------------
// COMMAND HANDLER
//-----------------------------------------------------------------------
void ser_comms() {
  int cmdval;
  String receiveString = "";
  String WorkString = "";
  byte bval;
  int ival;
  long tmppos;

  if (queue.count() == 0) {
    return;
  }

  receiveString = (String)queue.pop();
  cmdval = receiveString.substring(0, 2).toInt();
  WorkString = receiveString.substring(2, receiveString.length());

  switch (cmdval) {
    case 0:  // Get focuser position
      SendPacket('P', fcurrentposition);
      break;

    case 1:  // Get isMoving
      SendPacket('I', isMoving);
      break;

    case 2:  // Get controller status
      SendPacket('E', "OK");
      break;

    case 3:  // Get firmware version
      SendPacket('F', firmwareVersion);
      break;

    case 4:  // Get firmware name
      {
        char buff[32];
        snprintf(buff, sizeof(buff), "%s%c%c%s", firmwareName, '\r', '\n', firmwareVersion);
        SendPacket('F', buff);
      }
      break;

    case 5:  // Set new target position to xxxxxx (and focuser initiates immediate move to xxxxxx)
      // check if focuser is moving
      if (isMoving == 0) {
        tmppos = (long)WorkString.toInt();
        tmppos = (tmppos < 0) ? 0 : tmppos;
        tmppos = (tmppos > myfocuser.maxstep) ? myfocuser.maxstep : tmppos;
        ftargetposition = tmppos;
#if defined(DISPLAYTYPE)
        DisplayUpdatePosition();
#endif
        writenow = 1;
        isMoving = 1;
      }
      break;

    case 6:  // Get temperature
      SendPacket('Z', temp);
      break;

    case 7:  // Set MaxStep between 1000 and 2000000
      tmppos = (long) WorkString.toInt();
      tmppos = (tmppos >= FOCUSERUPPERLIMIT) ? FOCUSERUPPERLIMIT : tmppos;
      tmppos = (tmppos < fcurrentposition) ? fcurrentposition : tmppos;
      tmppos = (tmppos < FOCUSERLOWERLIMIT) ? FOCUSERLOWERLIMIT : tmppos;
      myfocuser.maxstep = tmppos;
      writenow = 1;
      break;

    case 8:  // Get maxStep
      SendPacket('M', myfocuser.maxstep);
      break;

      // Note: Case 9 and 10 are not used in ASCOM, Windows, INDI and Linux app
      //case 9:  // Get inoutled mode, pulse or move
      // ignore, for ESP32
      //  SendPacket('$', 0);
      //  break;

      //case 10:  // Get maxIncrement
      //  SendPacket('Y', myfocuser.maxstep);
      //  break;

    case 11:  // Get coilpower setting, 0 off, 1 on
      SendPacket('O', myfocuser.coilpower);
      break;

    case 12:  // Set coil power
      myfocuser.coilpower = (byte) WorkString[0] - '0';
      driverboard->set_motorpower(myfocuser.coilpower);
      writenow = 1;
      break;

    case 13:  // Get reverse direction setting, 0 off, 1 on
      SendPacket('R', myfocuser.reversedirection);
      break;

    case 14:  // Set reverse direction
      if (isMoving == 0) {
        myfocuser.reversedirection = (byte) WorkString[0] - '0';
        writenow = 1;
      }
      break;

    case 15:  // Set motorspeed
      myfocuser.motorspeed = (byte) WorkString.toInt() & 3;
      writenow = 1;
      break;

      //case 16:  // Set display to celsius
      // ignore, this is read only, see config.h
      //break;

      //case 17:  // Set display to fahrenheit
      // ignore, this is read only, see config.h
      //break;

      //case 18: // Set StepSize Enabled
      // step size is permanently enabled and cannot be disabled
      //break;

      //case 19:  // Set the step size value - double type, eg 2.1
      // step size is ready only, set value in config.h
      //break;

      //case 20:  // Set the temperature resolution setting for the DS18B20 temperature probe
      // ignore, this is read only, see config.h

      //break;

    case 21:  // Get temp probe resolution
      SendPacket('Q', TEMPERATURE_RESOLUTION);
      break;

      //case 22:  // Set the temperature coefficient value to xxx
      // ignore, this is read only, see config.h
      //break;

    case 23:  // Set the temperature compensation state, ON (1) or OFF (0)
      if (tprobe1 != 0) {
        tempcompstate = (byte)WorkString[0] - '0';
        writenow = 1;
      }
      break;

    case 24:  // Get state of temperature compensation (enabled | disabled)
      SendPacket('1', tempcompstate);
      break;

    case 25:  // Get IF temperature compensation is available
      // this focuser supports temperature compensation if a probe is found
      SendPacket('A', tprobe1);
      break;

    case 26:  // Get temperature coefficient steps/degree
      SendPacket('B', TEMPERATURE_COEFFICIENT);
      break;

    case 27:  // stop a move - like a Halt
      ftargetposition = fcurrentposition;
      isMoving = 0;
      writenow = 1;
      break;

    case 28:  // home the motor to position 0
      if (isMoving == 0) {
        ftargetposition = 0;
        isMoving = 1;
      }
      break;

    case 29:  // Get step mode
      SendPacket('S', STEP_MODE);
      break;

      //case 30:  // Set step mode, is read only, see config.h
      //
      //break;

    case 31:  // Set focuser position
      if (isMoving == 0) {
          tmppos = (long)WorkString.toInt();
          tmppos = (tmppos < 0) ? 0 : tmppos;
          tmppos = (tmppos > myfocuser.maxstep) ? myfocuser.maxstep : tmppos;
          myfocuser.fposition = tmppos;
          fcurrentposition = ftargetposition = tmppos;
      }
      writenow = 1;
      break;

    case 32:  // Get if stepsize is enabled
      SendPacket('U', 1);
      break;

    case 33:  // Get stepsize, is read only, see config.h
      SendPacket('T', STEP_SIZE);
      break;

    case 34:  // Get the time that an LCD screen is displayed for, is read only, see config.h
      SendPacket('X', (_DISPLAYPAGETIME * 1000));
      break;

    case 35:  // Set length of time an LCD page is displayed for [2 - 10 meaning 2s to 15s]
      // field is read only - see config.h
      break;

      //case 36:  // enable/disable display off/on
      // if display is off, cannot use keypad
      // ignore, display always ON
      //break;

    case 37:  // Get display status
      SendPacket('D', 1);
      break;

    case 38:  // Get Temperature mode 1=Celsius, 0=Fahrenheit
      SendPacket('b', TEMPERATURE_MODE);
      break;

      //case 39:  // Get the new motor position (target) XXXXXX
      //SendPacket('N', ftargetposition);
      //break;

    case 40:  // Reset Arduino controller
      software_Reboot();
      break;

      //case 41:  // Set in-out LED mode (pulsed or move)
      // ignore, for ESP32
      //break;

    case 42:  // Reset focuser defaults
      setfocuserdefaults();
      ftargetposition = myfocuser.fposition;
      fcurrentposition = myfocuser.fposition;
      software_Reboot();
      break;

    case 43:  // Get motorspeed
      SendPacket('C', myfocuser.motorspeed);
      break;

      //case 44:  // Get Park enable state
      // ignore, for ESP32
      //SendPacket('G', 0);
      //break;

      //case 45:  // Set Park enable state
      // ignore, for ESP32
      //break;

      //case 46:  // Get in-out LED enable state
      // ignore, for ESP32
      //SendPacket('J', 0);
      //break;

      //case 47:  //  Set in-out LED enable state
      // ignore, for ESP32
      //break;

    case 48:  // save settings to EEPROM
      myfocuser.validdata = VALIDDATAFLAG;
      myfocuser.fposition = fcurrentposition;
      writeEEPROMNow();
      break;

    case 49:  // :49#         aXXXXX
      SendPacket('a', "b552efd");
      break;

    case 50:  // Get if HOMEPOSITIONSWITCH is enabled in firmware
#if defined(HOMEPOSITIONSWITCH)
      SendPacket('l', 1);
#else
      SendPacket('l', 0);
#endif
      break;

      //case 51:  // Get ESP32 WiFi Controller IP Address
      //esp32
      //SendPacket('$', "0.0.0.0");
      //break;

      //case 52:  // Get Park status (Not Parked, Parked)
      //esp32
      //SendPacket('$', 0);
      //break;

    case 53:  // Get number of pages to display
      SendPacket('$', display_pages);
      break;

      //case 54:  // Get ESP32 WiFi Controller SSID
      //SendPacket('$', "N/A");
      //break;

    case 55: // Get stepdelay  // Get motor speed delay (for current speed setting)
      SendPacket('0', myfocuser.stepdelay);
      break;

    case 56:  // set motorspeed delay for current speed setting
      {
        unsigned long msdelay = (unsigned long)WorkString.toInt();
        msdelay = (msdelay < 800) ? 800 : msdelay;
        msdelay = (msdelay > 12000) ? 12000 : msdelay;
        myfocuser.stepdelay = msdelay;
        writenow = 1;
      }
      break;

      //case 57:  // Get pushbutton enable state
      // ignore, for ESP32
      //SendPacket('$', 0);
      //break;

      //case 58:  // Set pushbutton enable state (0 or 1)
      // ignore, for ESP32
      //break;

      //case 59:  // Get Park time
      //SendPacket('$', 0);
      //break;

      //case 60:  // Set Park time (0-600)
      // ignore, for ESP32
      //break;

    case 61:  // Set update of position on lcd when moving (0=disable, 1=enable)
      myfocuser.display_updateonmove = (byte)WorkString[0] - '0';
      writenow = 1;
      break;

    case 62:  // Get update of position on lcd when moving (0=disable, 1=enable)
      SendPacket('L', myfocuser.display_updateonmove);
      break;

    case 63:  // Get status of home position switch. high = closed, low = open
#if defined(HOMEPOSITIONSWITCH)
      hpswstate = driverboard->get_hpsw();
#endif
      SendPacket('H', hpswstate);
      break;

    case 64:  // Move a specified number of steps
      if (isMoving == 0) {
        tmppos = (long)WorkString.toInt() + fcurrentposition;
        tmppos = (tmppos < 0) ? 0 : tmppos;
        tmppos = (tmppos > myfocuser.maxstep) ? myfocuser.maxstep : tmppos;
        ftargetposition = tmppos;
#if defined(DISPLAYTYPE)
        DisplayUpdatePosition();
#endif
        writenow = 1;
        isMoving = 1;
      }
      break;

      //case 65:  // Set jogging state enable/disable
      // not supported
      //break;

    case 66:  // Get jogging state enabled/disabled
      SendPacket('K', 0);
      break;

      //case 67:  // Set jogging direction, 0=IN, 1=OUT
      // not supported
      //break;

    case 68:  // Get jogging direction, 0=IN, 1=OUT
      SendPacket('V', 0);
      break;

    case 69:  // Get push button steps (0-255)
      // push buttons not supported
      SendPacket('?', 1);
      break;

      //case 70:  // Set push button steps (0-255)
      // push buttons not supported
      //break;

    case 71:  // Set delayaftermove in milliseconds
      myfocuser.delayaftermove = (byte) WorkString.toInt() & 255;
      writenow = 1;
      break;

    case 72:  // Get delayaftermove
      SendPacket('3', myfocuser.delayaftermove);
      break;

    case 73:  // Set Disable/enable backlash IN (going to lower focuser position)
      myfocuser.backlash_in_enabled = (byte)receiveString[2] - '0';
      writenow = 1;
      break;

    case 74:  // Get backlash in enabled status
      SendPacket('4', myfocuser.backlash_in_enabled);
      break;

    case 75:  // Set Disable/enable backlash OUT (going to lower focuser position)
      myfocuser.backlash_out_enabled = (byte)receiveString[2] - '0';
      writenow = 1;
      break;

    case 76:  // Get backlash OUT enabled status
      SendPacket('5', myfocuser.backlash_out_enabled);
      break;

    case 77:  // Set backlash in steps
      myfocuser.backlashsteps_in = (byte) WorkString.toInt() & 255;
      writenow = 1;
      break;

    case 78:  // Get number of backlash steps IN
      SendPacket('6', myfocuser.backlashsteps_in);
      break;

    case 79:  // Set backlash OUT steps
      myfocuser.backlashsteps_out = (byte) WorkString.toInt() & 255;
      writenow = 1;
      break;

    case 80:  // Get number of backlash steps OUT
      SendPacket('7', myfocuser.backlashsteps_out);
      break;

    case 81:  // Get STALL_VALUE (for TMC2209 stepper modules), not used for myFP2M
      SendPacket('8', 0);
      break;

      //case 82:  // Set STALL_VALUE (for TMC2209 stepper modules)
      // ignore
      //break;

    case 83:  // Get if there is a temperature probe
      SendPacket('c', tprobe1);
      break;

      //case 84:  // Set Nextion Page
      // ignore
      //break;

      //case 85:  // Set Serial Port Speed [Nextion only]
      // ignore
      //  break;

      //case 86:  // Get Serial Port Speed [Nextion only]
      //SendPacket('$', 9600);
      //break;

    case 87:  // Get tc direction
      SendPacket('k', myfocuser.tcdirection);
      break;

    case 88:  // Set tc direction
      myfocuser.tcdirection = (byte)WorkString[0] - '0';
      writenow = 1;
      break;

    case 89:  // Get stepper power
      SendPacket('9', stepperpower);
      break;

      //case 90:  // Set preset x [0-9] with position value yyyy [unsigned long]
      // ignore
      //  break;

      //case 91:  // Get focuserpreset x [0-9] value
      //SendPacket('$', 0);
      //break;

      //case 92:  // Set page display option, input=string, output=decimal
      // ignore
      //break;

    case 93:  // Get page display option
      {
        // convert the decimal to a string of 0's and 1's
        // hardcoded = "111111";
        char buff[7] = "111111";
        SendPacket('l', buff);
      }
      break;

      //case 94:  // Set DelayedDisplayUpdate (0=disabled, 1-enabled)
      // deprecated
      // break;

    case 95:  // Get DelayedDisplayUpdate (0=disabled, 1-enabled)
      // deprecated
      // STILL USED IN WINDOWS APP
      SendPacket('n', 0);
      break;
  }
}

//-----------------------------------------------------------------------
// CLEAR SERIAL PORT BUFFER
//-----------------------------------------------------------------------
void clearSerialPort() {
  while (Serial.available())
    Serial.read();
}

//-----------------------------------------------------------------------
// SERIALEVENT OCCURS WHENEVER NEW DATA COMES IN THE SERIAL RX.
//-----------------------------------------------------------------------
void serialEvent() {
  // : starts the command, # ends the command, do not store these in the command buffer
  // read the command until the terminating # character
  while (Serial.available()) {
    char inChar = Serial.read();
    switch (inChar) {
      case ':':  // start
        line = "";
        break;
      case EOC:  // end of command
        queue.push(line);
        break;
      default:  // anything else
        line = line + inChar;
        break;
    }
  }
}


// Controller is a Micro not supported

#endif
