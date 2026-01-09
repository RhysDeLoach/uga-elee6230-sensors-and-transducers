///////////////////////////////////////////////////////////////////////////////
// File Name: lab_01e.ino
//
// Description: This program reads a hall effect sensor and uses hysteresis to 
// control a digital output, demonstrating robust thresholding and state 
// management for noisy signals.
//
// Record of Revisions (Date | Author | Change):  
// 09/04/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

const int sensorPin = A0; // read pin
const int outputPin = 13; // digital output pin (LED)

// Define hysteresis thresholds
const int CLOSE_THRESHOLD = 400; // "close" - magnet detected
const int FAR_THRESHOLD   = 450; // "far" - magnet gone

// State variable to hold the current output
bool magnetClose = false;

void setup() {
  pinMode(outputPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int sensorValue = analogRead(sensorPin);

  // Hysteresis logic
  if (sensorValue < CLOSE_THRESHOLD) {
    magnetClose = true; // magnet is close
  } else if (sensorValue > FAR_THRESHOLD) {
    magnetClose = false; // magnet is far
  }

  // Output the result
  digitalWrite(outputPin, magnetClose ? HIGH : LOW);

  // Debug print
  Serial.print("Sensor: ");
  Serial.print(sensorValue);
  Serial.print(" | State: ");
  Serial.println(magnetClose ? "CLOSE" : "FAR");

  delay(500); // Small delay to avoid flooding serial
}