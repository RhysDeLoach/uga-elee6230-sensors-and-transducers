///////////////////////////////////////////////////////////////////////////////
// File Name: lab_01a.ino
//
// Description: This program samples an analog sine wave input on a Raspberry 
// Pi Pico at multiple sampling rates to demonstrate the effect of under and 
// over-sampling relative to the signal’s fundamental frequency. The voltage 
// is printed to the Serial Plotter to visualize aliasing and the Nyquist
// criterion.
//
// Record of Revisions (Date | Author | Change):  
// 09/04/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

const float f_signal = 2; // fundamental frequency in Hz
float samplingRatios[] = {10, 2.2, 2, 1.8, 1, 0.5, 0.1};
int ratioIndex = 0;

unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  unsigned long now = micros();
  float f_sample = f_signal * samplingRatios[ratioIndex];
  unsigned long samplePeriod = 1000000.0 / f_sample;

  if (now - lastSampleTime >= samplePeriod) {
    lastSampleTime = now;

    int value = analogRead(36); // read pin
    float voltage = (float)value / 4095 * 3.3;

    Serial.println(voltage, 3); // Plot in Serial Plotter
  }
}