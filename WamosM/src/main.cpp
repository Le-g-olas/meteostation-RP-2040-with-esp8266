#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>

// --------- BME280 ----------
Adafruit_BME280 bme; // I2C
// --------- BH1750 ----------
BH1750 lightMeter;

void setup() {
  Serial.begin(9600); // UART до RP2040
  Wire.begin(D2, D1); // SDA=D2, SCL=D1

  // Init BME280
  if (!bme.begin(0x76)) { // 0x76 якщо SDO на GND
    Serial.println("BME280 not found!");
    while (1);
  }

  // Init BH1750
  if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23)) { // 0x23 якщо ADDR на GND
    Serial.println("BH1750 not found!");
    while (1);
  }

  Serial.println("Sensors initialized");
}

void loop() {
  float temp = bme.readTemperature();        // °C
  float hum = bme.readHumidity();            // %
  float pres = bme.readPressure() / 100.0F;  // hPa
  float light = lightMeter.readLightLevel(); // lux

  // Відправляємо як CSV (одним рядком)
  Serial.print(temp); Serial.print(",");
  Serial.print(hum); Serial.print(",");
  Serial.print(pres); Serial.print(",");
  Serial.println(light);

  delay(2000); // 2 sec
}

