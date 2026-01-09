///////////////////////////////////////////////////////////////////////////////
// File Name: final_project_01.ino
//
// Description: This program implements a combined water level measurement 
// system using two sensors: a raw capacitive sensor and a prepackaged analog 
// sensor. The capacitive sensor uses a 555-timer-based setup, where rising 
// edges are measured with an interrupt to calculate the oscillation period, 
// frequency, and capacitance, which is then converted to water height. The 
// prepackaged sensor is powered only during readings, and its analog voltage 
// is converted to height via a lookup table and calibration function. A Kalman 
// filter smooths the prepackaged sensor data, while a complementary filter 
// fuses the raw capacitive measurement and the prepackaged sensor, weighting 
// each reading to improve accuracy and reduce noise. The system outputs the 
// raw, prepackaged, and combined water levels over the serial monitor in real 
// time, demonstrating sensor fusion and real-time filtering techniques.
//
// Record of Revisions (Date | Author | Change):  
// 11/30/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#define freqPin 2  // Frequency input
const int sensorPowerPin = 5; // Digital pin (On/Off)
const int sensorAnalogPin = 3; // Analog pin

// Timing Variables
volatile unsigned long lastEdge = 0;
volatile unsigned long period = 0;
volatile bool newPeriod = false;

// Initialize Prepackaged Sensor Variables
int lastPrePackRead = 0;
float lastPrePackVoltage = 0.0;

// Initialize Kalman Filter Params
float kalmanX = 0.0;
float kalmanP = 1.0;
float kalmanQ = 0.1;
float kalmanR = 0.01;
bool kalmanInitialized = false;

// Complementary Filter Weights
const float weightRaw = 0.75;
const float weightPrePack = 0.25;

// Initialize Calibration Variables
const float rawOffset = 0.075;      
const float expA = 0.145;             
const float expB = 3.1;          

// Measure Raw Sensor Rising Edge
void IRAM_ATTR risingEdge() {
  unsigned long now = micros();
  if (lastEdge != 0) {
    period = now - lastEdge;
    newPeriod = true;
  }
  lastEdge = now;
}

// Read Capacitance
double readCapacitanceRaw() {
  if (newPeriod) {
    noInterrupts();
    unsigned long p = period;
    newPeriod = false;
    interrupts();
    
    double freq = 1e6 / (double)p;
    double capacitance = 1.0 / (freq * (82000.0 + 2.0 * 680000.0) * 0.693) * 1e9;
    return capacitance;
  }
  return -1.0;
}

// Convert Capacitance to Water Level with Correction Factor
double readHeightRaw() {
  double cap = readCapacitanceRaw();
  if (cap < 0) return -1.0;
  return (cap) + rawOffset;
}

// Prepackaged Transfer Function
float prePackTF(float V) {
  const float voltages[] = {0.0, 1.3, 1.53, 1.62, 1.69, 1.74, 1.77};
  const float heights[]  = {0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0};
  const int n = 7;

  if (V <= voltages[0]) return heights[0];
  if (V >= voltages[n-1]) return heights[n-1];

  for (int i = 0; i < n-1; i++) {
    if (V >= voltages[i] && V <= voltages[i+1]) {
      float fraction = (V - voltages[i]) / (voltages[i+1] - voltages[i]);
      return heights[i] + fraction * (heights[i+1] - heights[i]);
    }
  }
  return 0.0;
}

// Prepackaged Sensor Calibration Function
float calibrateHeightPrePack(float inches) {
  if (inches <= 0.0) return 0.0;
  return expA * (exp(expB * inches) - 1.0);
}

// Read Prepackaged Sensor
void updatePrePackSensor() {
  digitalWrite(sensorPowerPin, HIGH);
  delay(10);
  
  noInterrupts();
  lastPrePackRead = analogRead(sensorAnalogPin);
  interrupts();
  
  digitalWrite(sensorPowerPin, LOW);
  
  lastPrePackVoltage = lastPrePackRead * (3.3 / 4095.0);
}

// Kalman Filter (Prepackaged Sensor)
float kalmanUpdate(float measurement) {
  if (!kalmanInitialized) {
    kalmanX = measurement;
    kalmanInitialized = true;
    return kalmanX;
  }
  
  kalmanP = kalmanP + kalmanQ;
  
  float k = kalmanP / (kalmanP + kalmanR);
  kalmanX = kalmanX + k * (measurement - kalmanX);
  kalmanP = (1.0 - k) * kalmanP;
  
  return kalmanX;
}

// Read Prepackaged
float readHeightPrePack() {
  updatePrePackSensor();
  float cmHeight = prePackTF(lastPrePackVoltage); 
  float inHeight = cmHeight / 2.54;                   
  float calibrated = calibrateHeightPrePack(inHeight);    
  return kalmanUpdate(calibrated);
}

// Setup Function
void setup() {
  Serial.begin(115200);
  
  pinMode(freqPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(freqPin), risingEdge, RISING);
  
  pinMode(sensorPowerPin, OUTPUT);
  digitalWrite(sensorPowerPin, LOW);
  
  Serial.println("Combined Sensor System Initialized");
}

// Main Loop
void loop() {
  // Read Sensors
  double heightRawSensor = readHeightRaw();
  float heightPrePackSensor = readHeightPrePack();
  
  // Complimentary Filter
  float combined;
  if (heightRawSensor < 0) {
    combined = heightPrePackSensor;
  } else {
    combined = (weightRaw * (float)heightRawSensor) + (weightPrePack * heightPrePackSensor);
  }
  
  // Display
  if (heightRawSensor >= 0) {
    Serial.print("Raw Water Level (in): ");
    Serial.println(heightRawSensor, 3);
  }
  
  Serial.print("Prepackaged Water Level (in): ");
  Serial.println(heightPrePackSensor, 3);
  
  Serial.print("Combined Water Level (in): ");
  Serial.println(combined, 3);
  
  Serial.println("--------------------");
  delay(1000);
}