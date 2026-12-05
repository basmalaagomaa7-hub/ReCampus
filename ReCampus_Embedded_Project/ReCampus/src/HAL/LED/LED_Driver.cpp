#include <Arduino.h>
#include "LED_Driver.h"
#include "LED_Config.h"

void LED_Init()
{
    pinMode(LED_PIN, OUTPUT);
    LED_TurnOff();
}

void LED_TurnOn()
{
    digitalWrite(LED_PIN, HIGH);
}

void LED_TurnOff()
{
    digitalWrite(LED_PIN, LOW);
}
