#include <AFMotor.h>

AF_DCMotor MotorFR(1);
AF_DCMotor MotorFL(2);
AF_DCMotor MotorBL(3);
AF_DCMotor MotorBR(4);

const int buzPin = 2;
const int headingLed = A5;
const int backLed = A4;
const int lowbatteryLed = A3;

int valSpeed = 255;

void setup() {
    Serial.begin(9600);

    pinMode(buzPin, OUTPUT);
    pinMode(headingLed, OUTPUT);   // <-- ДОДАНО
    pinMode(backLed, OUTPUT);
    pinMode(lowbatteryLed, OUTPUT);

    digitalWrite(headingLed, LOW); // світло вимкнене
    digitalWrite(backLed, LOW);
    digitalWrite(lowbatteryLed, LOW);

    MotorFL.setSpeed(valSpeed);
    MotorFR.setSpeed(valSpeed);
    MotorBL.setSpeed(valSpeed);
    MotorBR.setSpeed(valSpeed);

    MotorFL.run(RELEASE);
    MotorFR.run(RELEASE);
    MotorBL.run(RELEASE);
    MotorBR.run(RELEASE);
}

void loop() {
    while (Serial.available() > 0)
    {
        char command = Serial.read();
        Serial.println(command);

        switch(command) {
            case 'F': SetSpeed(valSpeed); MoveForward(); break;
            case 'B': SetSpeed(valSpeed); MoveBack(); break;
            case 'R': SetSpeed(valSpeed); TurnRight(); break;
            case 'L': SetSpeed(valSpeed); TurnLeft(); break;

            case 'G': MoveForwardLeft(); break;
            case 'H': MoveForwardRight(); break;
            case 'I': MoveBackwardLeft(); break;
            case 'J': MoveBackwardRight(); break;

            case 'S': Stop(); break;

            case 'Y': HonkHorn(); break;

            // ----- СВІТЛО -----
            case 'U': TurnOnHeadingLights(); break;
            case 'u': TurnOffHeadingLights(); break;

            case '1': SetSpeed(65); break;
            case '2': SetSpeed(130); break;
            case '3': SetSpeed(195); break;
            case '4': SetSpeed(255); break;
        }
    }
}

void MoveForward() {
    MotorFL.run(FORWARD);
    MotorFR.run(FORWARD);
    MotorBL.run(FORWARD);
    MotorBR.run(FORWARD);
}

void MoveBack() {
    MotorFL.run(BACKWARD);
    MotorFR.run(BACKWARD);
    MotorBL.run(BACKWARD);
    MotorBR.run(BACKWARD);
}

void TurnRight() {
    MotorFL.run(FORWARD);
    MotorBL.run(FORWARD);
    MotorFR.run(BACKWARD);
    MotorBR.run(BACKWARD);
}

void TurnLeft() {
    MotorFL.run(BACKWARD);
    MotorBL.run(BACKWARD);
    MotorFR.run(FORWARD);
    MotorBR.run(FORWARD);
}

void MoveForwardRight() {
    MotorFL.setSpeed(valSpeed);
    MotorBL.setSpeed(valSpeed);
    MotorFR.setSpeed(valSpeed / 4);
    MotorBR.setSpeed(valSpeed / 4);

    MotorFL.run(FORWARD);
    MotorBL.run(FORWARD);
    MotorFR.run(FORWARD);
    MotorBR.run(FORWARD);
}

void MoveForwardLeft() {
    MotorFR.setSpeed(valSpeed);
    MotorBR.setSpeed(valSpeed);
    MotorFL.setSpeed(valSpeed / 4);
    MotorBL.setSpeed(valSpeed / 4);

    MotorFL.run(FORWARD);
    MotorBL.run(FORWARD);
    MotorFR.run(FORWARD);
    MotorBR.run(FORWARD);
}

void MoveBackwardRight() {
    MotorFL.setSpeed(valSpeed);
    MotorBL.setSpeed(valSpeed);
    MotorFR.setSpeed(valSpeed / 4);
    MotorBR.setSpeed(valSpeed / 4);

    MotorFL.run(BACKWARD);
    MotorBL.run(BACKWARD);
    MotorFR.run(BACKWARD);
    MotorBR.run(BACKWARD);
}

void MoveBackwardLeft() {
    MotorFR.setSpeed(valSpeed);
    MotorBR.setSpeed(valSpeed);
    MotorFL.setSpeed(valSpeed / 4);
    MotorBL.setSpeed(valSpeed / 4);

    MotorFL.run(BACKWARD);
    MotorBL.run(BACKWARD);
    MotorFR.run(BACKWARD);
    MotorBR.run(BACKWARD);
}

void TurnOnHeadingLights() {
    digitalWrite(headingLed, HIGH);
}

void TurnOffHeadingLights() {
    digitalWrite(headingLed, LOW);
}

void HonkHorn() {
    digitalWrite(buzPin, HIGH);
    delay(100);
    digitalWrite(buzPin, LOW);
}

void Stop() {
    MotorFL.run(RELEASE);
    MotorFR.run(RELEASE);
    MotorBL.run(RELEASE);
    MotorBR.run(RELEASE);
}

void SetSpeed(int val) {
    valSpeed = val;
    MotorFL.setSpeed(val);
    MotorFR.setSpeed(val);
    MotorBL.setSpeed(val);
    MotorBR.setSpeed(val);
}