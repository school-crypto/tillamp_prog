#include "myfunctions.h"
#include <Arduino.h>

VL53L0X_RangingMeasurementData_t measure;

/*
* This function sets up the laser range module to make it ready for use
* Parameters: Void
* Returns: Void
*/

void laser_setup() {
  while (!Serial) { delay(1); }

  Serial.println("Adafruit VL53L0X test");
  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    while (1);
  }
  Serial.println(F("VL53L0X API Simple Ranging example\n\n")); 
}

/*
* This funtion measures the range with the laser range module and exports it via the com port the arduino is connected to. Allow you to export distance and angle from only the servoposition.
* Parameters: The position of the servo
* Returns: Void
*/

void laser_measure(int servoPos) {
  lox.rangingTest(&measure, false);

  if (measure.RangeStatus != 4 && measure.RangeMilliMeter > 50 && measure.RangeMilliMeter < 1000) {
    export_r(measure.RangeMilliMeter, servoPos);
  } else {
    export_r(0, servoPos)
  }
}

void export_r(int distance_mm, int angle_deg) {
  Serial.print(distance_mm);
  Serial.print(",");
  Serial.println(angle_deg);
}
