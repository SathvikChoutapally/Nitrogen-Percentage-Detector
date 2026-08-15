# Nitrogen Percentage Detector in Soil (Arduino Uno)

Embedded system that estimates soil nitrogen percentage in real time using voltage 
readings from temperature, moisture, and conductivity sensors, processed on an 
Arduino Uno (ATmega328P).

## Overview
Built as part of the Electronic Product Engineering Workshop (ECP 307) at VNIT Nagpur.
The system reads analog voltages from three sensors, applies a calibrated regression 
model to estimate nitrogen content, and displays the result on a 16x2 LCD in real time.

## Components
- Arduino Uno R3 (ATmega328P)
- LM35 Temperature Sensor
- Capacitive Soil Moisture Sensor
- LM358 Dual Op-Amp (signal amplification)
- 555 Timer IC (astable mode, clock/timing signal)
- 16x2 LCD Display
- Metal nail electrodes (soil conductivity probe)
- 10kΩ / 1kΩ resistors, 103pF / 104pF capacitors
- 9V battery

## How it works
1. **Sensing** — LM35 measures soil temperature, the capacitive sensor measures moisture, 
   and two nail electrodes measure soil conductivity (related to ion/nutrient concentration).
2. **Signal conditioning** — The LM358 op-amp amplifies the weak conductivity signal; 
   resistor-capacitor networks filter noise and stabilize readings.
3. **Processing** — Arduino reads all three analog voltages and applies a linear model:
   Nitrogen% = a * (Moisture) + b * (Conductivity) + c * (Temperature) + d
   (coefficients determined via calibration)
4. **Output** — Estimated nitrogen percentage is displayed live on the LCD and logged 
   over Serial.

## Circuit connections
| Component | Arduino Pin |
|---|---|
| LM35 (temperature) | A0 |
| Capacitive moisture sensor | A1 |
| Conductivity probe (via LM358) | A2 |
| LCD | Digital pins 2–7 |

## Code
See [`nitrogen_detector.ino`](./nitrogen_detector.ino)

## Team
- Sathvik Choutapally
- Sakala Vikas
- Veeraboyina Aditya
- Varra Chethan Reddy

## Report
Full workshop report with component specs and results: [`report.pdf`](./Report_N%.pdf)

