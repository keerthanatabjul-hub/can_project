<div align="center">🚘 CAN-Enabled Driver Information & Monitoring Panel

Distributed Automotive Monitoring System Using LPC2129 ARM7

Embedded C · ARM7 · CAN Bus · ADC · 1-Wire · Real-Time Monitoring

"ARM7" (https://img.shields.io/badge/MCU-LPC2129%20ARM7-2563EB?style=for-the-badge)
"Embedded C" (https://img.shields.io/badge/Language-Embedded%20C-00599C?style=for-the-badge&logo=c)
"CAN" (https://img.shields.io/badge/Communication-CAN1-059669?style=for-the-badge)
"Keil" (https://img.shields.io/badge/IDE-Keil%20µVision-F59E0B?style=for-the-badge)
"DS18B20" (https://img.shields.io/badge/Sensor-DS18B20-9333EA?style=for-the-badge)

3 LPC2129 Nodes · 125 kbps CAN · 20×4 LCD · Fuel Monitoring · Temperature Monitoring · Directional Indicators

"Overview" (#-project-overview) · "Architecture" (#-system-architecture) · "CAN Protocol" (#-can-communication-protocol) · "Implementation" (#-node-wise-implementation) · "Hardware" (#-hardware-and-software) · "Demonstration" (#-hardware-demonstration) · "Testing" (#-testing-and-verification)

</div>---

📸 Project at a Glance

This project is a three-node automotive embedded prototype built using LPC2129 ARM7 microcontrollers. Each node performs an independent function and exchanges information through a shared CAN network.

<p align="center">
  <img width="95%" alt="Complete CAN Enabled Driver Information and Monitoring Panel Hardware" src="https://github.com/user-attachments/assets/7502c03f-cf1c-496c-8fba-0a07597ed832" />
</p><p align="center">
  <b>Complete three-node physical hardware implementation</b>
</p>📖 Project Overview

The CAN-Enabled Driver Information & Monitoring Panel is a distributed automotive monitoring prototype implemented using three LPC2129 (ARM7TDMI-S) microcontroller nodes communicating through a CAN network configured at 125 kbps.

The system monitors vehicle-related information, including fuel level, temperature and indicator status.

Instead of implementing all functionality on a single controller, the project separates the application into three independent nodes:

Node| Responsibility
Main Node| Temperature monitoring, fuel information display and indicator switch management
Fuel Node| Analog fuel sensing, ADC conversion, percentage calculation and CAN transmission
Indicator Node| Receiving indicator commands and controlling eight directional LEDs

Key Features

- Distributed embedded architecture using three LPC2129 controllers.
- CAN1-based communication between independent nodes.
- Analog fuel-level measurement using the internal 10-bit ADC.
- DS18B20 temperature measurement using the 1-Wire protocol.
- 20×4 LCD for displaying vehicle information.
- EINT0 and EINT1 for left/right indicator switch inputs.
- Eight active-low LEDs for directional indicator sequences.
- Modular Embedded C peripheral drivers.
- Keil µVision-based firmware development.

---

🏗️ System Architecture

The system is divided into three functional nodes. Each LPC2129 handles its own application logic and uses its CAN controller to communicate with the other nodes.

Three-Node Hardware Architecture

flowchart TB

    subgraph F["⛽ FUEL NODE"]
        direction TB
        F1["Analog Fuel Sensor"]
        F2["LPC2129 - ARM7"]
        F3["Internal ADC - CH1"]
        F4["Fuel Percentage Calculation"]
        F5["CAN Controller"]
        F6["MCP2551 Transceiver"]

        F1 --> F3
        F3 --> F2
        F2 --> F4
        F4 --> F5
        F5 --> F6
    end

    subgraph M["🖥️ MAIN NODE"]
        direction TB
        M1["DS18B20 Temperature Sensor"]
        M2["Left / Right Switches"]
        M3["LPC2129 - ARM7"]
        M4["EINT0 / EINT1"]
        M5["20×4 LCD"]
        M6["CAN Controller"]
        M7["MCP2551 Transceiver"]

        M1 --> M3
        M2 --> M4
        M4 --> M3
        M3 --> M5
        M3 --> M6
        M6 --> M7
    end

    subgraph I["🚦 INDICATOR NODE"]
        direction TB
        I1["MCP2551 Transceiver"]
        I2["CAN Controller"]
        I3["LPC2129 - ARM7"]
        I4["Indicator Logic"]
        I5["8 Active-Low LEDs"]

        I1 --> I2
        I2 --> I3
        I3 --> I4
        I4 --> I5
    end

    F6 <-->|CAN H / CAN L| BUS["SHARED CAN BUS<br/>125 kbps"]
    M7 <-->|CAN H / CAN L| BUS
    BUS <-->|CAN H / CAN L| I1

    classDef controller fill:#dbeafe,stroke:#2563eb,color:#172554,stroke-width:2px
    classDef sensor fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef comm fill:#ede9fe,stroke:#7c3aed,color:#4c1d95
    classDef output fill:#fef3c7,stroke:#d97706,color:#78350f
    classDef bus fill:#cffafe,stroke:#0891b2,color:#164e63,stroke-width:3px

    class F2,M3,I3 controller
    class F1,F3,F4,M1,M2,M4 sensor
    class F5,F6,M6,M7,I1,I2 comm
    class M5,I5,I4 output
    class BUS bus

Architecture clarification: The LPC2129 contains the CAN protocol controller. The MCP2551 is a separate CAN physical-layer transceiver, used between the controller's TX/RX signals and the differential CANH/CANL bus. In this project, the MCP2551 is represented as a board-level transceiver component, not an internal LPC2129 peripheral.

Functional Data Flow

flowchart LR

    A["Fuel Sensor"] --> B["ADC CH1"]
    B --> C["Fuel Calculation"]
    C --> D["CAN ID 3"]
    D --> E["Main Node"]
    E --> F["20×4 LCD"]

    G["DS18B20"] --> E
    H["EINT0 / EINT1"] --> E
    E --> I["CAN ID 1"]
    I --> J["Indicator Node"]
    J --> K["8 Directional LEDs"]

    classDef input fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef process fill:#dbeafe,stroke:#2563eb,color:#172554
    classDef communication fill:#ede9fe,stroke:#7c3aed,color:#4c1d95
    classDef output fill:#fef3c7,stroke:#d97706,color:#78350f

    class A,G,H input
    class B,C,E,J process
    class D,I communication
    class F,K output

---

📡 CAN Communication Protocol

The project uses two application-level CAN identifiers to exchange information between the three nodes.

CAN Message Assignment

CAN ID| Sender| Receiver| Application Data| Purpose
"0x003"| Fuel Node| Main Node| Data1 = Fuel percentage| Fuel-level reporting
"0x001"| Main Node| Indicator Node| Data1 = Left flag, Data2 = Right flag| Indicator control

CAN Frame Configuration

Parameter| Fuel Message| Indicator Message
CAN identifier| "0x003"| "0x001"
Data length code| 4 bytes| 8 bytes
Data1| Fuel percentage| Left indicator flag
Data2| Not used by application| Right indicator flag
Sender| Fuel Node| Main Node
Receiver| Main Node| Indicator Node

Firmware documentation note: The DLC values above represent the existing application firmware settings. The actual transmitted frame format should be confirmed against the CAN driver and a CAN bus trace before claiming independent protocol validation.

Indicator Command Truth Table

Left Flag| Right Flag| Indicator Node Behaviour
0| 0| All LEDs OFF
1| 0| Left directional sequence
0| 1| Right directional sequence
1| 1| All LEDs OFF

CAN Message Sequence

sequenceDiagram
    participant F as Fuel Node
    participant C as CAN Bus
    participant M as Main Node
    participant I as Indicator Node

    F->>C: CAN ID 3 - Fuel Percentage
    C->>M: Fuel Data
    M->>M: Update LCD

    Note over M: Read DS18B20 Temperature
    Note over M: Monitor EINT0 / EINT1

    M->>C: CAN ID 1 - Indicator Flags
    C->>I: Indicator Command
    I->>I: Execute LED Sequence or OFF

---

⚙️ Node-Wise Implementation

1. Main Node — Driver Information Display

Source file: "main_node.c"

The Main Node acts as the central monitoring unit. It receives fuel information, reads temperature and manages the indicator switch inputs.

Responsibilities

- Initialize CAN1, LCD, EINT0 and EINT1.
- Read temperature from the DS18B20 sensor.
- Receive fuel information using CAN ID 3.
- Display fuel percentage and temperature on the 20×4 LCD.
- Monitor left and right indicator switches.
- Transmit indicator commands using CAN ID 1.

LCD Pin Configuration

LCD Signal| LPC2129 Pin
D0–D7| P0.0–P0.7
RS| P0.8
RW| P0.9
EN| P0.10

20×4 LCD DDRAM Addresses

LCD Line| DDRAM Address
Line 1| "0x80"
Line 2| "0xC0"
Line 3| "0x94"
Line 4| "0xD4"

Temperature Sensor

Parameter| Configuration
Sensor| DS18B20
Communication| 1-Wire
Interface| GPIO-based implementation
Data pin| P0.20

2. Fuel Node — Analog Fuel Monitoring

Source file: "fuel.c"

The Fuel Node measures the analog fuel sensor signal using the LPC2129's internal ADC and sends the calculated fuel percentage to the Main Node.

ADC Configuration

Parameter| Value
ADC channel| Channel 1
ADC input| P0.28 / AIN1
ADC resolution| 10-bit
ADC range| 0–1023
Reference voltage used in calculation| 3.3 V
Minimum calibration voltage| 0.45 V
Maximum calibration voltage| 2.10 V
CAN identifier| "0x003"

Processing Sequence

1. Read the analog fuel sensor input.
2. Convert the ADC value into voltage.
3. Apply the calibration limits.
4. Calculate the fuel percentage.
5. Place the percentage in CAN Data1.
6. Transmit the fuel information to the Main Node.

3. Indicator Node — Directional LED Control

Source file: "indicator.c"

The Indicator Node receives commands from the Main Node and generates the corresponding left/right LED sequences.

Configuration

Parameter| Value
Controller| LPC2129
CAN identifier| "0x001"
Left flag| Data1
Right flag| Data2
LED count| 8
LED GPIO| P0.0–P0.7
LED logic| Active-low

Directional Sequences

- Left: LED0 → LED7.
- Right: LED7 → LED0.
- Both flags asserted: All LEDs OFF.
- Both flags cleared: All LEDs OFF.

Indicator Control Flow

flowchart TD
    A["Wait for CAN Frame"] --> B{"CAN ID = 0x001?"}
    B -->|No| A
    B -->|Yes| C["Read Data1 and Data2"]
    C --> D{"Left = 1 and Right = 0?"}
    D -->|Yes| E["Left LED Sequence"]
    D -->|No| F{"Left = 0 and Right = 1?"}
    F -->|Yes| G["Right LED Sequence"]
    F -->|No| H["All LEDs OFF"]
    E --> A
    G --> A
    H --> A

---

📊 Fuel-Level Calculation

The Fuel Node converts the 10-bit ADC reading into an equivalent voltage.

ADC-to-Voltage Conversion

[
V_{ADC}=\frac{ADC_{value}\times3.3}{1023}
]

Voltage-to-Fuel Conversion

[
Fuel(%) =
\begin{cases}
0, & V_{ADC}\leq0.45\
100, & V_{ADC}\geq2.10\
\frac{V_{ADC}-0.45}{2.10-0.45}\times100, & \text{otherwise}
\end{cases}
]

Calibration Reference Values

Sensor Voltage| Calculated Fuel Level
0.45 V or below| 0%
0.8625 V| 25%
1.275 V| 50%
1.6875 V| 75%
2.10 V or above| 100%

Note: These values represent the documented calibration model. Intermediate values are mathematical examples, not independently measured sensor results.

---

🔌 Hardware and Software

Hardware Components

Component| Specification / Purpose
Microcontroller| 3 × LPC2129 ARM7TDMI-S
CAN controller| LPC2129 internal CAN1 peripheral
CAN transceiver| MCP2551, external board-level transceiver
CAN bit rate| 125 kbps
Display| 20×4 character LCD
Temperature sensor| DS18B20
Fuel sensor| Analog fuel-level input
Indicator outputs| 8 active-low LEDs
Switch inputs| EINT0 and EINT1
Communication bus| CANH and CANL

Software and Development Tools

Tool / Technology| Purpose
Embedded C| Firmware development
Keil µVision| Project configuration, compilation and debugging
LPC2129 peripheral registers| Hardware peripheral configuration
CAN protocol| Inter-node communication
1-Wire protocol| Temperature sensor communication

---

📂 Repository Structure

The repository contains the firmware source, headers, Keil project files and generated firmware artifacts.

can_project/
│
├── README.md
├── can_project.zip
│
├── src/
│   ├── main_node.c
│   ├── fuel.c
│   ├── indicator.c
│   ├── can.c
│   ├── adc.c
│   ├── eint.c
│   ├── ds18b20.c
│   ├── lcd.c
│   ├── delay.c
│   ├── pin_connect_block.c
│   └── startup.s
│
├── include/
│   ├── can.h
│   ├── can_defines.h
│   ├── adc.h
│   ├── adc_defines.h
│   ├── eint.h
│   ├── ds18b20.h
│   ├── lcd.h
│   ├── lcd_defines.h
│   ├── delay.h
│   ├── pin_connect_block.h
│   └── types.h
│
├── keil_project/
│   └── Keil project and scatter files
│
└── firmware/
    ├── can_project.hex
    ├── fuel_project.hex
    └── indicator_project.hex

The tree above is a logical overview. Confirm exact filenames and directory names against the current GitHub repository before publishing.

Project Archive

"Download the project ZIP" (can_project.zip)

---

🖼️ Hardware Demonstration

The following photographs document the physical implementation of the individual nodes and the complete system.

<details>
<summary><b>🖥️ Main Node — LCD Display and CAN Monitoring</b></summary><p align="center">
  <img width="90%" alt="Main Node Hardware" src="https://github.com/user-attachments/assets/46a5d09b-d5a4-4c97-92d5-bf2456c83504" />
</p>The Main Node receives fuel information, reads temperature and displays available monitoring information on the 20×4 LCD.

</details><details>
<summary><b>⛽ Fuel Node — ADC and Fuel Monitoring</b></summary><p align="center">
  <img width="90%" alt="Fuel Node Hardware" src="https://github.com/user-attachments/assets/92150ff3-3f8e-45a6-afbb-6fee21e92dc6" />
</p>The Fuel Node reads the analog fuel sensor and transmits the calculated fuel percentage over CAN.

</details><details>
<summary><b>🚦 Indicator Node — Directional LED Sequences</b></summary><p align="center">
  <img width="90%" alt="Indicator Node Hardware" src="https://github.com/user-attachments/assets/fcf48f6b-04a7-41f5-9e58-fc3b1bb6de7f" />
</p>The Indicator Node receives CAN commands and controls eight active-low LEDs to generate directional sequences.

</details><details>
<summary><b>🔧 Complete Three-Node Hardware Implementation</b></summary><p align="center">
  <img width="95%" alt="Complete Three Node CAN Hardware" src="https://github.com/user-attachments/assets/7502c03f-cf1c-496c-8fba-0a07597ed832" />
</p>The complete physical prototype consists of three LPC2129 nodes connected through a common CAN communication network.

</details>🎥 Project Demonstration Video

The project demonstration video showcases the physical prototype and its application-level operation.

Video: "Output Video.mp4"

"▶ View / Download Project Demonstration" (Output%20Video.mp4)

Ensure that "Output Video.mp4" is uploaded to the repository root for this link to work.

---

🧪 Testing and Verification

The following table describes the functional test cases for the project.

Test Case| Test Procedure| Expected Behaviour
Fuel sensor| Vary analog input| Fuel percentage changes
ADC conversion| Apply different input voltages| ADC reading changes accordingly
Fuel CAN message| Observe CAN ID 3| Fuel data transmitted in Data1
LCD display| Observe the LCD| Fuel and temperature information displayed
DS18B20| Connect temperature sensor| Temperature reading displayed
Left indicator| Activate left switch| Left LED sequence
Right indicator| Activate right switch| Right LED sequence
Both indicator flags| Set both flags to 1| All LEDs OFF
CAN communication| Verify bus and bitrate| Nodes exchange CAN messages

Verification status: The table lists the intended test procedures and expected outcomes. It should not be interpreted as proof that every test has been independently measured or verified. Add actual test observations, photographs or CAN logs as they become available.

---

🛠️ Build and Run

1. Clone or download the GitHub repository.
2. Extract "can_project.zip" if using the archive.
3. Open the corresponding Keil µVision project.
4. Select the appropriate target for the Main, Fuel or Indicator Node.
5. Build each firmware image separately.
6. Program each LPC2129 with its corresponding firmware.
7. Connect CANH, CANL and common GND through the CAN transceivers.
8. Verify that all three nodes use the same CAN bit rate.
9. Power the hardware and observe the LCD, fuel input and indicator sequences.

Important: Verify the firmware-to-node mapping and the actual HEX file contents before programming. Do not assume that similarly named HEX files are necessarily different builds.

---

🔍 Troubleshooting

Problem| Possible Checks
CAN communication not working| CANH/CANL, transceiver supply, common ground, termination and bit rate
Fuel percentage not updating| P0.28/AIN1, ADC configuration, calibration and CAN ID
Temperature not displayed| DS18B20 wiring, P0.20 and 1-Wire timing
LCD not displaying| LCD wiring, initialization sequence and pin configuration
Indicator LEDs not responding| CAN ID 1, payload flags, active-low logic and GPIO configuration
CAN transmission appears stuck| CAN controller status, acknowledgement and physical bus connection

---

🚀 Future Improvements

The following improvements can make the prototype more robust and closer to production-style automotive embedded software:

- Add CAN transmission timeouts and error recovery.
- Implement non-blocking LED sequences.
- Improve ADC input validation and filtering.
- Add CAN receive validation and communication fault detection.
- Improve switch debouncing and interrupt handling.
- Add watchdog-based recovery.
- Add periodic sensor reporting with controlled CAN bus loading.
- Record actual CAN frames and test results.
- Add a diagnostic mode for communication and sensor failures.
- Explore an optional ESP32 telemetry gateway and browser dashboard.

---

🎓 Technical Skills Demonstrated

Domain| Skills
Microcontrollers| LPC2129 ARM7TDMI-S
Programming| Embedded C
Communication| CAN protocol and multi-node architecture
Sensors| ADC-based fuel sensing and DS18B20
Interrupts| EINT0 and EINT1
Display| 20×4 LCD interfacing
GPIO| Active-low LED control
Development| Keil µVision
Firmware| Peripheral drivers, register-level programming and debugging

---

📚 Technical References

- "NXP LPC2129 Datasheet" (https://www.nxp.com/docs/en/data-sheet/LPC2109_2119_2129.pdf)
- "Microchip MCP2551 Datasheet" (https://ww1.microchip.com/downloads/en/DeviceDoc/21667E.pdf)
- "Microchip MCP2551 Product Information" (https://www.microchip.com/en-us/product/MCP2551)

---

<div align="center">👩‍💻 Project Creator

Keerthana Tabjul

Embedded Software Engineer | ARM7 | Embedded C | CAN Protocol | Automotive Embedded Systems

"GitHub Repository" (https://github.com/keerthanatabjul-hub/can_project)

Building practical embedded systems through hardware, firmware and communication protocols.

</div>
