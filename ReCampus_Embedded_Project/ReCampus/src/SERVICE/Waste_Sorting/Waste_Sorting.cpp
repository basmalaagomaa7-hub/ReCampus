#include <Arduino.h>
#include "Waste_Sorting.h"
#include "../../HAL/Servo/Servo_Driver.h"
#include "../../HAL/IR_Sensor/IR_Sensor_Driver.h"
#include "../Bin_Monitoring/Bin_Monitoring.h"

static int getServoAngle(WasteType wasteType)
{
    switch (wasteType)
    {
        case WASTE_PLASTIC: return SERVO_PLASTIC_ANGLE;
        case WASTE_METAL:   return SERVO_METAL_ANGLE;
        case WASTE_ORGANIC: return SERVO_ORGANIC_ANGLE;
        default:            return SERVO_RETURN_ANGLE;
    }
}

void WasteSorting_Init()
{
    ServoDriver_Init();
    IR_Init();
}

bool WasteSorting_Process(WasteType wasteType)
{
    if (wasteType == WASTE_REJECTED || wasteType == WASTE_UNKNOWN)
    {
        Serial.println("Waste rejected. Returning item.");
        ServoDriver_Return();
        return false;
    }

    if (BinMonitoring_IsFull(wasteType))
    {
        Serial.println("Selected bin is full or its sensor has an error.");
        ServoDriver_Return();
        return false;
    }

    // Make sure the IR beam is clear before starting verification.
    if (IR_IsBlocked())
    {
        Serial.println("IR sensor is already blocked. Check the item position.");
        ServoDriver_Return();
        return false;
    }

    ServoDriver_MoveTo(getServoAngle(wasteType));

    Serial.println("Waiting for item to pass the IR sensor...");
    unsigned long startTime = millis();
    bool itemDetected = false;

    while (millis() - startTime < IR_VERIFY_TIMEOUT_MS)
    {
        if (IR_IsBlocked())
        {
            itemDetected = true;
            break;
        }
        delay(10);
    }

    ServoDriver_Return();

    if (itemDetected)
    {
        Serial.println("Item passage detected. Deposit can be confirmed.");
        // TODO: Send verified deposit event to backend/Firebase.
        // Do not award points here until student ID and backend are integrated.
        return true;
    }

    Serial.println("No item passage detected. Deposit not confirmed.");
    return false;
}
