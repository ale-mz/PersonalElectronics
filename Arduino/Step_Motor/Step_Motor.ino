#include <Stepper.h>
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
const int stepsPerRevolution = 200;
Stepper myStepper(stepsPerRevolution, 8, 9, 10, 11);

int paso[4][4]=
{
  {1,1,0,0},
  {0,1,1,0},
  {0,0,1,1},
  {1,0,0,1},
};

void setup() {
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
}

void loop() {
  for (int i=0;i<4;i++)
  
  {
    digitalWrite(IN1, paso[i][0]);
    digitalWrite(IN2, paso[i][1]);
    digitalWrite(IN3, paso[i][2]);
    digitalWrite(IN4, paso[i][3]);
    delay(10);

    Serial.begin (9600);
    Serial.println (i);

    int sensorReading = analogRead(A0);
    int motorSpeed = map(sensorReading, 0, 1023, 0, 100);
     if (motorSpeed > 0) {
      myStepper.setSpeed(motorSpeed);
      myStepper.step(stepsPerRevolution / 50);
  }

}
}
