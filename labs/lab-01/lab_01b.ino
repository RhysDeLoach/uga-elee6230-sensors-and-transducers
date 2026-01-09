///////////////////////////////////////////////////////////////////////////////
// File Name: lab_01b.ino
//
// Description: This program reads temperature and pressure from a BMP280 
// sensor via I2C on a Raspberry Pi Pico and prints the values to the Serial 
// Monitor every 2 seconds, demonstrating basic sensor interfacing and data 
// acquisition.
//
// Record of Revisions (Date | Author | Change):  
// 09/04/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <Wire.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp; // I2C

void setup() {
  Serial.begin(115200);
  if (!bmp.begin(0x77)) { // BMP280 I2C address
    Serial.println("Could not find a valid BMP280 sensor!");
    while (1);
  }
}

void loop() {
  float temp = bmp.readTemperature(); // °C
  float pres = bmp.readPressure(); // Pa
  Serial.print("Temp: "); Serial.print(temp); Serial.print(" °C\t");
  Serial.print("Pressure: "); Serial.print(pres); Serial.println(" Pa");
  delay(2000);
}