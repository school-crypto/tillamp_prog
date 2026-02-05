// include libraries and "myfunctions.h" document. 
#include "myfunctions.h"
#include <Servo.h>
#include "Adafruit_VL53L0X.h"

// construct objects
Servo myservo;
Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// declare variables
const int servoPin = 9;
const int del = 100; 
int step = 10;  

void setup() {
  Serial.begin(115200);  // open the serial monitor/serial communications
  myservo.attach(servoPin);  // "attach" the servo to servo pin
  laser_setup();  // sets up the laser range module
}

void loop() {

  for (int servoPos = 0; servoPos <= 180; servoPos += step) {  //sweep the servo 180 degrees in positive direction
    myservo.write(servoPos);
    laser_measure(servoPos);  //mesure and export

    if (measure.RangeMilliMeter < 300) {  // in case the an object/obstacle is close the servo will sweep slower
      step = 1;
    } else {
      step = 15;
      delay(del);
    }
  }

  for (int servoPos = 180; servoPos >= 0; servoPos -= step) {  //same sweep in negative direction
    myservo.write(servoPos);
    laser_measure(servoPos);

    // if (measure.RangeMilliMeter > 50 && measure.RangeMilliMeter < 1000) {
    //   export_r(measure.RangeMilliMeter, servoPos);
    // } else {
    //   export_r(0, servoPos);
    // }

    if (measure.RangeMilliMeter < 300) {  // in case the an object/obstacle is close the servo will sweep slower
      step = 1;
    } else {
      step = 15;
      delay(del);
    }
  }
}
