// Test Buzzer

#define BUZZERPIN A3

void setup(void) {
  Serial.begin(9600);
  Serial.println("Testing buzzer");
  pinMode(BUZZERPIN, OUTPUT);  // turn ON the Buzzer - provide power ON beep
}

void loop() {
  Serial.println("Buzzer ON");
  digitalWrite(BUZZERPIN, 1);
  delay(2000);
  Serial.println("Buzzer OFF");
  digitalWrite(BUZZERPIN, 0);
  delay(2000);
}
