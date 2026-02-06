#include <Arduino.h>
#include "DHT.h"

#define DHT_PIN   5
#define DHT_TYPE  DHT11

DHT dht(DHT_PIN, DHT_TYPE);

float tempC = 0;
float humi  = 0;
float heatI = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("DHT11 monitoring started...");
}

void loop() {
  humi  = dht.readHumidity();
  tempC = dht.readTemperature();
  heatI = dht.computeHeatIndex(tempC, humi, false);

  if (isnan(tempC) || isnan(humi)) {
    Serial.println("Cannot read data from DHT11!");
  } else {
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.println(" C");

    Serial.print("Humidity   : ");
    Serial.print(humi);
    Serial.println(" %");

    Serial.print("Heat Index : ");
    Serial.print(heatI);
    Serial.println(" C");

   
    if (tempC < 25) {
      Serial.println("Status     : Cool weather");
    } else if (tempC < 32) {
      Serial.println("Status     : Comfortable");
    } else {
      Serial.println("Status     : Hot condition");
    }

    Serial.println("--------------------------");
  }

  delay(2000);
}
