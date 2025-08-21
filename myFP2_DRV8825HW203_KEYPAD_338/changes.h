/*
Changes

_334_5
Fix error in Display not starting


_334
Sketch uses 25088 bytes (81%) of program storage space. Maximum is 30720 bytes.
Global variables use 1165 bytes (56%) of dynamic memory

Rename focuserconfig.h to config.h, rename myDefines.h to defines.h
Rewrite Display code, display types and function names
Rewrite Serial Code to improve execution speed and lower program space
Delete StepMode and use Constants
myBoards.h and .cpp, serialcomms.h :55 and :56
Change motor delay from unsigned long to int; myfocuser.stepdelay
  int get_stepdelay(void);
  int get_motortimerinterval(void);
serialcomms.h changes
Additional editing, make display text same for LCD1602
Delete BUZZER, INOUT LEDS
Delete all DebugPrint statements
Change all HPSWDebugPrint statements to Serial.print
Delete Is the controller a Micro option
Fix for missing #endif in resetdisplay_option()
Fix for case 36 error
Fix for case 76 error
Delete BT code, not supported in Keypad 4x4
Delete deprecated vars, movestarted, newPos, motorSpeedDelay, motorSpeedDelay, ch1tempval, maxSteps
Error in serialcomms.h "#include "HardwareSerial.h"

Sketch uses 25626 bytes (83%) of program storage space. Maximum is 30720 bytes.
Global variables use 1359 bytes (66%) of dynamic memory


*/