#ifndef ULTRASONIC_DRIVER_H
#define ULTRASONIC_DRIVER_H

void Ultrasonic_Init();
float Ultrasonic_ReadDistance(int trigPin, int echoPin);

#endif
