#include <Arduino.h>
#include "App.h"
#include "../CONFIG/Project_Config.h"
#include "../HAL/LED/LED_Driver.h"
#include "../SERVICE/Bin_Monitoring/Bin_Monitoring.h"
#include "../SERVICE/Waste_Sorting/Waste_Sorting.h"

static unsigned long lastFillCheck = 0;

static WasteType getTestWasteType(char command)
{
    switch (command)
    {
        case 'P': case 'p': return WASTE_PLASTIC;
        case 'M': case 'm': return WASTE_METAL;
        case 'O': case 'o': return WASTE_ORGANIC;
        case 'X': case 'x': return WASTE_REJECTED;
        default: return WASTE_UNKNOWN;
    }
}

void App_Init()
{
    Serial.begin(115200);

    LED_Init();
    BinMonitoring_Init();
    WasteSorting_Init();

    Serial.println();
    Serial.println("ReCampus embedded system is ready.");
    Serial.println("Temporary test commands:");
    Serial.println("P = Plastic, M = Metal, O = Organic, X = Reject");
}

void App_Run()
{
    // Temporary commands stand in for the future AI classification result.
    if (Serial.available() > 0)
    {
        char command = Serial.read();
        WasteType wasteType = getTestWasteType(command);

        if (wasteType != WASTE_UNKNOWN)
        {
            LED_TurnOn(); // Chamber light; camera capture will be integrated later.
            WasteSorting_Process(wasteType);
            LED_TurnOff();
        }
    }

    if (millis() - lastFillCheck >= FILL_CHECK_INTERVAL_MS)
    {
        lastFillCheck = millis();
        BinMonitoring_CheckAll();
    }
}
