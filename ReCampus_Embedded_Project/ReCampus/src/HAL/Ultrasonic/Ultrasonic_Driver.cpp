#include <Arduino.h>
#include "Ultrasonic_Driver.h"
#include "Ultrasonic_Config.h"

void Ultrasonic_Init()
{
    pinMode(PLASTIC_TRIG_PIN, OUTPUT);
    pinMode(PLASTIC_ECHO_PIN, INPUT);

    pinMode(METAL_TRIG_PIN, OUTPUT);
    pinMode(METAL_ECHO_PIN, INPUT);

    pinMode(ORGANIC_TRIG_PIN, OUTPUT);
    pinMode(ORGANIC_ECHO_PIN, INPUT);

    digitalWrite(PLASTIC_TRIG_PIN, LOW);
    digitalWrite(METAL_TRIG_PIN, LOW);
    digitalWrite(ORGANIC_TRIG_PIN, LOW);
}

float Ultrasonic_ReadDistance(int trigPin, int echoPin)
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);

    if (duration == 0)
        return -1.0; // No valid echo was received.

    return (duration * 0.0343) / 2.0;
}
