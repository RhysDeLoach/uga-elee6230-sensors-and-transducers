///////////////////////////////////////////////////////////////////////////////
// File Name: lab_01d.ino
//
// Description: This program reads a potentiometer and controls two servos, one 
// with linear mapping and one with a sigmoid mapping, demonstrating analog 
// input scaling and nonlinear control of actuators.
//
// Record of Revisions (Date | Author | Change):  
// 09/04/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <Servo.h>
#include <math.h>

Servo servo1;
Servo servo2;

const int potPin = A0; 

void setup() {
  servo1.attach(28);
  servo2.attach(27);
}

void loop() {
  // Read potentiometer (0-1023)
  int potValue = analogRead(potPin);

  // Map potentiometer to 0-180 for linear servo
  int servoPosition1 = map(potValue, 0, 1023, 0, 180);
  servo1.write(180 - servoPosition1); // Switch direction

  // Convert potentiometer to 0-1 range for sigmoid
  double x = (double)potValue / 1023.0;
  double k = 10.0;
  double y = 1.0 / (1.0 + exp(-k * (x - 0.5))); // Sigmoid function
  int servoPosition2 = (int)(y * 180.0);
  servo2.write(180 - servoPosition2); // Switch direction

  delay(15);
}