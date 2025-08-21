// Include the Stepper library:
#include <Stepper.h>

// Define number of steps per revolution:
const int stepsPerRevolution = 200;

// Initialize the stepper  - if using unl2003 board
Stepper myStepper = Stepper(stepsPerRevolution, 4, 5, 6, 7);

void setup() {
  // Set the motor speed (RPMs):
  myStepper.setSpeed(40);
}

void loop() {
  // Step one revolution in one direction:
  myStepper.step(200);

  delay(2000);

  // Step on revolution in the other direction:
  myStepper.step(-200);

  delay(2000);
}
