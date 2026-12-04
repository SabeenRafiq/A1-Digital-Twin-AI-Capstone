// SYSC 4907 - MQ2 Gas Sensor
// Reference: header file https://github.com/labay11/MQ-2-sensor-library/blob/master/src/MQ2.h 


//Include MQ2 Library
#include <MQ2.h>
#define GPIO_PIN

//Create instance of mq2 object
MQ2 mq2_sensor(GPIO_PIN);

void setup() {
  //Initialize Serial Terminal Output 
  Serial.begin(115200);

  //Initialize & Calibrate Sensor
  mq2_sensor.begin();

  //Initialize Variables
  float lpg_reading = 0;
  float co_reading = 0;
  float smoke_reading = 0;
}

void loop() {
  //Reset values to 0
  lpg_reading = 0;
  co_reading = 0;
  smoke_reading = 0;

  //Read Values from Sensor
  lpg_reading = mq2_sensor.readLPG();
  co_reading = mq2_sensor.readCO();
  smoke_reading = mq2_sensor.readSmoke();

  //Output results to terminal
  Serial.printf("LPG: %.2f, CO: %.2f, Smoke: %.2f \n", lpg_reading, co_reading, smoke_reading);

  //temp delay
  delay(1000);
}
