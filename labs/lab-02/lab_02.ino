///////////////////////////////////////////////////////////////////////////////
// File Name: lab_02.ino
//
// Description: This program demonstrates multi-sensor data acquisition using 
// a Pi Pico with an analog MUX, allowing selection between an LDR and a 
// current-driven potentiometer. The potentiometer readings are smoothed with 
// a Kalman filter to mitigate noise, while the LDR is simply categorized into 
// light levels. A thermistor is read via an analog input, with bias and gain 
// corrections applied, and temperature is calculated using a Steinhart-Hart like 
// formula with additional calibration. A force-sensitive resistor (FSR) is 
// measured using a capacitor ramp method, where the charge time is mapped to an 
// 8-bit value to quantify applied pressure. Together, these techniques showcase 
// robust sensor interfacing, filtering, and calibration in a compact 
// embedded system.
//
// Record of Revisions (Date | Author | Change):  
// 09/25/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <cmath> // Needed for log() and pow()

const int muxPin = A0;     // Analog input for LDR or Pot
const int tempPin = A1;    // Analog input for thermistor

const int fsrPin = 2;      // FSR input pin
const int dischargePin = 3; // Pin to discharge FSR capacitor

const int bits = 8;         // ADC resolution for mapping
const int maxADC = (1 << bits) - 1; // Max ADC value (255 for 8-bit)

const unsigned long rampTime = 5200UL; // Max ramp duration in microseconds

int muxOption = 1;  // 1 = LDR, 0 = Potentiometer

float bias = 2.0;  // Thermistor voltage bias
float gain = 2.7;  // Thermistor voltage gain

double x = 0;    // Kalman filter estimate
double P = 1;    // Estimate covariance
double Q = 0.2;  // Process noise covariance
double R = 1.5;  // Measurement noise covariance

void setup() {
  pinMode(fsrPin, INPUT);       // Set FSR pin as input
  pinMode(dischargePin, INPUT); // Discharge pin as input initially
  Serial.begin(115200);         // Start serial communication
}

// Discharge the FSR capacitor before measurement
void dischargeRamp() {
  pinMode(dischargePin, OUTPUT);
  digitalWrite(dischargePin, LOW);  // Pull low to discharge
  delayMicroseconds(100);           // Short delay to fully discharge
  pinMode(dischargePin, INPUT);     // Return pin to input
}

// Read FSR using timing of capacitor charge
int readRampADC() {
  dischargeRamp();                  // Discharge capacitor first
  unsigned long startTime = micros();

  while (digitalRead(fsrPin) == LOW) { // Wait until capacitor charges
    if ((micros() - startTime) > rampTime) break; // Cap duration
  }

  unsigned long duration = micros() - startTime;
  if (duration > rampTime) duration = rampTime;  // Clamp to max

  // Map time to 8-bit ADC value
  int adcValue = map((long)duration, 0L, (long)rampTime, 0, maxADC);
  return adcValue;
}

// Convert ADC reading to angle (0-300°)
int adcToAngle(int adcValue) {
  return (adcValue * 300) / 240; 
}

// Kalman filter to smooth potentiometer readings
int kalmanUpdate(int measurement) {
  P = P + Q;                     // Prediction step
  double K = P / (P + R);        // Compute Kalman gain
  x = x + K * (measurement - x); // Update estimate
  P = (1 - K) * P;               // Update covariance
  return (int)(x + 0.5);         // Return filtered value
}

// Convert voltage reading from thermistor to temperature in °F
float toTemp(float voltage) {
  float voltageBiased = voltage - bias;            // Remove bias
  float voltDiff = voltageBiased / gain;           // Apply gain correction

  // Convert voltage to resistance (approximate)
  float rp = (170 * (voltDiff / 3.3 + 0.5)) / (0.5 - voltDiff / 3.3);
  float rs = (rp * 300) / (300 - rp);

  // Steinhart-Hart formula to get temperature in Kelvin
  float tempK = 3636 / log(rs / (1000 * exp(-3636 / 298.15)));

  float tempF = (tempK - 273.15) * 9 / 5 + 32;    // Convert to °F
  int calibratedTempF = 2.5 * pow((tempF - 15), 0.86); // Apply calibration
  return calibratedTempF;
}

void loop() {
  // Read LDR or Potentiometer via MUX
  if (muxOption == 1) {
    Serial.print("LDR: ");
    digitalWrite(16, LOW); 
    digitalWrite(17, HIGH);   
    int ldrValue = analogRead(muxPin);

    if (ldrValue < 210) {
      Serial.println("Low Light"); 
    } else if (ldrValue < 240) {
      Serial.println("Ambient Light");
    } else {
      Serial.println("Bright Light");
    }

  } else {
    Serial.print("Potentiometer: ");
    digitalWrite(16, HIGH); 
    digitalWrite(17, LOW);  
    int potValue = analogRead(muxPin);
    int angle = adcToAngle(potValue);
    int filteredAngle = kalmanUpdate(angle);
    Serial.print(filteredAngle);
    Serial.println("°");
  }
  
  // Read thermistor
  int adcValue = analogRead(tempPin);
  float voltage = adcValue * 3.3 / 1023;
  int readTemp = toTemp(voltage);
  Serial.print("Thermistor: ");
  Serial.print(readTemp);
  Serial.println(" °F");

  // Read FSR via ramp method
  int fsrValue = readRampADC();
  if (fsrValue < 10) {
    Serial.println("FSR: Heavy Pressure"); 
  } else if (fsrValue < 200) {
    Serial.println("FSR: Light Pressure");
  } else {
    Serial.println("FSR: No Pressure");
  }

  delay(1000); // Wait 1 second before next loop
}
