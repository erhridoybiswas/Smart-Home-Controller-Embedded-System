# Smart Home Controller – Embedded Systems

## Overview

The **Smart Home Controller** is an embedded systems project built on Arduino UNO that automates home appliances based on environmental conditions and user inputs. It integrates motion detection, ambient light sensing, temperature monitoring, manual override, and security alerts into a single cohesive system.

The controller automatically turns lights on when a dark room is occupied, controls a fan based on temperature with hysteresis, triggers an alarm when motion is detected while security is armed, and allows manual control via push buttons. Real‑time status is displayed on a 16×2 I2C LCD and the serial monitor.

## Problem Statement

Traditional home appliance control relies on manual switches, leading to energy waste, inconvenience, and lack of proactive security. This project addresses these issues by implementing a smart, sensor‑driven system that:

- Automatically controls lights based on occupancy and ambient light.
- Regulates ventilation using temperature thresholds.
- Provides intrusion detection and alarm.
- Offers manual override for user preference.

## Objectives

1. Implement motion‑based automatic lighting using PIR and LDR.
2. Implement temperature‑based fan control using DHT22 with hysteresis.
3. Build a security alert system triggered by motion while armed.
4. Provide manual override for light and fan via push buttons.
5. Display system status on a 16×2 I2C LCD and serial monitor.
6. Demonstrate core embedded concepts: GPIO, ADC, I2C, control logic, timers.

## Industry Relevance

Smart home controllers are widely used in residential and commercial building automation. The principles demonstrated in this project—sensor interfacing, threshold‑based control, hysteresis, priority logic, and user override—are directly applicable to:

- Smart homes / buildings
- Office automation
- Hospitality and healthcare facilities
- Industrial automation and energy management
- Security and surveillance systems

This project illustrates how an embedded engineer designs a low‑cost, reliable automation solution using commodity hardware and open‑source tools.

## Features

- **Motion‑based Automatic Lighting** – PIR + LDR activate the light relay only when motion is detected in a dark room. Light turns off after 10 seconds of no motion.
- **Temperature‑based Fan Control** – DHT22 drives a fan (represented by a purple LED) with hysteresis: ON > 30 °C, OFF < 28 °C.
- **Security Alert System** – When the security button is held and motion is detected, the buzzer sounds, red LED lights, and the LCD shows "INTRUDER ALERT!".
- **Manual Override** – Press the red button to toggle manual mode. In manual mode, blue and black buttons directly control light and fan.
- **LCD Status Display** – Alternates between temperature/humidity/motion and light/fan/security screens every 3 seconds.
- **Serial Monitoring** – Prints full system status every second for debugging.
- **Priority Logic** – Security > Manual > Automatic ensures safety is never compromised.

## Hardware Components

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino UNO | 1 | Main microcontroller |
| PIR Motion Sensor (HC‑SR501) | 1 | Detect human motion |
| DHT22 Temperature/Humidity Sensor | 1 | Measure room temperature |
| LDR Module (or LDR + 10kΩ) | 1 | Detect ambient light level |
| 1‑Channel Relay Module | 1 | Control room light (simulated by LED if no relay) |
| Purple LED | 1 | Fan indicator (replace with relay for real fan) |
| Buzzer | 1 | Security alarm sound |
| Red LED | 1 | Alert indicator |
| Green LED | 1 | System status indicator |
| Blue LED | 1 | Motion indicator |
| Push Buttons | 4 | Security, manual override, manual light, manual fan |
| 16×2 LCD with I2C | 1 | Display status |
| Breadboard & Jumper Wires | – | Circuit assembly |
| Resistors (220Ω–1kΩ) | – | LED current limiting, pull‑ups (if needed) |

## Technologies Used

- **Embedded C / Arduino C++**
- **DHT22 Single‑Wire Protocol**
- **I2C Communication (LCD)**
- **ADC (LDR analog reading)**
- **GPIO Digital I/O**
- **Wokwi Virtual Simulation**
- **Arduino IDE**

## Embedded Systems Concepts

