#include <Servo.h>

Servo baseServo;
Servo armServo;
Servo gripperServo;

const int potBase = A0;
const int potArm = A1;
const int potGripper = A2;

const int buttonPin = 2;

void setup() {

  baseServo.attach(9);
  armServo.attach(10);
  gripperServo.attach(11);

  pinMode(buttonPin, INPUT_PULLUP);

  // Initial position
  baseServo.write(90);
  armServo.write(90);
  gripperServo.write(80);

  delay(1000);
}

void loop() {

  // Button pressed?
  if (digitalRead(buttonPin) == LOW) {

    automaticPickAndPlace();

    delay(500);
  }

  else {

    // Manual mode
    int baseValue = analogRead(potBase);
    int armValue = analogRead(potArm);
    int gripperValue = analogRead(potGripper);

    int baseAngle =
      map(baseValue, 0, 1023, 0, 180);

    int armAngle =
      map(armValue, 0, 1023, 20, 160);

    int gripperAngle =
      map(gripperValue, 0, 1023, 20, 100);

    baseServo.write(baseAngle);
    armServo.write(armAngle);
    gripperServo.write(gripperAngle);

    delay(15);
  }
}


void automaticPickAndPlace() {

  // Home position
  baseServo.write(90);
  armServo.write(90);
  gripperServo.write(100);
  delay(1000);

  // Move toward object
  baseServo.write(60);
  delay(500);

  // Open gripper
  gripperServo.write(100);
  delay(500);

  // Lower arm
  armServo.write(130);
  delay(700);

  // Close gripper
  gripperServo.write(40);
  delay(700);

  // Lift object
  armServo.write(70);
  delay(700);

  // Move to destination
  baseServo.write(120);
  delay(800);

  // Lower arm
  armServo.write(120);
  delay(700);

  // Release object
  gripperServo.write(100);
  delay(700);

  // Return home
  armServo.write(90);
  baseServo.write(90);
  delay(1000);
}
