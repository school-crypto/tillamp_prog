#ifndef MYFUNCTIONS_H
#define MYFUNCTIONS_H

#include <Servo.h>
#include "Adafruit_VL53L0X.h"

// External objects
extern VL53L0X_RangingMeasurementData_t measure;
extern Servo myservo;
extern Adafruit_VL53L0X lox;
extern const int servoPin;

// Functions
void laser_setup();
void laser_measure(int servoPos);
void export_r(int distance_mm, int angle_deg);

#endif
