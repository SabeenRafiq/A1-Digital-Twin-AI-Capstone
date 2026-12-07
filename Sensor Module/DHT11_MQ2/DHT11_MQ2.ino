// SYSC 4907 - DHT11 Temperature & Humidity - MQ2 Gas Sensor
// Reference: https://docs.arduino.cc/libraries/dht11/ and header file https://github.com/dhrubasaha08/DHT11/blob/main/src/DHT11.h 
// Reference: header file https://github.com/labay11/MQ-2-sensor-library/blob/master/src/MQ2.h 


//Include DHT11 Library
#include <DHT11.h>
#define GPIO_PIN_DHT11 33


//Include MQ2 Library
#include <MQ2.h>
#define GPIO_PIN_MQ2 32

//Create instance of dht object
DHT11 dht11_sensor(GPIO_PIN_DHT11);

//Create instance of mq2 object
MQ2 mq2_sensor(GPIO_PIN_MQ2);

//Initialize Variables DHT11
int temperature = 0;
int humidity = 0;
int output = 0;

//Initialize Variables MQ2
float lpg_reading = 0;
float co_reading = 0;
float smoke_reading = 0;

void setup() {
  //Initialize Serial Terminal Output 
  Serial.begin(115200);
  //Initialize & Calibrate Sensor
  mq2_sensor.begin();  
  
}

void loop() {
  //Reset values to 0
  temperature = 0;
  humidity = 0;

  //Read Values from Sensor
  //If output is true then reading is succesful, else an error occured
  output = dht11_sensor.readTemperatureHumidity(temperature, humidity);

  //Check if an error occured
  if (output == 0){
    //Output results to terminal
    Serial.printf("DHT11: Temperature: %d, Humidity: %d \n", temperature, humidity);
    
  }
  else{
    Serial.print("DHT11: Error Occured");
    Serial.println(DHT11::getErrorString(output));
  }

  //Reset values to 0
  lpg_reading = 0;
  co_reading = 0;
  smoke_reading = 0;

  //Read Values from Sensor
  lpg_reading = mq2_sensor.readLPG();
  co_reading = mq2_sensor.readCO();
  smoke_reading = mq2_sensor.readSmoke();

  int rawValue = analogRead(GPIO_PIN_MQ2);
  float voltage = rawValue * (5.0 / 1023.0);
  //Output results to terminal
  Serial.printf("MQ2: LPG: %.2f, CO: %.2f, Smoke: %.2f \n", lpg_reading, co_reading, smoke_reading);

  //temp delay
  delay(1000);
}
