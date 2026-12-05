#include <Arduino.h>
#include "Bin_Monitoring.h"
#include "../../HAL/Ultrasonic/Ultrasonic_Driver.h"

static void getSensorPins(WasteType wasteType, int &trigPin, int &echoPin)
{
    switch (wasteType)
    {
        case WASTE_PLASTIC:
            trigPin = PLASTIC_TRIG_PIN;
            echoPin = PLASTIC_ECHO_PIN;
            break;

        case WASTE_METAL:
            trigPin = METAL_TRIG_PIN;
            echoPin = METAL_ECHO_PIN;
            break;

        case WASTE_ORGANIC:
            trigPin = ORGANIC_TRIG_PIN;
            echoPin = ORGANIC_ECHO_PIN;
            break;

        default:
            trigPin = -1;
            echoPin = -1;
            break;
    }
}

void BinMonitoring_Init()
{
    Ultrasonic_Init();
}

float BinMonitoring_GetFillLevel(WasteType wasteType)
{
    int trigPin, echoPin;
    getSensorPins(wasteType, trigPin, echoPin);

    if (trigPin < 0)
        return -1.0;

    float distance = Ultrasonic_ReadDistance(trigPin, echoPin);

    // An invalid reading is handled as full to avoid accepting more waste.
    if (distance < 0 || distance > BIN_HEIGHT_CM)
        return -1.0;

    float fillLevel = ((BIN_HEIGHT_CM - distance) / BIN_HEIGHT_CM) * 100.0;
    return constrain(fillLevel, 0.0, 100.0);
}

bool BinMonitoring_IsFull(WasteType wasteType)
{
    float fillLevel = BinMonitoring_GetFillLevel(wasteType);

    if (fillLevel < 0)
        return true;

    Serial.print("Bin fill level: ");
    Serial.print(fillLevel);
    Serial.println("%");

    return fillLevel >= BIN_FULL_LEVEL_PERCENT;
}

void BinMonitoring_CheckAll()
{
    const WasteType bins[] = {WASTE_PLASTIC, WASTE_METAL, WASTE_ORGANIC};
    const char *names[] = {"Plastic", "Metal", "Organic"};

    for (int i = 0; i < 3; i++)
    {
        float level = BinMonitoring_GetFillLevel(bins[i]);

        Serial.print(names[i]);
        Serial.print(" bin: ");

        if (level < 0)
            Serial.println("Sensor reading error");
        else
        {
            Serial.print(level);
            Serial.println("% full");
        }
    }
}
