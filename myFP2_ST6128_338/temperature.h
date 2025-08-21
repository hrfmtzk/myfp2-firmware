//-----------------------------------------------------------------------
// myFocuserPro2 Temperature Routines
// (c) R Brown, 2014-2024, All rights reserved.
// (c) Holger Manz, 2019-2021, All rights reserved.
//-----------------------------------------------------------------------

#ifndef temperature_h
#define temperature_h


//-----------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------
#include <Arduino.h>
#include "config.h"

#if defined(TEMPERATURE_PROBE)
#if (TPROBE == DS18B20)
#include <OneWire.h> 
#include <myDallasTemperature.h>
#else
#include <mydht.h> 
#endif 


//-----------------------------------------------------------------------
// EXTERNS
//-----------------------------------------------------------------------
extern byte tprobe1;  // indicates if a probe was found
extern float temp;
extern byte tempcompstate;
extern byte tempcompavailable;
extern long ftargetposition;


//-----------------------------------------------------------------------
// LOCAL DATA
//-----------------------------------------------------------------------
#if (TPROBE == DS18B20)
OneWire oneWirech1(TEMPPIN);  
DallasTemperature sensor1(&oneWirech1);
DeviceAddress tpAddress;    
#else
dht mydht;          // setup dhtxx sensor
double hval;        // humidity value - NOT USED
double tval;        // temperature value
byte dhtchk;        // variable to hold result of reading sensor
byte dhterrorflag;  // state of DHTxx sensor read, 1 = Error, 0 = OK
#endif


//-----------------------------------------------------------------------
// TEMPERATURE PROBE ROUTINES
//-----------------------------------------------------------------------
// DHT Sensor
void updatedhtsensor()
{
#if (TPROBE == DHTxx)
  // Read the humidity and temperature from DHTxx sensor
  dhterrorflag = 0;
  if ( TPROBE == DHT11 )
  {
    dhtchk = mydht.read11( dhtdata );
  }
  else if ( TPROBE == DHT21 )
  {
    dhtchk = mydht.read21( dhtdata );
  }
  else if ( TPROBE == DHT22 )
  {
    dhtchk = mydht.read22( dhtdata );
  }
  else if ( TPROBE == DHT33 )
  {
    dhtchk = mydht.read33( dhtdata );
  }
  else dhtchk = -3; // error - undefined sensor type

  if ( dhtchk == DHTLIB_OK )
  {
    // sensor is ok, so this is the main program now
    hval = mydht.humidity;        // read the humidity
    // Read the ambient temperature and add any calibration bias offset
    tval = mydht.temperature;
    tprobe1 = 1;
    tempcompavailable = 1;
  }
  else
  {
    // do nothing as cannot read sensor
    dhterrorflag = 1;
    tprobe1 = 0;
    tempcompstate = 0;
    tempcompavailable = 0;
  }
#endif // #if (TPROBE == DHTxx )
}


//-----------------------------------------------------------------------
// REQUEST TEMPERATURE READING
//-----------------------------------------------------------------------
void request_temperature(void)
{
#if defined(TEMPERATURE_PROBE)
  DebugPrintln("request_temperature");
  if (tprobe1 == 1)
  {
    DebugPrintln("Probe found");
    DebugPrintln("requestTemperature");
#if (TPROBE == DS18B20)
    sensor1.requestTemperatures();
#else
    updatedhtsensor();
#endif 
  }
  else
  {
    DebugPrintln("Probe NOT found");
  }
#endif
}


//-----------------------------------------------------------------------
// TEMPERATURE PROBE ROUTINES
// Initialise temperature probe
//-----------------------------------------------------------------------
void TemperatureInit(void) {
#if (TPROBE == DS18B20)
  pinMode(TEMPPIN, INPUT);   // Configure GPIO pin for temperature probe
  sensor1.begin();           // start the temperature sensor1
  sensor1.getDeviceCount();  // should return 1 if probe connected
  if (sensor1.getAddress(tpAddress, 0) == true) {
    // Serial.println("tprobe found");
    tprobe1 = 1;
    tempcompavailable = 1;
    // Set probe resolution
    sensor1.setResolution(tpAddress, TEMPRESOLUTION);  // Set probe resolution
    sensor1.requestTemperatures();
  } else {
    tprobe1 = 0;
    tempcompstate = 0;
    tempcompavailable = 0;
    // Serial.println("tprobe notfound");
  }
#else
  dhterrorflag = 0;
  updatedhtsensor();   // trigger read of sensor
#endif
}

//-----------------------------------------------------------------------
// READ TEMPERATURE
//-----------------------------------------------------------------------
float read_temp() {
  float result = temp;
  if (tprobe1 ) {      
    // Get channel 1 temperature, always in celsius
    result = sensor1.getTempCByIndex(0);
  }
  // check if reading is valid
  if ((result > -40.0) && (result < 80.0)) {
    temp = result;
  } else {
    result = temp;
  }
  return result;
}

//-----------------------------------------------------------------------
// UPDATE TEMPERATURE READINGS AND HANDLE TEMPERATURE COMPENSATION
//-----------------------------------------------------------------------
void update_temp(void) {
  static byte tcchanged = tempcompstate;

  if (tprobe1 == 1) {
    static byte requesttempflag = 0;  // start with request
    unsigned long timenow = millis();

    static float tempval;
    static float starttemp;  // start temperature to use when temperature compensation is enabled

    if (tcchanged != tempcompstate) {
      tcchanged = tempcompstate;
      if (tcchanged == 1) {
        starttemp = read_temp();
      }
    }

    // split between request and then read
    // this avoids waiting 750ms between request and read
    if (requesttempflag) {
      tempval = read_temp();
    } else {
      //sensor1.requestTemperatures();
      request_temperature();  // reads both sensors
    }

    requesttempflag ^= 1;  // toggle flag

    // check for temperature compensation
    if (tempcompstate == 1) 
    {
        // calculate if temp has moved by more than 1 degree
        if ((abs)(starttemp - tempval) >= 1) {
          long newPos;
          byte temperaturedirection;  // did temperature fall (1) or rise (0)?
          temperaturedirection = (tempval < starttemp) ? 1 : 0;
          // check if tc direction for compensation is inwards
          if (myfocuser.tcdirection == 0) {
            // temperature compensation direction is in, if a fall then move in else move out
            
            // check if temperature is falling
            if (temperaturedirection == 1) {
              // then move inwards
              newPos = ftargetposition - myfocuser.tempcoefficient;
            } else {
              // else move outwards
              newPos = ftargetposition + myfocuser.tempcoefficient;
            }
          } else {
            // temperature compensation direction is out, if a fall then move out else move in
            if (temperaturedirection == 1) {
              newPos = ftargetposition + myfocuser.tempcoefficient;
            } else {
              newPos = ftargetposition - myfocuser.tempcoefficient;
            }
          }
          newPos = (newPos > myfocuser.maxstep) ? myfocuser.maxstep : newPos;
          newPos = (newPos < 0) ? 0 : newPos;
          ftargetposition = newPos;
          starttemp = tempval;  // save this current temp point for future reference
        } // end of check for tempchange >= 1
    } // end of check for tempcomp enabled
  } // end of if tprobe
}

#endif
#endif