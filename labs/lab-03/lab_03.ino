///////////////////////////////////////////////////////////////////////////////
// File Name: lab_03.ino
//
// Description: This program measures the capacitance of a parallel plate 
// sensor, which can be used to monitor water level, by timing a 555 timer’s 
// output with a Pi Pico’s ADC. A rising edge detection calculates the period 
// of the oscillating signal, from which the frequency is derived. Using a known 
// resistance, including a digital potentiometer (MCP4131) for adjustable “zoom”, 
// the capacitance is calculated via the RC charging formula. The SPI-controlled 
// potentiometer allows fine-tuning of the measurement range, enabling the 
// system to adapt to different water levels while providing real-time 
// frequency, resistance, and capacitance readings over the serial monitor.
//
// Record of Revisions (Date | Author | Change):  
// 10/23/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <cmath>
#include <SPI.h>

#define ADC_PIN 26 // Pin to read analog input
#define THRESHOLD 35 // ADC threshold corresponding to ~125mV
#define CS_PIN 13 // Chip select for MCP4131

byte CMD_WRITE_WIPER0 = B00000000; // MCP4131 command: write wiper 0

unsigned long lastRise = 0; // Timestamp of last rising edge
float frequency = 0; // Calculated frequency in Hz
float capacitance = 0; // Calculated capacitance in µF
float potInput = 63; // Initial wiper position (mid-range)

// Set MCP4131 wiper position (0–127)
void setPot(uint8_t value) {
    if (value > 127) value = 127; // Clamp to valid range

    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(CS_PIN, LOW); // Select device

    SPI.transfer(CMD_WRITE_WIPER0); // Send command
    SPI.transfer(value); // Send wiper value

    digitalWrite(CS_PIN, HIGH); // Deselect device
    SPI.endTransaction();
}

// Convert wiper value to resistance in ohms
float resistanceCalc(uint8_t value) {
    return 78.125 * (128 - value); // MCP4131 128-step potentiometer
}

void setup() {
    Serial.begin(115200);
    pinMode(ADC_PIN, INPUT);
    Serial.println("MCP4131 Digital Potentiometer Test");

    pinMode(CS_PIN, OUTPUT);
    digitalWrite(CS_PIN, HIGH);

    SPI.begin();
    setPot(potInput); // Initialize to mid-range
}

void loop() {
    int raw = analogRead(ADC_PIN); // Read ADC (0–1023)

    static bool lastHigh = false; // Track previous state
    bool currentHigh = raw > THRESHOLD; // Current high/low state

    // Detect rising edge
    if (currentHigh && !lastHigh) {
        unsigned long now = millis();
        unsigned long period = now - lastRise; // Period in milliseconds
        lastRise = now;

        float resistance = resistanceCalc(potInput);
        Serial.print("Digital Pot Resistance (ohms): ");
        Serial.println(resistance);

        if (period > 0) {
            frequency = 1000.0 / period; // Convert period (ms) to frequency (Hz)
            Serial.print("Frequency (Hz): ");
            Serial.println(frequency);

            // Calculate capacitance in uF using RC timing formula
            // C = 1 / (f * (R_total) * ln(2))
            float rTotal = 10000 + 2 * resistance; // Total resistance in ohms
            capacitance = 1.0 / (frequency * rTotal * 0.693) * 1e6; // Convert to uF

            Serial.print("Capacitance (uF): ");
            Serial.println(capacitance);
        }
    }

    lastHigh = currentHigh; // Save state for next loop
    delay(1);
}
