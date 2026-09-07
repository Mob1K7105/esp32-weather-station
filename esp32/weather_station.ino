/*
 * This ESP32 code is created by esp32io.com
 *
 * This ESP32 code is released in the public domain
 *
 * For more detail (instruction and wiring diagram), visit https://esp32io.com/tutorials/esp32-dht22
 */

#include <DHT.h>
#include <thread>
#include <chrono>
#define DHT22_PIN  21 // ESP32 pin GPIO21 connected to DHT22 sensor
#define LED1 15

DHT dht22(DHT22_PIN, DHT22);

void setup() {
  pinMode(LED1, OUTPUT);
  Serial.begin(115200);
  dht22.begin(); // initialize the DHT22 sensor
}

void loop() {
  // read humidity
  float humi  = dht22.readHumidity();
  // read temperature in Celsius
  float tempC = dht22.readTemperature();
  // read temperature in Fahrenheit
  float tempF = dht22.readTemperature(true);

  // check whether the reading is successful or not
  if ( isnan(tempC) || isnan(tempF) || isnan(humi)) {
    Serial.println("Failed to read from DHT22 sensor!");
  } else {
    digitalWrite(LED1, HIGH);
    Serial.println("");
    Serial.print(humi);
    Serial.print(" ");
    Serial.print(tempC);  
    Serial.print(" ");
    Serial.print(tempF);
    Serial.print(" ");
    Serial.print(millis());
    digitalWrite(LED1, LOW);
  }
  
  // wait a 2 seconds between readings
  delay(1000);

  
}
