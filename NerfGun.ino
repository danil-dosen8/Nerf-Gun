#include <Servo.h>

Servo ESC1;
Servo ESC2;
unsigned long lastShot;

const int Trigger = 7;
const int Solenoid = 8;
bool motorstatus = false;
bool lastTriggerStatus = false;

void setup() {
  Serial.begin(9600);
  pinMode(Solenoid, OUTPUT);
  pinMode(Trigger,INPUT);
  //Setup for ESC's
  ESC1.attach(9, 1000, 2000);
  ESC2.attach(10, 1000, 2000);
  ESC1.write(180);
  ESC2.write(180);
  delay(2000);
  ESC1.write(0);
  ESC2.write(0);
  delay(2000);
}

void loop()
{
  bool triggerStatus = digitalRead(Trigger);
  if(triggerStatus && !lastTriggerStatus) {
    if(!motorstatus) {
      ESC1.write(180);
      ESC2.write(180);
      delay(75);
      digitalWrite(Solenoid, HIGH);
      delay(50);
      digitalWrite(Solenoid, LOW);
      lastShot = millis();
      motorstatus = true;
    } else if(motorstatus) {
      digitalWrite(Solenoid, HIGH);
      delay(50);
      digitalWrite(Solenoid, LOW);
      lastShot = millis();
    }
  }

  lastTriggerStatus = triggerStatus;
  
  if(motorstatus) {
    if(millis() - lastShot > 1000) {
      motorstatus = false;
      ESC1.write(0);
      ESC2.write(0);
    }
  }
}