- **Microcontroller**: Arduino UNO (ATmega328P)
- **GPIO**: Configured as digital input/output, with internal pull‑ups for buttons
- **ADC**: 10‑bit ADC reads LDR voltage (0–1023)
- **Single‑Wire Protocol**: DHT22 data transfer
- **I2C**: LCD display communication
- **Threshold Logic**: LDR < 500 = dark, temperature thresholds
- **Hysteresis**: 2 °C band prevents fan chattering
- **Timers**: `millis()` for motion timeout and display rotation
- **State Machine**: Automatic, Manual, and Alarm states
- **Priority Handling**: Security > Manual > Automatic
- **Edge Detection**: Button press detection without debounce (using software flags)

## System Architecture
PIR Sensor ───────────┐
LDR ──────────────────┤
DHT22 ────────────────┤
Security Button ──────┤
Manual Override ──────┤
Manual Light ─────────┤
Manual Fan ───────────┤
↓
Arduino UNO
↓
Control Algorithm
┌────────────┼────────────┐
↓ ↓ ↓
Light Fan Security
↓ ↓ ↓
Relay Purple LED Buzzer + Red LED
↓
LCD / OLED

## Circuit Diagram

![Circuit Diagram](circuit_diagram/circuit_schematic.png)

*(Refer to `circuit_diagram/` folder for detailed wiring)*

## Pin Configuration

| Arduino Pin | Component | Signal Type | Notes |
|-------------|-----------|-------------|-------|
| D2 | PIR Sensor OUT | Digital Input | HIGH = motion detected |
| D3 | DHT22 DATA | Digital Input (1‑wire) | Temperature/humidity |
| D4 | Green Button / Security | Digital Input (Pull‑up) | Hold to arm (active LOW) |
| D5 | Red Button / Manual Override | Digital Input (Pull‑up) | Latching toggle, press to switch mode |
| D6 | Blue Button / Manual Light | Digital Input (Pull‑up) | Toggles light when in manual mode |
| D7 | Black Button / Manual Fan | Digital Input (Pull‑up) | Toggles fan when in manual mode |
| D8 | 1‑Channel Relay IN | Digital Output | Active HIGH (see note below) |
| D9 | Purple LED | Digital Output | Fan indicator |
| D10 | Buzzer | Digital Output | Active HIGH |
| D11 | Red LED | Digital Output | Alert indicator |
| D12 | Green LED | Digital Output | System status (ON = running, OFF = alarm) |
| D13 | Blue LED | Digital Output | Motion indicator |
| A0 | Sensor module AO (LDR) | Analog Input | 0–1023, low = dark |
| A4 | LCD SDA | I2C Data | |
| A5 | LCD SCL | I2C Clock | |

> **Note on Relay**: Many relay modules are **active‑LOW**, meaning the relay activates when the pin is LOW. In the provided code, the light relay is driven active‑HIGH. If your relay activates when it should be off, change the line in `applyControlLogic()`:
> ```cpp
> digitalWrite(LIGHT_RELAY_PIN, lightState ? LOW : HIGH);
> ```

## Automation Logic

### Automatic Light
IF motion_detected AND room_dark:
light = ON
ELSE IF no_motion_for_10_seconds:
light = OFF

### Automatic Fan (with hysteresis)
IF temperature > 30.0°C:
fan = ON
ELSE IF temperature < 28.0°C:
fan = OFF
// Between 28°C and 30°C, fan keeps its current state

### Security Alarm
IF security_button_pressed AND motion_detected:
alarm = ON (buzzer + red LED)
IF security_button_released:
alarm = OFF

## Manual Override Logic

The red button (D5) toggles manual mode **latching** – press once to enter manual, press again to exit.

- In **manual mode**, the blue button (D6) toggles the light, and the black button (D7) toggles the fan.
- Automatic sensor control of light/fan is suspended while in manual mode.
- **Security remains active** regardless of manual/automatic mode.

**Priority:** `Security > Manual > Automatic`

## Security Logic

The security system is **always armed when the green button (D4) is held down**. If motion is detected while armed, the buzzer sounds and the red LED turns on. The alarm remains active until the button is released (or system reset). The green status LED turns off during an alarm to indicate a security event.

## Folder Structure
Smart-Home-Controller-Embedded-System/
├── src/
│ └── smart_home_controller.ino # Main code
├── arduino_code/ # Optional modular code
├── simulation/ # Wokwi project link/screenshots
├── circuit_diagram/
│ ├── circuit_schematic.png
│ └── pin_configuration.md
├── test_cases/
│ └── test_report.md
├── outputs/
│ └── sample_serial_output.txt
├── screenshots/ # All project screenshots
├── reports/
│ └── project_report.md
├── docs/ # Additional documentation
├── README.md
└── .gitignore

