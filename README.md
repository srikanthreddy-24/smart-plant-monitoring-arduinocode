# Smart Plant Monitoring System

## Overview
An automated embedded systems project designed to track and process environmental soil and temperature conditions. The architecture utilizes a C++ firmware codebase deployed to an Arduino microcontroller to ingest analog voltage signals from an environmental sensor array and execute reactive hardware control feedback loops.

## 🛠️ Hardware & Components
* **Microcontroller:** Arduino Uno / Nano (ATmega328P)
* **Sensors:** Soil Moisture Analog Sensor, DHT11/DHT22 Temperature & Humidity Sensor
* **Language/Environment:** C++ / Arduino Framework (VS Code)

## ⚙️ Core Logic Architecture
* **Data Ingestion:** Implements continuous polling of analog inputs, mapping voltage fluctuations to calibrated soil moisture percentages.
* **Environmental Processing:** Parses digital data streams from atmospheric sensors to track humidity and ambient temperature metrics.
* **Threshold Control Dynamics:** Executes conditional programmatic instructions to trigger physical output indicators (e.g., status LEDs, water pumps, or serial warnings) the moment soil data drops below configured baseline values.

## 📂 Repository Structure
* `smart-plant-arduinocode.cpp` (or `.ino`) — Core microcode containing setup configurations, pin definitions, sensor reading loops, and conditional control logic.
