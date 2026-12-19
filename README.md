<div align="center">

# 🌡️ DS18B20 Temperature Sensor Driver

### A register-level GPIO and 1-Wire implementation for Arduino Mega 2560

<p>
  <a href="https://wokwi.com/projects/483849360680540161">
    <img src="https://img.shields.io/badge/Simulation-Wokwi-7B3FE4?style=for-the-badge&logo=wokwi&logoColor=white" alt="Wokwi Simulation">
  </a>
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Platform-AVR-00979D?style=for-the-badge" alt="AVR">
  <img src="https://img.shields.io/badge/Board-Arduino%20Mega%202560-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino Mega 2560">
  <img src="https://img.shields.io/badge/Protocol-1--Wire-orange?style=for-the-badge" alt="1-Wire">
</p>
**A learning project focused on understanding how a digital temperature sensor can be interfaced through low-level GPIO control and the 1-Wire communication protocol.**

[▶ Open the Wokwi simulation](https://wokwi.com/projects/483849360680540161)

</div>

---

## 📌 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Hardware and Software](#-hardware-and-software)
- [Circuit Connections](#-circuit-connections)
- [Project Structure](#-project-structure)
- [How It Works](#-how-it-works)
- [How to Run the Project](#-how-to-run-the-project)
- [Serial Monitor](#-serial-monitor)
- [Important Implementation Notes](#-important-implementation-notes)
- [Future Improvements](#-future-improvements)
- [Learning Outcomes](#-learning-outcomes)
- [Author](#-author)

---

## 🔍 Overview

This project interfaces a **DS18B20 digital temperature sensor** with an **Arduino Mega 2560** using the **1-Wire protocol**.

Instead of relying on a ready-made DS18B20 or OneWire library, the communication is implemented in separate source files. GPIO access is performed through AVR register addresses, while the 1-Wire driver generates the timing slots required to communicate with the sensor.

The project is organized into three main driver layers:

1. **GPIO driver** – configures and accesses the AVR GPIO registers.
2. **1-Wire driver** – implements reset, bit-level read/write, and byte-level read/write operations.
3. **DS18B20 driver** – sends sensor commands and converts the received temperature data.

> 🎯 **Project focus:** learning register-level peripheral access, GPIO direction control, timing-sensitive communication, bit manipulation, and driver modularization.

## ✨ Features

- 🧩 Modular source files for GPIO, 1-Wire, and DS18B20 functionality.
- ⚙️ Direct access to AVR GPIO registers through memory-mapped register addresses.
- ↔️ Software implementation of 1-Wire reset, read-bit, write-bit, read-byte, and write-byte operations.
- 🌡️ DS18B20 command sequence for starting a temperature conversion and reading the scratchpad.
- ➗ Conversion of the temperature register value into degrees Celsius.
- 🖥️ Temperature output through the serial monitor at **9600 baud**.
- 🧪 Wokwi simulation project for experimenting without physical hardware.

## 🛠️ Hardware and Software

### Hardware

| Component | Purpose |
|---|---|
| Arduino Mega 2560 | Microcontroller platform |
| DS18B20 | Digital temperature sensor |
| 4.7 kΩ resistor | 1-Wire data-line pull-up |
| Breadboard and jumper wires | Circuit connections |

### Software and tools

- Arduino IDE or a compatible Arduino build environment
- Wokwi simulator (optional, for simulation)
- AVR-compatible Arduino core/toolchain

## 🔌 Circuit Connections

The supplied Wokwi circuit uses the following connections:

| DS18B20 / Component | Arduino Mega 2560 |
|---|---|
| VCC | 5V |
| GND | GND |
| DQ (data) | Digital pin 10 (PB4) |
| 4.7 kΩ pull-up | Between DQ and 5V |

The 4.7 kΩ resistor is required to pull the 1-Wire data line high when no device is pulling it low.

### Circuit diagram

The circuit is defined in [`diagram.png`](./digram.png). Open the simulation to inspect the wiring and change the sensor's simulated temperature.

<p align="center">
  <a href="https://wokwi.com/projects/483849360680540161">
    <img src="https://img.shields.io/badge/OPEN%20CIRCUIT%20IN%20WOKWI-Click%20to%20view-7B3FE4?style=for-the-badge&logo=wokwi&logoColor=white" alt="Open circuit in Wokwi">
  </a>
</p>

## 📁 Project Structure

```text
DS18B20-Temperature-Driver/
│
├── sketch.ino       # Arduino entry point and serial output
│
├── GPIO.h           # GPIO types, register mapping, and declarations
├── GPIO.cpp         # GPIO initialization, read, write, and toggle
│
├── Onewire.h        # 1-Wire driver declarations
├── Onewire.cpp      # 1-Wire reset and bit/byte operations
│
├── Ds18b20.h        # DS18B20 driver declarations
├── Ds18b20.cpp      # Sensor initialization and temperature reading
│
├── diagram.png     # Wokwi circuit configuration
├── libraries.txt    # Wokwi library dependency file
└── wokwi-project.txt
```

### Driver responsibilities

| File | Responsibility |
|---|---|
| `GPIO.cpp` | Controls GPIO direction and pin state using AVR registers. |
| `Onewire.cpp` | Implements the low-level 1-Wire timing and data operations. |
| `Ds18b20.cpp` | Sends DS18B20 commands and interprets temperature data. |
| `sketch.ino` | Initializes serial communication and calls the sensor driver. |

## ⚙️ How It Works

### 1. GPIO register access

The GPIO driver maps a structure onto AVR GPIO register addresses. For the Port B mapping used by this project, the structure represents:

- `PINB` – reads the input level on Port B.
- `DDRB` – selects input or output direction.
- `PORTB` – writes the output level or enables the AVR's internal pull-up when configured as an input.

The 1-Wire data line is connected to **PB4**, which corresponds to **Arduino Mega digital pin 10**.

### 2. 1-Wire reset and presence detection

The master initiates communication by pulling the data line low for a reset interval, releasing it, and checking the line for the sensor's presence pulse.

The driver then provides bit-level operations:

- `Onewire_reset()` – reset and presence detection.
- `Onewire_readbit()` – reads one bit from the bus.
- `Onewire_writebit()` – writes one bit to the bus.
- `Onewire_readbyte()` – reads eight bits, least-significant bit first.
- `Onewire_writebyte()` – transmits eight bits, least-significant bit first.

### 3. DS18B20 command sequence

The temperature-reading routine uses these DS18B20 commands:

| Command | Value | Purpose |
|---|---:|---|
| Skip ROM | `0xCC` | Addresses the sensor without sending an individual ROM address (appropriate for a single-device bus). |
| Convert T | `0x44` | Starts a temperature conversion. |
| Read Scratchpad | `0xBE` | Requests the sensor's scratchpad data. |

The first two scratchpad bytes contain the signed temperature value. The code combines them into a 16-bit value and scales it using the DS18B20 temperature resolution:

\[
T(^{\circ}C) = \text{signed temperature register} \times 0.0625
\]

The current implementation includes a two's-complement conversion path for negative temperatures.

### 4. Application flow

```mermaid
flowchart TD
    A([Start]) --> B[Initialize Serial at 9600 baud]
    B --> C[Check DS18B20 presence]
    C --> D[Reset 1-Wire bus]
    D --> E[Send Skip ROM 0xCC]
    E --> F[Send Convert T 0x44]
    F --> G[Read Scratchpad 0xBE]
    G --> H[Read 9 scratchpad bytes]
    H --> I[Convert raw temperature to Celsius]
    I --> J[Print temperature]
    J --> D
```

## 🚀 How to Run the Project

### Option A — Run the Wokwi simulation

1. Open the [DS18B20 Wokwi project](https://wokwi.com/projects/481192069980081153).
2. Start the simulation using the **Start Simulation** control.
3. Open the Serial Monitor.
4. Observe the sensor detection message and temperature output.
5. Change the DS18B20 temperature in the simulator to experiment with different readings.

### Option B — Run locally with Arduino IDE

1. Download or clone this repository.
2. Keep the `.ino`, `.h`, and `.cpp` files together in the Arduino sketch directory.
3. Open `sketch.ino` in Arduino IDE.
4. Select **Arduino Mega or Mega 2560** as the board.
5. Select the correct serial port if using a physical board.
6. Compile and upload the sketch.
7. Open Serial Monitor and set the baud rate to **9600**.

> ⚠️ This is an AVR-register-specific implementation. It is not a drop-in driver for every Arduino board. The register addresses, pin mapping, CPU clock assumptions, and timing must match the target MCU and build configuration.

## 🖥️ Serial Monitor

The sketch initializes serial communication using:

```cpp
Serial.begin(9600);
```

It reports whether the sensor is detected and prints the value returned by `getTemperature()`.

Example output format:

```text
Sensor Found
 25.50
 25.50
 25.50
```

The values above illustrate the output format and the temperature configured in the supplied Wokwi diagram; actual output depends on the sensor and the implementation's timing.

## ⚠️ Important Implementation Notes

This repository is a learning-stage implementation. The following points should be reviewed before treating it as a reliable measurement driver:

1. **Conversion wait time:** `getTemperature()` currently waits only 20 µs after issuing `Convert T (0x44)`. A DS18B20 conversion can take substantially longer (up to 750 ms at 12-bit resolution). The scratchpad should not be read until conversion has completed, either by waiting for the required conversion time or by polling the sensor as specified by the datasheet.
2. **CRC validation:** the scratchpad CRC calculation appears after return statements in `getTemperature()`, so that code is unreachable. The header declares `CRC_validation()`, but the supplied source does not define that function. CRC validation is therefore not currently completed.
3. **Temperature sign handling:** the raw temperature should be interpreted as a signed 16-bit value before scaling. This should be verified with positive and negative test cases.
4. **Timing portability:** the 1-Wire delays depend on the configured CPU clock and compiler/build environment. Re-check timing when changing the MCU, clock frequency, or toolchain.
5. **Bus configuration:** the current command sequence uses `Skip ROM`, which assumes a single DS18B20 device on the bus.

For a robust implementation, compare the timing and command handling against the official [Analog Devices / Maxim DS18B20 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf).

## 🔭 Future Improvements

- [ ] Implement and verify the DS18B20 scratchpad CRC-8 check.
- [ ] Correctly wait for conversion completion or poll conversion status.
- [ ] Use a signed 16-bit type for temperature decoding.
- [ ] Add error handling for missing sensors and invalid readings.
- [ ] Separate sensor initialization, conversion, and scratchpad-reading operations.
- [ ] Test the driver on physical hardware with a logic analyzer or oscilloscope.
- [ ] Document timing measurements and validate them against the datasheet.
- [ ] Add support for multiple sensors using ROM search and individual ROM addresses.

## 🧠 Learning Outcomes

Working through this project provides practice with:

- Memory-mapped peripheral registers.
- GPIO input/output direction and pin-state control.
- Bitwise operations, masks, shifts, and byte assembly.
- Timing-sensitive digital communication.
- 1-Wire reset, presence detection, and read/write time slots.
- Modular embedded driver design using `.h` and `.cpp` files.
- Interpreting sensor data and signed fixed-point temperature values.
- Using simulation to debug embedded communication.

## 👨‍💻 Author

**Gangai Gowsic P.**

Electronics and Communication Engineering student  
Interested in Embedded Systems, Firmware Development, and low-level hardware/software interaction.

- GitHub: https://github.com/gangaigowsic-p
- LinkedIn: https://www.linkedin.com/in/gangai-gowsic-p-834176382?utm_source=share_via&utm_content=profile&utm_medium=member_android

---

<div align="center">

**Every bit has a purpose.** ⚙️

If you find this project useful for learning, consider giving the repository a ⭐.

</div>
