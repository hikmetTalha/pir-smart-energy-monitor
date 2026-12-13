# pir-smart-energy-monitor

pir-smart-energy-monitor for Forge



\# PIR Smart Energy \& Environment Monitor



An ESP32-based motion-activated environment monitoring system designed to reduce unnecessary power consumption.



\## Overview



This project uses a PIR motion sensor to activate an OLED display and an LED when movement is detected. The system monitors temperature and humidity using a DHT11 sensor and automatically turns off the display and LED after 10 seconds without further motion.



The goal is to create a simple, motion-activated monitoring system that avoids keeping the display active when nobody is around.



\## Features



\- Motion detection using a PIR sensor.

\- Temperature and humidity monitoring with a DHT11 sensor.

\- Real-time information displayed on an OLED screen.

\- LED blinking while the system is active.

\- Automatic shutdown after 10 seconds without motion.

\- Non-blocking timing using `millis()`.



\## Hardware Components

BOM TABLE

| Component         | Purpose                           |

| ----------------- | --------------------------------- |

| ESP32 DevKit      | Main microcontroller              |

| PIR Motion Sensor | Detects movement                  |

| DHT11             | Measures temperature and humidity |

| SSD1306 OLED      | Displays sensor readings          |

| LED               | Indicates active status           |

| 220Ω Resistor     | Limits LED current                |



\*\*Note:\*\* A buzzer was initially considered but removed because it required an additional transistor driver circuit.



\## Pin Connections



| Component  | ESP32 Pin |

| ---------- | --------- |

| DHT11 Data | GPIO 4    |

| PIR OUT    | GPIO 27   |

| OLED SDA   | GPIO 21   |

| OLED SCL   | GPIO 22   |

| LED        | GPIO 26   |



\## How It Works



1\. The ESP32 initializes the sensors and OLED display.

2\. The PIR sensor monitors the surrounding area.

3\. When motion is detected, the OLED turns on and displays temperature and humidity readings.

4\. The LED starts blinking at one-second intervals.

5\. If no further motion is detected, the system turns off the LED and OLED after the configured timeout.



\## Software



The project was programmed using the Arduino IDE.



Required libraries:



\- Adafruit GFX Library

\- Adafruit SSD1306

\- DHT sensor library

\- Adafruit Unified Sensor



\## Circuit Diagram



## Circuit Diagram and Hardware Documentation

The circuit diagram for this project was created using Wokwi to document the component connections.

I chose Wokwi instead of KiCad because my main goal was to create a clear visual representation of the wiring and connections rather than design a custom PCB.

The diagram represents the ESP32, PIR motion sensor, DHT sensor, OLED display, and LED connections.

The physical circuit was assembled and tested separately using the actual hardware.

**Note:** The Wokwi diagram is a wiring reference, not a KiCad schematic or a PCB design.

<img width="950" height="603" alt="wokwi-circuit" src="https://github.com/user-attachments/assets/5517fc34-2279-4bd4-a688-ada684eb85ac" />


The physical circuit was assembled and tested using an ESP32 development board.

<img width="1536" height="2040" alt="WhatsApp Image 2026-11-22 at 22 39 13" src="https://github.com/user-attachments/assets/68632116-41b2-4c46-b00d-e63f17de1f9b" />
