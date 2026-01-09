# ELEE 6230 – Sensors and Transducers (Graduate Level) 
University of Georgia | Fall 2025  

This repository contains selected coursework from **ELEE 6230 – Sensors and Transducers (Graduate Level)**, completed as part of my undergraduate studies at the University of Georgia. 

The course emphasized embedded programming, sensor interfacing, data acquisition, and real-time system design using C++ and Python. Coursework included hands-on labs and a final project applying sensor fusion and filtering techniques.  

---

## Topics Covered
- Analog and digital sensor interfacing (thermistors, FSRs, LDRs, capacitive sensors)  
- Multiplexing and ADC data acquisition  
- SPI and I2C communication with microcontrollers and peripherals  
- Signal processing and filtering: Kalman filters, complementary filters  
- Servo and actuator control via microcontrollers  
- Sensor fusion and real-time measurement systems  
- Interrupt-driven event handling and timing-based measurement  

---

## Tools & Technologies
- C++ for Arduino/Pi Pico/ESP32 firmware development  
- Python for supporting scripts and data analysis  
- Arduino IDE for embedded development  
- Serial communication for data logging and debugging  

---

## Repository Structure
- `labs/` – Lab exercises applying embedded programming and sensor measurement techniques  
- `final-project/` – End-of-semester project integrating multiple sensors and real-time filtering  

---

## Notable Work
- **Lab 2 – Multi-Sensor Acquisition & Filtering**  
Implemented a Pi Pico system to read an LDR, potentiometer, thermistor, and FSR. Applied a Kalman filter to smooth potentiometer readings and developed mapping and calibration functions for all sensors.  

- **Lab 3 – Capacitive Sensor Measurement**  
Measured capacitance of a parallel plate sensor using a 555-timer-based circuit. Calculated frequency and capacitance using ADC readings and a digital potentiometer for adjustable range.  

- **Lab 4 – SPI Communication & Servo Control**  
Demonstrated bidirectional SPI communication between a Raspberry Pi and ESP32. Read potentiometer values on the ESP32 and remotely controlled a servo based on commands from the master device.  

- **Final Project – Combined Water Level Measurement System**  
Developed a system integrating a raw capacitive sensor and a prepackaged analog water level sensor. Implemented Kalman and complementary filters to fuse sensor readings for accurate, real-time water level measurement.

---

## Notes
Repository reflects undergraduate and graduate-level coursework and has not been extensively refactored after submission. It is shared for educational and portfolio purposes.

All work complies with the University of Georgia Academic Honesty Policy.  
