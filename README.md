<div align="center">

# 🚘 CAN Enabled Driver Info & Monitor Panel
### CAN-Based Distributed Vehicle Monitoring System using LPC2129

**Automotive embedded systems • Multi-node CAN communication • Real-time vehicle information**

![LPC2129](https://img.shields.io/badge/ARM7-LPC2129-2563EB?style=for-the-badge)
![Embedded C](https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
![CAN](https://img.shields.io/badge/Protocol-CAN1-059669?style=for-the-badge)
![Keil](https://img.shields.io/badge/IDE-Keil%20%C2%B5Vision-F59E0B?style=for-the-badge)
![1-Wire](https://img.shields.io/badge/Sensor-DS18B20-9333EA?style=for-the-badge)

**3 CAN nodes · 125 kbps · 20×4 LCD · 8 sequential indicator LEDs**

[Overview](#-project-overview) • [Architecture](#-system-architecture) • [CAN Frames](#-can-message-assignment) • [Fuel Calculation](#-fuel-level-calculation) • [Testing](#-testing-and-verification)

</div>

---

## 📖 Project Overview

**CAN Enabled Driver Info & Monitor Panel** is a distributed automotive monitoring prototype implemented with **three LPC2129 (ARM7TDMI-S) microcontroller nodes** communicating through the **CAN1 controller at 125 kbps**.

The **Main Node** displays temperature, fuel percentage and indicator status on a 20×4 LCD. The **Fuel Node** measures an analog fuel-level signal through the on-chip ADC and sends the calculated percentage over CAN. The **Indicator Node** receives left/right commands and generates sequential patterns across eight active-low LEDs.

> **Repository status:** The currently published repository contains `README.md` and `can_project.zip`. The individual C, header, Keil and HEX files are described in the project documentation as contents of the project archive; they are not yet available as separate GitHub links. Live IoT monitoring and a browser dashboard are **not** implemented or claimed here.

## ✨ Implemented Features

| Feature | Implementation |
|---|---|
| Distributed monitoring | Three CAN-connected LPC2129 nodes |
| CAN communication | CAN1, common bus speed of 125 kbps |
| Temperature | DS18B20 1-Wire sensor connected to the Main Node |
| Fuel measurement | LPC2129 10-bit ADC, linear voltage-to-percentage calibration |
| Vehicle display | 20×4 character LCD with temperature, fuel and indicator states |
| Indicator inputs | EINT0 and EINT1 toggle left/right indicator flags |
| Indicator outputs | Eight active-low LEDs with directional sequences |
| Message filtering | Application behavior based on CAN identifiers 1 and 3 |
| Development | Embedded C and Keil µVision |

## 🏗️ System Architecture

```mermaid
flowchart TB
    TEMP[DS18B20 Temperature Sensor] -->|1-Wire, P0.20| MAIN
    SWITCH[Left / Right Switches] -->|EINT0 / EINT1| MAIN
    MAIN[Main Node: LPC2129] --> LCD[20x4 LCD]
    MAIN <-->|CAN1| BUS[Shared CAN Bus - 125 kbps]
    BUS <-->|CAN1| FUEL[Fuel Node: LPC2129]
    BUS <-->|CAN1| IND[Indicator Node: LPC2129]
    SENSOR[Analog Fuel-Level Sensor] -->|P0.28 / AIN1| FUEL
    IND -->|P0.0 to P0.7| LED[Eight Sequential Indicator LEDs]
    classDef node fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef input fill:#dbeafe,stroke:#2563eb,color:#1e3a8a
    classDef output fill:#fef3c7,stroke:#d97706,color:#78350f
    classDef network fill:#ede9fe,stroke:#7c3aed,color:#4c1d95
    class MAIN,FUEL,IND node
    class TEMP,SWITCH,SENSOR input
    class LCD,LED output
    class BUS network
```

### Logical CAN network

```text
  Main Node                  Fuel Node               Indicator Node
  LPC2129                    LPC2129                  LPC2129
     |                          |                         |
     +--------------------------+-------------------------+  CAN H
     +--------------------------+-------------------------+  CAN L
     +--------------------------+-------------------------+  GND

  CAN data rate: 125 kbps on all three nodes
  Bus termination: normally 120 Ω at each physical bus end
```

**Hardware note:** The LPC2129 contains a CAN controller, but a physical CAN bus typically requires a compatible external CAN transceiver per node. The exact transceiver model is **not identified in the published README** and therefore is not assumed here. H1/L1 above refer to the project-board CAN connections as documented.

## ⚙️ Working Principle

1. Initialize the node peripherals and CAN1 interfaces.
2. **Fuel Node:** sample the analog fuel sensor on ADC channel 1, convert the reading to a percentage and send CAN identifier **3**.
3. **Main Node:** receive CAN identifier **3**, update the LCD fuel percentage and fuel bar, and read the DS18B20 temperature.
4. Monitor the left/right switch inputs using **EINT0 / EINT1**; each interrupt toggles its respective flag.
5. Send indicator states from the Main Node using CAN identifier **1**.
6. **Indicator Node:** receive identifier **1** and display the matching eight-LED sequence, or switch all LEDs off.

### CAN communication flow

```mermaid
sequenceDiagram
    participant F as Fuel Node
    participant B as CAN Bus
    participant M as Main Node
    participant I as Indicator Node
    F->>B: ID 3 - fuel percentage in Data1
    B->>M: Receive ID 3
    M->>M: Update 20x4 LCD fuel display
    M->>M: Read DS18B20 temperature
    Note over M: EINT0 / EINT1 changes flags
    M->>B: ID 1 - left and right states
    B->>I: Receive ID 1
    I->>I: Perform directional LED sequence / OFF
```

## 📡 CAN Message Assignment

| CAN identifier | Sender | Receiver | Payload usage | Application purpose |
|---|---|---|---|---|
| **1 (`0x001`)** | Main Node | Indicator Node | `Data1` = left flag, `Data2` = right flag | Indicator command |
| **3 (`0x003`)** | Fuel Node | Main Node | `Data1` = fuel percentage, 0–100 | Fuel level reporting |

### Indicator command truth table

| Data1 (left) | Data2 (right) | Behavior in current Indicator Node code |
|:---:|:---:|---|
| 0 | 0 | All indicators OFF |
| 1 | 0 | Left sequence: LED0 → LED7 |
| 0 | 1 | Right sequence: LED7 → LED0 |
| 1 | 1 | Both treated as OFF |

> **Current source behavior, not a proposed change:** The documented Main Node transmits indicator frames with **DLC = 8**, although its application data is carried in `Data1` and `Data2`. The Fuel Node transmits its fuel frame with **DLC = 4**, although fuel percentage is stored in `Data1`. An eventual payload-format cleanup would require coordinated source and test changes; **this README does not change either DLC**.

## 🧩 Three-Node Implementation

### 🖥️ Main Node — Display and Indicator Control

**Source file documented in archive:** `main_node.c`

- Initializes **CAN1**, **20×4 LCD**, **EINT0** and **EINT1**.
- Reads **DS18B20** on **P0.20** through the 1-Wire interface.
- Displays the title, temperature, fuel percentage/bar and indicator symbols.
- Receives fuel messages when the CAN identifier is **3**.
- Sends the left/right indicator state in messages with identifier **1**.
- Uses interrupt-triggered flag toggling for the two indicator inputs.

**LCD connections**

| LCD signal | LPC2129 pin(s) |
|---|---|
| D0–D7 | P0.0–P0.7 |
| RS | P0.8 |
| RW | P0.9 |
| EN | P0.10 |

**20×4 LCD DDRAM start addresses:** line 1 `0x80`, line 2 `0xC0`, line 3 `0x94`, line 4 `0xD4`.

### ⛽ Fuel Node — ADC and CAN Transmission

**Source file documented in archive:** `fuel.c`

| Parameter | Documented value |
|---|---|
| ADC channel | CH1 |
| ADC input | P0.28 / AIN1 |
| ADC resolution | 10-bit (`0`–`1023`) |
| ADC reference in conversion formula | 3.3 V |
| Minimum calibrated fuel voltage | 0.45 V |
| Maximum calibrated fuel voltage | 2.10 V |
| CAN identifier | 3 (`0x003`) |
| Fuel value field | `Data1` |

### 🚦 Indicator Node — Directional LED Patterns

**Source file documented in archive:** `indicator.c`

- Receives CAN identifier **1**.
- Uses `Data1` as the left indicator flag (`ls`) and `Data2` as the right flag (`rs`).
- Drives **eight active-low LEDs** on **P0.0–P0.7**.
- Left: LED0 → LED7; right: LED7 → LED0.
- Both flags high, or both low, result in the OFF condition in the documented logic.

```mermaid
flowchart TD
    A[Receive CAN frame] --> B{CAN identifier = 1?}
    B -->|No| A
    B -->|Yes| C[Read Data1 and Data2]
    C --> D{Left = 1 and Right = 0?}
    D -->|Yes| E[Sequence LED0 to LED7]
    D -->|No| F{Left = 0 and Right = 1?}
    F -->|Yes| G[Sequence LED7 to LED0]
    F -->|No| H[All LEDs OFF]
    E --> A
    G --> A
    H --> A
```

## 📊 Fuel Level Calculation

The Fuel Node converts its **10-bit ADC** value to an equivalent analog voltage according to the documented firmware formula:

\[
V_{ADC} = \frac{3.3}{1023} \times ADC_{value}
\]

The calibrated fuel level is then:

\[
Fuel\;(\%) = \begin{cases}
0, & V_{ADC} \le 0.45\\
100, & V_{ADC} \ge 2.10\\
\dfrac{V_{ADC}-0.45}{2.10-0.45}\times100, & 0.45 < V_{ADC} < 2.10
\end{cases}
\]

| Sensor voltage | Expected calibrated fuel percentage (illustrative) |
|---:|---:|
| 0.45 V or lower | 0% |
| 0.8625 V | 25% |
| 1.275 V | 50% |
| 1.6875 V | 75% |
| 2.10 V or higher | 100% |

**Calibration caution:** 0.45 V and 2.10 V are the values currently documented for the project; a physical fuel sensor may require calibration against measured end points. Intermediate percentages above are calculated examples, **not independently measured test results**.

## 🔌 Hardware and Software

| Item | Specification / use |
|---|---|
| Microcontroller | Three LPC2129 ARM7TDMI-S units |
| CAN controller | LPC2129 CAN1 |
| CAN bit rate | 125 kbps |
| CAN physical connections | Board H1, L1 and shared GND |
| CAN termination | Normally two 120 Ω resistors, one at each bus end |
| LCD | 20×4 character LCD, 8-bit data interface |
| Temperature sensor | DS18B20, 1-Wire, P0.20 at Main Node |
| Fuel input | Analog sensor, P0.28 / AIN1 at Fuel Node |
| Indicator LEDs | Eight active-low outputs, P0.0–P0.7 |
| Development language | Embedded C |
| IDE / toolchain | Keil µVision |

## 📂 Repository Structure

**Actual currently published GitHub root:**

```text
can_project/
├── README.md
└── can_project.zip
```

**Download project archive:** [can_project.zip](can_project.zip)

The original project documentation identifies the following source and support files **inside the project package**. The GitHub repository does not currently expose these as standalone root-level files.

| Source file(s) named in original documentation | Purpose |
|---|---|
| `main_node.c` | Main monitoring and display node |
| `fuel.c` | Fuel measurement and CAN transmitter |
| `indicator.c` | CAN receiver and LED sequences |
| `can.c`, `can.h`, `can_defines.h` | CAN1 setup, TX/RX and register definitions |
| `adc.c`, `adc.h`, `adc_defines.h` | ADC interface and definitions |
| `lcd.c`, `lcd.h`, `lcd_defines.h` | LCD interface |
| `ds18b20.c`, `ds18b20.h` | Temperature sensor 1-Wire interface |
| `eint.c`, `eint.h` | External interrupts |
| `delay.c`, `delay.h` | Software delays |
| `pin_connect_block.c`, `pin_connect_block.h` | Pin configuration |
| `pin_function_defines.h` | Pin function definitions |
| `Startup.s`, `types.h` | Startup and project type declarations |
| `can_project.uvproj` | Keil project file |
| `can_project.hex` | Main-node HEX (as documented) |
| `fuel_project.hex` | Fuel-node HEX (as documented) |
| `indicator_project.hex` | Indicator-node HEX (as documented) |

**Next repository improvement:** Extract the ZIP locally and publish the three node sources, shared drivers, Keil project files and generated HEX files in a clear folder structure. Validate paths before replacing this archive-based inventory with clickable individual links.

## ▶️ Build and Run

1. Download [can_project.zip](can_project.zip) and extract it locally.
2. Locate and open the documented Keil project `can_project.uvproj` in **Keil µVision**.
3. Build or confirm the appropriate program images for each node.
4. Program the **Main Node** with `can_project.hex`, **Fuel Node** with `fuel_project.hex`, and **Indicator Node** with `indicator_project.hex`, after confirming the actual HEX paths inside the extracted archive.
5. Connect the CAN bus H1 to H1, L1 to L1 and share GND across all nodes. Use suitable physical-layer transceivers and termination.
6. Confirm that the three nodes use **125 kbps** and have appropriate power.
7. Change fuel sensor input; verify the LCD updates the fuel percentage and bar.
8. Toggle the left and right inputs; verify the corresponding eight-LED sequences.
9. Check that the Main Node displays the DS18B20 temperature.

> The exact archive subfolder names, Keil project targets and hardware wiring should be confirmed from the extracted project before programming. This is a reproduction guide based on existing project documentation, **not a claim of a fresh hardware test**.

## 🧪 Testing and Verification

| Test | Procedure | Expected behavior |
|---|---|---|
| Fuel sensor | Sweep analog sensor between its calibrated minimum and maximum | Main LCD changes approximately from 0% to 100% |
| Fuel CAN frame | Observe or inspect transmitted messages | CAN ID 3 carries fuel percentage in `Data1` |
| Left indicator | Trigger corresponding external interrupt | CAN ID 1 sends `Data1=1, Data2=0`; LEDs run 0 → 7 |
| Right indicator | Trigger corresponding external interrupt | CAN ID 1 sends `Data1=0, Data2=1`; LEDs run 7 → 0 |
| Both indicator flags | Set both flags to 1 | Indicator Node switches LEDs OFF in current logic |
| Temperature | Connect DS18B20 on P0.20 with required pull-up | LCD shows temperature |
| CAN wiring | Verify H1, L1, GND, supply and 125 kbps | Messages can be exchanged between nodes |

These are the **documented test procedures and expected outcomes**, not new measurements performed during README preparation.

## 🖼️ Project Demonstration

The repository does not currently contain a dedicated screenshots or demonstration video directory. Once real captures are available, useful gallery categories are:

<details>
<summary><b>📁 Main Node — LCD Display and CAN Monitoring</b></summary>

<table>
<tr>
<td width="40%" valign="middle">

<b>Main Node – LCD Display and CAN Monitoring</b>

<p>
The main node receives CAN messages from the other nodes
and displays the available system information on the LCD.
</p>

</td>
<td width="60%">

<img width="720" height="1600" alt="mainnode_hardware" src="https://github.com/user-attachments/assets/46a5d09b-d5a4-4c97-92d5-bf2456c83504" />




</td>
</tr>
</table>

</details>

<details>
<summary><b>📁 Fuel Node — ADC and CAN Transmission</b></summary>

<table>
<tr>
<td width="40%" valign="middle">

<b>Fuel Node – ADC and CAN Transmission</b>

<p>
Fuel sensor input is read through ADC and transmitted
to the other nodes using CAN communication.
</p>

</td>
<td width="60%">

<img width="720" height="1600" alt="fuel_hardware" src="https://github.com/user-attachments/assets/92150ff3-3f8e-45a6-afbb-6fee21e92dc6" />


</td>
</tr>
</table>

</details>

<details>
<summary><b>📁 Indicator Node — Left and Right Sequences</b></summary>

<table>
<tr>
<td width="40%" valign="middle">

<b>Indicator Node – Left and Right Sequences</b>

<p>
The indicator node demonstrates left and right indicator
sequences and their corresponding OFF state.
</p>

</td>
<td width="60%">

<img width="720" height="1600" alt="indicator_hardware" src="https://github.com/user-attachments/assets/fcf48f6b-04a7-41f5-9e58-fc3b1bb6de7f" />


</td>
</tr>
</table>

</details>

<details>
<summary><b>📁 Three-Node Physical Hardware Implementation</b></summary>
<br>

<table>
<tr>
<th>Demonstration</th>
<th>Preview</th>
</tr>

<tr>
<td>Complete Three-Node CAN Hardware Setup with Fuel Sensor and LCD Display</td>
<td>

<img width="720" height="1600" alt="can_hardware" src="https://github.com/user-attachments/assets/7502c03f-cf1c-496c-8fba-0a07597ed832" />


</td>
</tr>

</table>

<p>Physical hardware prototype using three LPC2129 development boards, CAN communication at 125 kbps, fuel float sensor, DS18B20 temperature sensor and 20x4 LCD.</p>

</details>

## 🔧 Troubleshooting

| Problem | Checks |
|---|---|
| No CAN transmission | CAN H/L connections, shared GND, matching 125 kbps, transceiver power and termination |
| Fuel percentage absent | P0.28/AIN1, ADC reading (`AdcDval`), voltage (`eAR`), ID 3 TX/RX and Main Node CAN initialization |
| LEDs not responding | ID 1 TX/RX, `Data1`/`Data2`, active-low output wiring P0.0–P0.7 |
| Temperature absent | DS18B20 DQ on P0.20, sensor supply, required 1-Wire pull-up and driver timing |
| CAN TX function appears stuck | Verify physical CAN bus and ACK reception; documented `CAN1_Tx()` waits for transmit status |

## 📝 Current Implementation Notes

- **Fuel Node DLC:** documented as `4` even though application information is carried in `Data1`.
- **Indicator command DLC:** documented as `8` even though application information is carried in `Data1` and `Data2`.
- **Both indicators asserted:** the documented Indicator Node treats `Data1=1, Data2=1` as OFF.
- **Physical CAN transceiver:** do not infer a specific model from the LPC2129 CAN controller; identify the actual part from the schematic or hardware before listing one.
- **Source availability:** project files are currently available through `can_project.zip`; archive contents have not been independently decoded and compiled as part of this documentation update.
- **No firmware changes:** this README documents the present project and does not modify CAN IDs, message layout, calculation or LED behavior.

## 🚀 Future Enhancements

- Extract and organize the node firmware into clearly named source directories.
- Add verified schematics, wiring photos, test captures and a short demonstration video.
- Add CAN bus error counters, timeout handling and robust receive validation.
- Review DLC/payload consistency across all nodes as a coordinated firmware update.
- Add an **optional** ESP32 CAN telemetry gateway and authenticated web dashboard, after confirming the required hardware interface and supported transport.
- Explore additional automotive signals, diagnostics and fault logging.

## 🎓 Learning Outcomes

CAN bus fundamentals, CAN identifiers and payloads, distributed embedded architecture, ARM7/LPC2129 peripherals, 10-bit ADC calibration, LCD interfacing, 1-Wire/DS18B20 temperature sensing, EINT0/EINT1 interrupt handling, GPIO-based LED sequencing, Keil µVision project development and multi-node troubleshooting.

---

<div align="center">

## ✨ Creator
**Keerthana Tabjul**  
ARM7 • Embedded C • CAN Protocol • Automotive Embedded Systems • Firmware Development

[View GitHub Repository](https://github.com/keerthanatabjul-hub/can_project)

*Turning automotive embedded concepts into working firmware prototypes.*

</div>
