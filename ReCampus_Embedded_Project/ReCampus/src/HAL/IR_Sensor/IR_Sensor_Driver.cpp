#include <Arduino.h>
#include "IR_Sensor_Driver.h"
#include "IR_Sensor_Config.h"

void IR_Init()
{
    pinMode(IR_SENSOR_PIN, INPUT_PULLUP);
}

bool IR_IsBlocked()
{
    return digitalRead(IR_SENSOR_PIN) == IR_BLOCKED_STATE;
}
