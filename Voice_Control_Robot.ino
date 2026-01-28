#include "AFMotor_R4.h"
#include <SoftwareSerial.h>
// Define pins for Bluetooth module
// Connect HC-05 TX → Arduino pin 0
// Connect HC-05 RX → Arduino pin 1 (through voltage divider if needed)
SoftwareSerial BTSerial(0, 1);  // RX, TX

const int MOTOR_1 = 1;
const int MOTOR_2 = 2;
const int MOTOR_3 = 3;
const int MOTOR_4 = 4;

AF_DCMotor motor1(MOTOR_1);  // create motor object, 64KHz pwm
AF_DCMotor motor2(MOTOR_2);  // create motor object, 64KHz pwm
AF_DCMotor motor3(MOTOR_3);  // create motor object, 64KHz pwm
AF_DCMotor motor4(MOTOR_4);  // create motor object, 64KHz pwm

String state;
int Speed = 50;

void setup() {
  motor1.setSpeed(Speed);  // set the motor speed to 0-255
  motor2.setSpeed(Speed);
  motor3.setSpeed(Speed);
  motor4.setSpeed(Speed);
  Serial.begin(9600);
  BTSerial.begin(9600);  // Bluetooth module baud rate
  Serial.println("Bluetooth Echo Tester Ready");
  delay(500);
}


// Copilot Garbage
void loop() {
  // If data comes from Bluetooth
  if (BTSerial.available()) {
    // Read the incoming data as a string
    String incoming = BTSerial.readStringUntil('\n');  // read until newline
    incoming.trim();                                   // remove spaces/newlines

    // Debug: show what was received
    Serial.println("Received via BT: " + incoming);

    // ================================
    // Case 1: Single-character commands (keypad)
    // ================================
    if (incoming.length() == 1) {
      char c = incoming.charAt(0);

      if (c == '1') {
        forward();
      } else if (c == '2') {
        backward();
      } else if (c == '3') {
        turnLeft();
      } else if (c == '4') {
        turnRight();
      } else if (c == '5') {
        Stop();
      } else {
        Serial.println("Unknown single-char command: " + String(c));
      }
    }

    // ================================
    // Case 2: Word-based commands (voice)
    // ================================
    else {
      if (incoming.equalsIgnoreCase("forward")) {
        forward();
      } else if (incoming.equalsIgnoreCase("backward")) {
        backward();
      } else if (incoming.equalsIgnoreCase("left")) {
        turnLeft();
      } else if (incoming.equalsIgnoreCase("right")) {
        turnRight();
      } else if (incoming.equalsIgnoreCase("stop")) {
        Stop();
      } else if (incoming.equalsIgnoreCase("move forward")) {
        forward();
        delay(400);
        incoming = "stop";
      } else if (incoming.equalsIgnoreCase("move backward")) {
        backward();
        delay(400);
        incoming = "stop";
      } else if (incoming.equalsIgnoreCase("turn left")) {
        turnLeft();
        delay(400);
        incoming = "stop";
      } else if (incoming.equalsIgnoreCase("turn right")) {
        turnRight();
        delay(400);
        incoming = "stop";
      } else {
        // Optional: handle speed values if voice sends numbers
        int val = incoming.toInt();
        if (val > 10 && val <= 255) {
          Speed = val;
          motor1.setSpeed(Speed);
          motor2.setSpeed(Speed);
          motor3.setSpeed(Speed);
          motor4.setSpeed(Speed);
          Serial.println("Speed set to: " + String(Speed));
        } else {
          Serial.println("Unknown word command: " + incoming);
        }
      }
    }
  }

  delay(80);
}
//


void forward() {
  motor1.run(FORWARD);  // turn it on going forward
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void backward() {
  motor1.run(BACKWARD);  // the other way
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnRight() {
  motor1.run(FORWARD);  // the other right
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  motor1.run(BACKWARD);  // turn it on going left
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void Stop() {
  motor1.run(RELEASE);  // stopped
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}