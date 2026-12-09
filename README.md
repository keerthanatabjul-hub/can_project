
<div align="center">

# 🚘 CAN Enabled Driver Info & Monitor Panel
### CAN-Based Distributed Vehicle Monitoring System using LPC2129

**Automotive Embedded Systems • Multi-Node CAN Communication • Real-Time Vehicle Monitoring**

![LPC2129](https://img.shields.io/badge/ARM7-LPC2129-2563EB?style=for-the-badge)
![Embedded C](https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
![CAN](https://img.shields.io/badge/Protocol-CAN1-059669?style=for-the-badge)
![Keil](https://img.shields.io/badge/IDE-Keil%20%C2%B5Vision-F59E0B?style=for-the-badge)
![1-Wire](https://img.shields.io/badge/Sensor-DS18B20-9333EA?style=for-the-badge)

**3 CAN Nodes · 125 kbps · 20×4 LCD · ADC Fuel Monitoring · 8 Sequential Indicator LEDs**

[Overview](#-project-overview) • [Architecture](#-system-architecture) • [CAN Frames](#-can-message-assignment) • [Fuel Calculation](#-fuel-level-calculation) • [Hardware](#-hardware-implementation) • [Demonstration](#-project-demonstration) • [Testing](#-testing-and-verification)

</div>

---

## 📖 Project Overview

**CAN Enabled Driver Information & Monitor Panel** is a distributed automotive monitoring prototype implemented using three **LPC2129 (ARM7TDMI-S) microcontroller nodes** communicating through the CAN1 controller at **125 kbps**.

The system is designed to monitor vehicle-related information such as fuel level, temperature and indicator status.

Each microcontroller performs a dedicated function:

- **Main Node:** Receives fuel information, reads temperature through DS18B20, monitors indicator switches and displays information on a 20×4 LCD.
- **Fuel Node:** Reads the analog fuel-level signal using the internal ADC, calculates the fuel percentage and transmits it over CAN.
- **Indicator Node:** Receives left/right indicator commands and controls eight active-low LEDs to generate directional sequences.

The project demonstrates practical implementation of distributed embedded architecture, CAN communication, ADC interfacing, external interrupts, GPIO control, LCD interfacing and 1-Wire temperature sensing.

> **Repository status:** The currently published repository contains `README.md` and `can_project.zip`. Individual C, header, Keil and HEX files are documented as contents of the project archive. Live IoT monitoring and a browser dashboard are not implemented or claimed here.

## ✨ Implemented Features

| Feature | Implementation |
|---|---|
| Distributed monitoring | Three CAN-connected LPC2129 nodes |
| CAN communication | CAN1, common bus speed of 125 kbps |
| Temperature monitoring | DS18B20 using 1-Wire protocol |
| Fuel measurement | LPC2129 10-bit ADC with voltage calibration |
| Vehicle information display | 20×4 character LCD |
| Indicator inputs | EINT0 and EINT1 |
| Indicator outputs | Eight active-low LEDs with directional sequences |
| CAN communication | Identifiers 1 and 3 |
| Development | Embedded C and Keil µVision |

## 🏗️ System Architecture

The project follows a three-node distributed architecture. Each node has its own dedicated functionality and communicates through a shared CAN bus.

### Complete System Block Diagram

<img width="1536" height="1024" alt="can" src="https://github.com/user-attachments/assets/297b1893-9d6b-4caf-bb19-43dcebf8dc8e" />

<p align="center">
<b>Three LPC2129 ARM7 nodes communicating through a shared CAN bus at 125 kbps.</b>
</p>

### Detailed System Architecture

```mermaid
flowchart TB

    subgraph FUEL["FUEL NODE - LPC2129"]
        FS["Analog Fuel Sensor"] --> ADC["Internal ADC - CH1"]
        ADC --> FC["Fuel Percentage Calculation"]
        FC --> FT["CAN ID 3"]
    end

    subgraph MAIN["MAIN NODE - LPC2129"]
        DS["DS18B20 Temperature Sensor"] --> MC["Main Controller"]
        SW["Left / Right Switches"] --> EI["EINT0 / EINT1"]
        EI --> MC
        MC --> LCD["20x4 LCD Display"]
        MC --> MT["CAN ID 1"]
    end

    subgraph IND["INDICATOR NODE - LPC2129"]
        IR["CAN Receiver"] --> IC["Indicator Controller"]
        IC --> LED["8 Active-Low LEDs"]
    end

    FT <--> BUS["SHARED CAN BUS - 125 kbps"]
    BUS <--> MT
    BUS --> IR
```

### Logical CAN Network

```text
       FUEL NODE             MAIN NODE          INDICATOR NODE
        LPC2129               LPC2129               LPC2129
           |                     |                     |
           +---------------------+---------------------+ CAN H
           +---------------------+---------------------+ CAN L
           +---------------------+---------------------+ GND

                 CAN Communication: 125 kbps
```

**Hardware note:** The LPC2129 contains a CAN controller. A suitable external CAN transceiver is required for physical CAN bus communication. The exact transceiver model is not identified in this README.

## ⚙️ Working Principle

1. Initialize the required peripherals and CAN1 interfaces in all three nodes.
2. **Fuel Node:** Read the analog fuel sensor using ADC channel 1.
3. Convert the ADC reading into voltage and calculate the fuel percentage.
4. Transmit the calculated fuel percentage using CAN identifier **3**.
5. **Main Node:** Receive CAN ID 3 and update the fuel percentage and bar on the LCD.
6. Read temperature from the DS18B20 sensor through the 1-Wire interface.
7. Monitor left/right indicator switch inputs using EINT0 and EINT1.
8. Transmit indicator states using CAN identifier **1**.
9. **Indicator Node:** Receive the indicator command and execute the corresponding LED sequence or switch all LEDs OFF.

### CAN Communication Flow

```mermaid
sequenceDiagram
    participant F as Fuel Node
    participant B as CAN Bus
    participant M as Main Node
    participant I as Indicator Node

    F->>B: ID 3 - Fuel Percentage
    B->>M: Receive Fuel Data
    M->>M: Update 20x4 LCD

    Note over M: Read DS18B20 Temperature
    Note over M: Monitor EINT0 / EINT1

    M->>B: ID 1 - Indicator Command
    B->>I: Receive Indicator State
    I->>I: Execute LED Sequence / OFF
```

## 📡 CAN Message Assignment

The application uses two CAN identifiers for communication between the three nodes.

| CAN Identifier | Sender | Receiver | Payload Usage | Application Purpose |
|---|---|---|---|---|
| **1 (`0x001`)** | Main Node | Indicator Node | `Data1` = Left flag, `Data2` = Right flag | Indicator command |
| **3 (`0x003`)** | Fuel Node | Main Node | `Data1` = Fuel percentage, 0–100 | Fuel level reporting |

### Indicator Command Truth Table

| Data1 (Left) | Data2 (Right) | Indicator Node Behavior |
|:---:|:---:|---|
| 0 | 0 | All indicators OFF |
| 1 | 0 | Left sequence: LED0 → LED7 |
| 0 | 1 | Right sequence: LED7 → LED0 |
| 1 | 1 | Both treated as OFF |

> **Current firmware behavior:** The Main Node transmits indicator frames with DLC = 8, although application information is carried in Data1 and Data2. The Fuel Node transmits its fuel frame with DLC = 4, with the fuel percentage stored in Data1. These existing firmware settings are preserved in this documentation.

## 🧩 Three-Node Implementation

### 🖥️ Main Node — Display and Indicator Control

**Source file:** `main_node.c`

- Initializes CAN1, 20×4 LCD, EINT0 and EINT1.
- Reads DS18B20 temperature through the 1-Wire interface.
- Displays temperature, fuel percentage/bar and indicator status.
- Receives fuel messages using CAN identifier 3.
- Sends left/right indicator states using CAN identifier 1.
- Uses interrupt-triggered flag toggling for indicator inputs.

**LCD Connections**

| LCD Signal | LPC2129 Pin |
|---|---|
| D0–D7 | P0.0–P0.7 |
| RS | P0.8 |
| RW | P0.9 |
| EN | P0.10 |

**20×4 LCD DDRAM Start Addresses**

| LCD Line | DDRAM Address |
|---|---|
| Line 1 | `0x80` |
| Line 2 | `0xC0` |
| Line 3 | `0x94` |
| Line 4 | `0xD4` |

### ⛽ Fuel Node — ADC and CAN Transmission

**Source file:** `fuel.c`

| Parameter | Value |
|---|---|
| ADC channel | CH1 |
| ADC input | P0.28 / AIN1 |
| ADC resolution | 10-bit (0–1023) |
| ADC reference used in formula | 3.3 V |
| Minimum calibration voltage | 0.45 V |
| Maximum calibration voltage | 2.10 V |
| CAN identifier | 3 (`0x003`) |
| Fuel value field | `Data1` |

**Main operations:**

- Read analog fuel sensor input.
- Convert ADC reading into voltage.
- Calculate fuel percentage.
- Transmit fuel information through CAN.

### 🚦 Indicator Node — Directional LED Patterns

**Source file:** `indicator.c`

- Receives CAN identifier 1.
- Uses `Data1` as the left indicator flag (`ls`).
- Uses `Data2` as the right indicator flag (`rs`).
- Controls eight active-low LEDs on P0.0–P0.7.
- Left sequence: LED0 → LED7.
- Right sequence: LED7 → LED0.
- Both flags high or both flags low result in the OFF condition in the documented logic.

```mermaid
flowchart TD
    A[Receive CAN Frame] --> B{CAN ID = 1?}
    B -->|No| A
    B -->|Yes| C[Read Data1 and Data2]
    C --> D{Left = 1 and Right = 0?}
    D -->|Yes| E[LED0 to LED7]
    D -->|No| F{Left = 0 and Right = 1?}
    F -->|Yes| G[LED7 to LED0]
    F -->|No| H[All LEDs OFF]
    E --> A
    G --> A
    H --> A
```

## 📊 Fuel Level Calculation

The Fuel Node converts its 10-bit ADC reading into an equivalent analog voltage using the documented firmware calculation.

### 1. ADC to Voltage Conversion

**Formula:**

```text
ADC Voltage = (3.3 / 1023) × ADC Value
```

Where:

- ADC Value = Digital value obtained from the ADC.
- ADC resolution = 10-bit.
- ADC range = 0 to 1023.
- Reference voltage = 3.3 V.

**Example:**

```text
ADC Value = 512

ADC Voltage = (3.3 / 1023) × 512

ADC Voltage ≈ 1.652 V
```

### 2. Voltage to Fuel Percentage

The fuel percentage is calculated using the following calibration limits:

- Minimum voltage = 0.45 V → 0% fuel.
- Maximum voltage = 2.10 V → 100% fuel.

**Calculation Logic:**

```text
IF ADC Voltage <= 0.45 V

    Fuel Percentage = 0%

ELSE IF ADC Voltage >= 2.10 V

    Fuel Percentage = 100%

ELSE

    Fuel Percentage =
    ((ADC Voltage - 0.45) / (2.10 - 0.45)) × 100
```

**Simplified Formula:**

```text
Fuel Percentage =
((ADC Voltage - 0.45) / 1.65) × 100
```

The simplified formula is used only when the ADC voltage is between 0.45 V and 2.10 V.

### 3. Example Calibration Values

| Sensor Voltage | Fuel Percentage |
|---:|---:|
| 0.45 V or lower | 0% |
| 0.8625 V | 25% |
| 1.275 V | 50% |
| 1.6875 V | 75% |
| 2.10 V or higher | 100% |

**Calibration note:** The 0.45 V and 2.10 V values are the documented calibration limits. Intermediate percentages are calculated examples, not independently measured test results.

## 🔌 Hardware Implementation

| Component | Specification / Purpose |
|---|---|
| Microcontroller | 3 × LPC2129 ARM7TDMI-S |
| CAN controller | LPC2129 CAN1 |
| CAN bit rate | 125 kbps |
| CAN physical connection | CAN H, CAN L and shared GND |
| LCD | 20×4 character LCD |
| Temperature sensor | DS18B20, 1-Wire |
| Fuel input | Analog fuel sensor, P0.28 / AIN1 |
| Indicator outputs | Eight active-low LEDs, P0.0–P0.7 |
| Development language | Embedded C |
| IDE / Toolchain | Keil µVision |

## 💻 Software and Development Tools

| Tool / Technology | Purpose |
|---|---|
| Embedded C | Firmware development |
| Keil µVision | Project development and compilation |
| LPC2129 | ARM7 microcontroller platform |
| CAN1 | Inter-node communication |
| ADC | Analog fuel sensor measurement |
| 1-Wire | DS18B20 temperature communication |
| GPIO | LED and peripheral control |
| External Interrupts | Indicator switch input handling |

## 📂 Repository Structure

**Currently published GitHub root:**

```text
can_project/
│
├── README.md
├── can_project.zip
│
└── Media/
    └── block_diagram.png
```

**Project files documented in the archive:**

| Source File | Purpose |
|---|---|
| `main_node.c` | Main monitoring and display node |
| `fuel.c` | Fuel measurement and CAN transmitter |
| `indicator.c` | CAN receiver and LED sequences |
| `can.c`, `can.h`, `can_defines.h` | CAN1 configuration and communication |
| `adc.c`, `adc.h`, `adc_defines.h` | ADC interface |
| `lcd.c`, `lcd.h`, `lcd_defines.h` | LCD interface |
| `ds18b20.c`, `ds18b20.h` | Temperature sensor interface |
| `eint.c`, `eint.h` | External interrupt handling |
| `delay.c`, `delay.h` | Delay functions |
| `pin_connect_block.c`, `pin_connect_block.h` | Pin configuration |
| `Startup.s`, `types.h` | Startup and project types |
| `can_project.uvproj` | Keil project file |
| `can_project.hex` | Main-node HEX (as documented) |
| `fuel_project.hex` | Fuel-node HEX (as documented) |
| `indicator_project.hex` | Indicator-node HEX (as documented) |

**Download Project Archive:** [can_project.zip](can_project.zip)

## ▶️ Build and Run

1. Download `can_project.zip` and extract the archive.
2. Open the relevant Keil µVision project.
3. Select the appropriate firmware target for each LPC2129 node.
4. Build the Main Node, Fuel Node and Indicator Node firmware.
5. Program each controller with its corresponding firmware image after confirming the actual HEX paths.
6. Connect CAN H, CAN L and common GND through suitable CAN transceivers.
7. Verify that all nodes use the configured 125 kbps CAN bitrate.
8. Power the boards and verify LCD display, fuel readings and indicator sequences.

> The exact archive folder names and firmware paths should be confirmed from the extracted project before programming.

## 🖼️ Project Demonstration — Physical Hardware

The following sections contain photographs of the actual three-node hardware implementation.

<details>
<summary><b>📁 Main Node — LCD Display and CAN Monitoring</b></summary>

<br>

The Main Node receives CAN messages, reads temperature information and displays available vehicle information on the 20×4 LCD.

<p align="center">
<img width="90%" alt="Main Node Hardware" src="https://github.com/user-attachments/assets/46a5d09b-d5a4-4c97-92d5-bf2456c83504" />
</p>

</details>

<details>
<summary><b>📁 Fuel Node — ADC and Fuel Monitoring</b></summary>

<br>

The Fuel Node reads the analog fuel sensor, calculates the fuel percentage and transmits the result through CAN communication.

<p align="center">
<img width="90%" alt="Fuel Node Hardware" src="https://github.com/user-attachments/assets/92150ff3-3f8e-45a6-afbb-6fee21e92dc6" />
</p>

</details>

<details>
<summary><b>📁 Indicator Node — Left and Right LED Sequences</b></summary>

<br>

The Indicator Node receives left/right commands and generates the corresponding directional LED sequences.

<p align="center">
<img width="90%" alt="Indicator Node Hardware" src="https://github.com/user-attachments/assets/fcf48f6b-04a7-41f5-9e58-fc3b1bb6de7f" />
</p>

</details>

<details>
<summary><b>📁 Complete Three-Node Physical Hardware Implementation</b></summary>

<br>

Complete CAN-based hardware prototype consisting of three LPC2129 development boards, fuel sensor, DS18B20 temperature sensor and 20×4 LCD.

<p align="center">
<img width="95%" alt="Complete CAN Hardware Setup" src="https://github.com/user-attachments/assets/7502c03f-cf1c-496c-8fba-0a07597ed832" />
</p>

</details>

## 🎥 Project Demonstration Video

The demonstration video showcases the physical project and the three-node CAN-based monitoring system.

<details>
<summary><b>▶️ Output Video.mp4 — View Project Demonstration</b></summary>

<br>

**Video file:** `Output Video.mp4`





https://github.com/user-attachments/assets/fd3e2d44-9338-4099-b4e7-81da477a155a





</details>

> Upload `Output Video.mp4` to the GitHub repository root for the relative link above to work. GitHub may display large MP4 files as a downloadable file rather than an inline preview.

## 🧪 Testing and Verification

| Test Case | Procedure | Expected Behavior |
|---|---|---|
| Fuel sensor | Vary analog sensor input | Fuel percentage changes |
| Fuel CAN frame | Observe CAN transmission | CAN ID 3 carries fuel percentage in Data1 |
| LCD display | Observe 20×4 LCD | Fuel and temperature information displayed |
| Temperature sensor | Connect DS18B20 | LCD displays temperature |
| Left indicator | Trigger corresponding interrupt | Left directional LED sequence |
| Right indicator | Trigger corresponding interrupt | Right directional LED sequence |
| Both indicator flags | Set both flags to 1 | All LEDs OFF |
| CAN communication | Verify bus connections and bitrate | Nodes exchange CAN messages |

**Verification note:** These are documented test procedures and expected outcomes, not newly performed measurements during README preparation.

## 🔧 Troubleshooting

| Problem | Checks |
|---|---|
| No CAN transmission | CAN H/L connections, shared GND, transceiver power, termination and bitrate |
| Fuel percentage absent | P0.28/AIN1, ADC reading, voltage calculation and CAN ID 3 |
| LEDs not responding | CAN ID 1, Data1/Data2 and active-low LED connections |
| Temperature absent | DS18B20 connection on P0.20, supply and 1-Wire pull-up |
| CAN transmission appears stuck | Physical CAN bus and transmission acknowledgement |

## 📝 Current Implementation Notes

- Fuel Node uses CAN ID 3 and stores the fuel percentage in Data1.
- Main Node uses CAN ID 1 to transmit indicator flags.
- The documented firmware uses DLC 4 for fuel messages and DLC 8 for indicator commands.
- Both indicator flags asserted result in the OFF state in the documented Indicator Node logic.
- The exact CAN transceiver model should be confirmed from the physical hardware.
- CAN timeout handling, error recovery and non-blocking LED sequences are possible future improvements.
- The repository currently publishes the project through `can_project.zip`; individual source files can be published separately for easier inspection.
- No firmware behavior has been changed as part of this README documentation.

## 🚀 Future Enhancements

- Add CAN transmission timeout and error-handling mechanisms.
- Implement non-blocking LED sequences.
- Improve ADC input validation.
- Add CAN receive validation and fault monitoring.
- Improve switch debouncing and interrupt robustness.
- Organize source code into separate node and driver directories.
- Add verified CAN test logs and hardware validation results.
- Explore an optional ESP32-based telemetry gateway and browser dashboard.

## 🎓 Learning Outcomes

- ARM7 LPC2129 microcontroller programming.
- Embedded C firmware development.
- CAN protocol and multi-node communication.
- ADC interfacing and sensor calibration.
- DS18B20 1-Wire temperature sensing.
- External interrupt handling using EINT0 and EINT1.
- LCD interfacing and GPIO-based LED control.
- Distributed embedded system architecture.
- Keil µVision project development and firmware debugging.

---

<div align="center">

## ✨ Project Creator

**Keerthana Tabjul**

ARM7 • Embedded C • CAN Protocol • Automotive Embedded Systems • Firmware Development

[View GitHub Repository](https://github.com/keerthanatabjul-hub/can_project)

*Turning automotive embedded concepts into practical embedded system prototypes.*

</div>
