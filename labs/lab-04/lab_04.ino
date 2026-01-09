///////////////////////////////////////////////////////////////////////////////
// File Name: lab_04.ino
//
// Description: This program demonstrates SPI communication between a Raspberry 
// Pi acting as a master and an ESP32-C3 as a slave. The ESP32 reads a 
// potentiometer via its ADC, scales the value, and preloads it into a two-byte 
// SPI send buffer. When the master triggers a transfer, the slave sends the 
// potentiometer value while simultaneously receiving a two-byte command. If 
// the master sends a nonzero value, the ESP32 maps it to a servo angle (0–180°) 
// and moves the attached servo, allowing real-time remote control. This setup 
// showcases bidirectional SPI communication, ADC reading, and actuator control 
// in a master-slave architecture.
//
// Record of Revisions (Date | Author | Change):  
// 11/05/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include "driver/spi_slave.h"
#include <ESP32Servo.h>

Servo myServo;

const int potPin = 0; // ADC pin connected to potentiometer
const int servoPin = 8; // GPIO pin connected to servo signal

// SPI pins
#define PIN_NUM_MISO 5
#define PIN_NUM_MOSI 6
#define PIN_NUM_CLK  4
#define PIN_NUM_CS   7

// Buffers for SPI communication (2 bytes each)
WORD_ALIGNED_ATTR uint8_t sendbuf[2] = {0}; // Data to send to SPI master
WORD_ALIGNED_ATTR uint8_t recvbuf[2] = {0}; // Data received from SPI master

void setup() {
    Serial.begin(115200);
    delay(1500);
    Serial.println("=== ESP32-C3 SPI Slave Ready ===");

    myServo.attach(servoPin); // Attach servo to control pin

    // Configure SPI pins
    pinMode(PIN_NUM_CS, INPUT_PULLUP); // CS input
    pinMode(PIN_NUM_CLK, INPUT_PULLDOWN); // Clock input
    pinMode(PIN_NUM_MOSI, INPUT_PULLDOWN);  // MOSI input

    // SPI bus configuration
    spi_bus_config_t buscfg = {
        .mosi_io_num = PIN_NUM_MOSI,
        .miso_io_num = PIN_NUM_MISO,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 2
    };

    // SPI slave interface configuration
    spi_slave_interface_config_t slvcfg = {
        .spics_io_num = PIN_NUM_CS,
        .flags = 0,
        .queue_size = 1,
        .mode = 0,
        .post_setup_cb = NULL,
        .post_trans_cb = NULL
    };

    // Initialize SPI slave
    esp_err_t ret = spi_slave_initialize(SPI2_HOST, &buscfg, &slvcfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        Serial.print("SPI Slave Init Failed: ");
        Serial.println(ret);
        while (1); // Halt if SPI fails
    }

    // Read initial potentiometer value and prepare send buffer
    int potValue = analogRead(potPin); // Read 12-bit ADC (0-4095)
    int potValueScaled = map(potValue, 0, 4095, 0, 5000); // Scale to 0–5000
    sendbuf[0] = potValueScaled >> 8; // High byte
    sendbuf[1] = potValueScaled & 0xFF; // Low byte
}

void loop() {
    spi_slave_transaction_t t;
    memset(&t, 0, sizeof(t)); // Clear transaction structure
    t.length = 16; // Transfer 16 bits (2 bytes)
    t.tx_buffer = sendbuf; // Data to send to master
    t.rx_buffer = recvbuf; // Buffer for received data

    // Wait for SPI master to trigger transfer
    esp_err_t ret = spi_slave_transmit(SPI2_HOST, &t, portMAX_DELAY);

    if (ret == ESP_OK) {
        // Read new ADC value and preload send buffer for next transaction
        int potValue = analogRead(potPin);
        int potValueScaled = map(potValue, 0, 4095, 0, 5000);
        sendbuf[0] = potValueScaled >> 8;
        sendbuf[1] = potValueScaled & 0xFF;

        Serial.printf("Prepared next value: %d\n", potValueScaled);

        // If master sent nonzero value, update servo
        if (recvbuf[0] || recvbuf[1]) {
            uint16_t value = (recvbuf[0] << 8) | recvbuf[1]; // Combine bytes
            Serial.printf("Received value: %d\n", value);

            // Map received value (0-5000) to servo angle (0-180°)
            int servoAngle = map(value, 0, 5000, 0, 180);
            myServo.write(servoAngle); // Move servo
        }
    }
}
