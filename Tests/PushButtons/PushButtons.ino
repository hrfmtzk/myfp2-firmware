// TestPB
//
// (c) Copyright Robert Brown 2014-2024 All Rights Reserved.
// Permission is granted for personal and Academic/Educational use only.

// Test Push Buttons

#include <Arduino.h>

// define Push Buttons, use voltage divider network for two push button switches using A0, use software debouncing
#define PBSWITCHESPIN A0  // push button switches wired to A0 via resistor divider network

// Setup
void setup() {
  Serial.begin(9600);
  delay(1000);
  Serial.println("Starting pushbutton test");
}

int sampletable[5];
int btnval;
  
void loop() {
  // SPECIAL NOTE START
  // check pushbutton switches
  // if you are not using the Push Button switches this part of code MUST BE DELETED
  
  Serial.println("Starting catch samples");


  digitalWrite(A0, HIGH);
  delay(5);
  for (int sample=0; sample < 5; sample++)
  {
    delay(50);
    btnval = analogRead(A0);
    sampletable[sample] = btnval;   
    //Serial.println(btnval);
  }

  // average sample
  int total = 0;
  for (int sample=0; sample < 5; sample++)
  {
    total = total + sampletable[sample];   
  } 
  int average = total / 5;
  Serial.print("total : ");
  Serial.println(total);
  Serial.print("Average sample = ");
  Serial.println(average); 

  // lowest sample
  int lowest = 1024;
  for (int sample=0; sample < 5; sample++)
  {
    if (sampletable[sample] < lowest) 
    {
      lowest = sampletable[sample];  
    }
  }  
  
  // highest sample
  int highest = 0;
  for (int sample=0; sample < 5; sample++)
  {
    if (sampletable[sample] > highest) 
    {
      highest = sampletable[sample];  
    }
  }  

  Serial.print("Lowest sample = ");
  Serial.println(lowest);
  Serial.print("highest sample = ");
  Serial.println(highest); 

  
  delay(1000);
}
