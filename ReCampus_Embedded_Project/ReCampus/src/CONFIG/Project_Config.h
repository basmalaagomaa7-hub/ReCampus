#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

// Main hardware pins
#define SERVO_PIN 13
#define LED_PIN 26
#define IR_SENSOR_PIN 27

// Ultrasonic sensor pins
#define PLASTIC_TRIG_PIN 5
#define PLASTIC_ECHO_PIN 18

#define METAL_TRIG_PIN 19
#define METAL_ECHO_PIN 21

#define ORGANIC_TRIG_PIN 22
#define ORGANIC_ECHO_PIN 23

// Bin settings
#define BIN_HEIGHT_CM 30.0
#define BIN_FULL_LEVEL_PERCENT 80.0

// Servo positions - adjust after testing the real mechanism
#define SERVO_RETURN_ANGLE 0
#define SERVO_PLASTIC_ANGLE 60
#define SERVO_METAL_ANGLE 120
#define SERVO_ORGANIC_ANGLE 180

// Timing
#define IR_VERIFY_TIMEOUT_MS 5000UL
#define FILL_CHECK_INTERVAL_MS 5000UL

// Change this to HIGH if your IR module outputs HIGH when blocked.
#define IR_BLOCKED_STATE LOW

enum WasteType
{
    WASTE_PLASTIC,
    WASTE_METAL,
    WASTE_ORGANIC,
    WASTE_REJECTED,
    WASTE_UNKNOWN
};

#endif
