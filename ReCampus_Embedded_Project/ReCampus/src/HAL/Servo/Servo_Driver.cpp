#include <Arduino.h>
#include <ESP32Servo.h>
#include "Servo_Driver.h"
#include "Servo_Config.h"

static Servo sortingServo;

void ServoDriver_Init()
{
    sortingServo.setPeriodHertz(50);
    sortingServo.attach(SERVO_PIN, SERVO_MIN_PULSE_US, SERVO_MAX_PULSE_US);
    ServoDriver_Return();
}

void ServoDriver_MoveTo(int angle)
{
    angle = constrain(angle, 0, 180);
    sortingServo.write(angle);
    delay(500); // Give the gate time to reach its position.
}

void ServoDriver_Return()
{
    ServoDriver_MoveTo(SERVO_RETURN_ANGLE);
}