## Installation

### Required Software
- Arduino IDE ([download](https://www.arduino.cc/en/software))
- Libraries:
  - DHT sensor library by Adafruit
  - LiquidCrystal I2C by Frank de Brabander

### Library Installation
1. Open Arduino IDE → Sketch → Include Library → Manage Libraries…
2. Search for "DHT sensor library" and install.
3. Search for "LiquidCrystal I2C" and install.

## How to Run

### Hardware Setup
1. Connect all components according to the circuit diagram and pin table.
2. Connect Arduino to USB.
3. Open `smart_home_controller.ino` in Arduino IDE.
4. Select Board: Tools → Board → Arduino UNO.
5. Select Port: Tools → Port → (your COM port).
6. Click Upload.
7. Open Serial Monitor (baud 9600).

### Virtual Simulation (Wokwi)
A complete Wokwi simulation can be created by adding the components and pasting the code.
1. Go to [wokwi.com](https://wokwi.com) → New Project → Arduino UNO.
2. Add components (PIR, LDR, DHT22, LEDs, buzzer, LCD I2C, buttons).
3. Wire according to the pin configuration.
4. Paste the code.
5. Start simulation and interact with sensors/buttons.

## Test Scenarios

| Scenario | Conditions | Expected Result |
|----------|------------|-----------------|
| 1. Dark + Motion | LDR low, PIR high | Light relay ON |
| 2. No motion 10s | PIR low, timer elapsed | Light relay OFF |
| 3. Bright + Motion | LDR high, PIR high | Light OFF |
| 4. High Temp (>30°C) | DHT22 > 30°C | Purple LED ON (fan) |
| 5. Low Temp (<28°C) | DHT22 < 28°C | Purple LED OFF |
| 6. Security Armed + Motion | Green button held, PIR high | Buzzer ON, red LED ON, LCD shows alert |
| 7. Manual Mode | Red button pressed (toggle ON) | LCD shows "M", manual buttons work |
| 8. Manual Light Toggle | Blue button pressed in manual | Light toggles |
| 9. Manual Fan Toggle | Black button pressed in manual | Fan (purple LED) toggles |
| 10. Exit Manual | Red button pressed again | Returns to automatic |

## Sample Output (Serial Monitor)
------ STATUS ------
Temp: 29.5 C
Hum : 55 %
Room: DARK
Motion: DETECTED
Light: ON
Fan : OFF
Security: SAFE
Mode: AUTO

## Screenshots

Place screenshots in the `screenshots/` folder:
- Circuit diagram
- Wokwi simulation running
- Serial monitor output
- LCD display (normal and alarm)
- Manual mode active
- Test results table

## Results

The Smart Home Controller successfully:
- Automates light control based on motion and ambient light.
- Controls fan with temperature hysteresis, preventing rapid switching.
- Detects intrusions when security is armed and triggers audible/visual alarm.
- Allows manual override via latching toggle and push buttons.
- Displays real‑time status on LCD and serial monitor.

## Limitations

- Single‑room coverage (PIR range limited).
- DHT22 accuracy ±0.5°C (adequate for demo).
- No remote access (requires ESP32 for Wi‑Fi).
- Relay is active‑HIGH by default; some modules need inversion.
- No data logging or energy monitoring.

## Future Improvements

- Upgrade to ESP32 for Wi‑Fi and IoT connectivity.
- Add MQTT for cloud dashboard and remote notifications.
- Implement multiple sensor zones.
- Add data logging to SD card or cloud.
- Use machine learning for occupancy prediction.
- Integrate voice assistants (Alexa/Google).
- Add authentication for manual access.

## Learning Outcomes

Through this project, I gained hands‑on experience with:
- Sensor interfacing (PIR, LDR, DHT22)
- ADC and voltage divider concepts
- I2C communication and LCD control
- Embedded C programming and modular design
- Hysteresis and threshold logic
- Button debounce and edge detection
- Git/GitHub documentation and version control
- Wokwi virtual simulation and testing

## Author

**[Hridoy Biswas]**

