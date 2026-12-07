// SYSC 4907 - DHT11 Temperature & Humidity
// Reference: https://docs.arduino.cc/libraries/dht11/ and header file https://github.com/dhrubasaha08/DHT11/blob/main/src/DHT11.h 


//Include DHT11 Library
#include <DHT11.h>
#define GPIO_PIN 33

//Create instance of dht object
DHT11 dht11_sensor(GPIO_PIN);

//Initialize Variables
int temperature = 0;
int humidity = 0;

int output = 0;

void setup() {
  //Initialize Serial Terminal Output 
  Serial.begin(115200);

  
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
    Serial.printf("Temperature: %d, Humidity: %d \n", temperature, humidity);
    
  }
  else{
    Serial.println("Error Occured");
    Serial.println(DHT11::getErrorString(output));
  }
  
  //temp delay
  delay(1000);
}
