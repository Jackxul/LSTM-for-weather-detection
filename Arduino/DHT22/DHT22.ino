#include "DHT.h"
#include <Wire.h>
#include <BH1750.h>
#define DHTPIN 2     
#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321
const int capteur_D = 4;
const int capteur_A = A0;
BH1750 lightMeter;
int val_analogique;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println(F("DHTxx test!"));
  pinMode(capteur_D, INPUT);
  pinMode(capteur_A, INPUT);
  Serial.begin(9600);
  dht.begin();
  Wire.begin();
  lightMeter.begin();
}
void loop() {
  delay(2000);
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  float sensorValue;
  float sensorVoltage;
  sensorValue = analogRead(A1);
  sensorVoltage = sensorValue/1024*5.0;
  float lux = lightMeter.readLightLevel();

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("Celsius "));
  Serial.print("\n");
  Serial.print("Weather Status : ");
  if(digitalRead(capteur_D) == LOW) 
  {
    Serial.println("Raining"); 
    delay(5); 
  }
  else
  {
    Serial.println("Sunny");
    delay(5); 
  }
  Serial.print("LightVolt : ");
  Serial.print(sensorValue);
  Serial.print("   SensorVolt : ");
  Serial.print(sensorVoltage);
  
  Serial.print("   Light: ");
  Serial.print(lux);
  Serial.println(" lx");
  Serial.println("========================================================");
}