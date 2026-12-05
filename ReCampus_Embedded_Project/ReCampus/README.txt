ReCampus - ESP32 Embedded Firmware

PROJECT STRUCTURE
- ReCampus.ino: Arduino entry point.
- src/HAL: Hardware drivers (Servo, Ultrasonic, IR, LED).
- src/SERVICE: Bin monitoring and waste sorting logic.
- src/APP: Main application sequence.
- src/CONFIG: Shared pin and project settings.

REQUIREMENTS
1. ESP32 board package installed in Arduino IDE.
2. Select an ESP32 board compatible with your DevKit (ESP32 Dev Module is a common choice).
3. Install the ESP32Servo library from Library Manager.
4. Open ReCampus.ino from the ReCampus folder.

TEMPORARY TEST
Open Serial Monitor at 115200 baud:
P = Plastic
M = Metal
O = Organic
X = Reject

These commands temporarily replace the AI classification result. They are for hardware testing only.

IMPORTANT HARDWARE NOTES
- MG996R servo needs a separate regulated 5-6V supply. Connect supply GND to ESP32 GND.
- Do not power the servo from the ESP32 3.3V pin.
- HC-SR04 ECHO outputs 5V. Use a voltage divider on each ECHO line before connecting it to an ESP32 GPIO.
- GPIO26 is a control signal only. Drive a physical LED strip through a suitable MOSFET/driver and external supply.
- Servo angles are initial assumptions. Calibrate them with the real sorting mechanism.
- IR_BLOCKED_STATE may need to be changed depending on your IR module's output.
- BIN_HEIGHT_CM must match the actual inside height of each bin.

NOT YET INTEGRATED
- RFID student-card reader: waiting for confirmed card frequency and reader model.
- ESP32-CAM image capture and Wi-Fi communication.
- YOLO11 classification server/API.
- Firebase/backend event communication and reward points.

The current firmware is a modular hardware-control foundation, not the complete final system.
Before awarding points, the backend must validate the student ID and a verified deposit event.
