CAN ENABLED DRIVER INFO & MONITOR PANEL
=========================================

1. PROJECT OVERVIEW
-------------------
This project implements a CAN-based vehicle monitoring system using LPC2129
microcontrollers. The system is divided into three nodes:

1) Main Node
   - Displays vehicle information on a 20x4 LCD.
   - Reads temperature from a DS18B20 sensor.
   - Receives fuel level over CAN.
   - Reads left/right indicator switches using external interrupts.
   - Sends indicator commands over CAN.

2) Fuel Node
   - Reads the fuel sensor using the LPC2129 ADC.
   - Converts the analog voltage into a fuel percentage from 0% to 100%.
   - Transmits the fuel percentage to the Main Node through CAN.

3) Indicator Node
   - Receives left/right indicator commands from the Main Node through CAN.
   - Drives eight LEDs to create left and right sequential indicator patterns.


2. HARDWARE / SOFTWARE
----------------------
Microcontroller : LPC2129 (ARM7TDMI-S)
Communication   : CAN1
CAN Bit Rate    : 125 kbps
Display         : 20x4 character LCD
Temperature     : DS18B20
Fuel Input      : Analog fuel-level sensor
Indicators      : 8 LEDs
IDE / Toolchain : Keil uVision


3. CAN MESSAGE ASSIGNMENT
-------------------------
CAN ID 1 - Indicator command
  Data1 = Left indicator state
  Data2 = Right indicator state

  Data1  Data2   Operation
    0      0     Indicators OFF
    1      0     Left indicator
    0      1     Right indicator
    1      1     Both treated as OFF in the current indicator-node logic

CAN ID 3 - Fuel information
  Data1 = Fuel percentage (0 to 100)


4. CAN BUS CONNECTION
---------------------
Connect all CAN nodes as follows:

  Main Node H1  -------- Fuel Node H1 -------- Indicator Node H1
  Main Node L1  -------- Fuel Node L1 -------- Indicator Node L1
  Main Node GND -------- Fuel Node GND ------- Indicator Node GND

Important:
- H1 must be connected to H1.
- L1 must be connected to L1.
- All boards must share a common GND.
- All nodes must use the same CAN bit rate.
- Proper CAN termination should be used at the two physical ends of the bus
  (normally 120 ohm at each end).


5. MAIN NODE
------------
Source file: main_node.c

Main features:
- Initializes CAN1, LCD, EINT0 and EINT1.
- Displays the title:
    "CAN ENABLED DRIVER INFO & MONITOR PANEL"
- Displays:
    Vehicle monitor title
    Temperature
    Fuel percentage and fuel bar
    Left/right indicator symbols
- Receives fuel data when CAN ID == 3.
- Sends indicator data using CAN ID == 1.

Temperature:
- DS18B20 data pin: P0.20
- Temperature is shown on the LCD with a degree symbol.

External interrupts:
- EINT0 controls one indicator flag.
- EINT1 controls the other indicator flag.
- Each interrupt toggles its corresponding flag.

LCD:
- 8-bit data interface uses P0.0 to P0.7.
- RS = P0.8
- RW = P0.9
- EN = P0.10

The LCD code uses the common 20x4 DDRAM addresses:
- Line 1: 0x80
- Line 2: 0xC0
- Line 3: 0x94
- Line 4: 0xD4


6. FUEL NODE
------------
Source file: fuel.c

ADC input:
- ADC channel: CH1
- LPC2129 ADC pin: P0.28 / AIN1

Fuel calibration used in the current code:
- Minimum voltage = 0.45 V
- Maximum voltage = 2.10 V

Fuel percentage calculation:
- eAR <= 0.45 V  -> 0%
- eAR >= 2.10 V  -> 100%
- Between these limits:

  Fuel % = ((eAR - 0.45) / (2.10 - 0.45)) x 100

The calculated fuel percentage is stored in "val" and transmitted as:

  CAN ID   = 3
  Data1    = val

ADC conversion:
  eAR = (3.3 / 1023) x ADC_value

The ADC is 10-bit, therefore ADC values range from 0 to 1023.

Note:
The values 0.45 V and 2.10 V are calibration values and should match the
actual minimum and maximum voltages measured from the fuel sensor.


7. INDICATOR NODE
-----------------
Source file: indicator.c

The indicator node waits for CAN ID 1.

Received data:
- Data1 -> left indicator state (ls)
- Data2 -> right indicator state (rs)

LED outputs:
- P0.0 to P0.7
- LEDs are controlled as active-low in the current code.

Left indication:
  Data1 = 1, Data2 = 0
  LED sequence runs from LED0 to LED7.

Right indication:
  Data1 = 0, Data2 = 1
  LED sequence runs from LED7 to LED0.

OFF:
  Data1 = 0, Data2 = 0
  All LEDs are turned OFF.

In the current code Data1 = 1 and Data2 = 1 also turns all LEDs OFF.


8. IMPORTANT SOURCE FILES
-------------------------
main_node.c              Main monitoring/display node
fuel.c                   Fuel-sensor CAN transmitter
indicator.c              Indicator CAN receiver
can.c / can.h            CAN1 initialization, transmit and receive
can_defines.h            CAN bit timing and CAN register definitions
adc.c / adc.h            ADC initialization and ADC read function
adc_defines.h            ADC channel and clock definitions
lcd.c / lcd.h            LCD driver
lcd_defines.h            LCD pin definitions
ds18b20.c / ds18b20.h    DS18B20 1-Wire temperature driver
eint.c / eint.h          External interrupt handling
delay.c / delay.h        Software delay functions
pin_connect_block.c/.h   Pin configuration helper
pin_function_defines.h   Pin/function definitions
Startup.s                LPC2129 startup code
types.h                  Project data types


9. BUILD / PROGRAMMING
----------------------
Keil project file:
  can_project.uvproj

Generated program files already present in the project include:
  can_project.hex
  fuel_project.hex
  indicator_project.hex

Typical programming arrangement:
- Main-node LPC2129      -> main-node/can_project HEX
- Fuel-node LPC2129      -> fuel_project.hex
- Indicator-node LPC2129 -> indicator_project.hex

After programming:
1. Power all nodes.
2. Connect H1-to-H1, L1-to-L1 and GND-to-GND.
3. Move the fuel sensor and verify the fuel percentage changes on the main LCD.
4. Operate the left/right indicator switches and verify the LED sequences.
5. Verify the DS18B20 temperature value is displayed on the main LCD.


10. TEST PROCEDURE
------------------
Fuel test:
1. Connect the fuel-sensor output to P0.28/AIN1 of the fuel node.
2. Move the fuel float from minimum to maximum.
3. Check that the calculated value changes from approximately 0% to 100%.
4. Check that the Main Node receives CAN ID 3 and updates the fuel display.

Indicator test:
1. Trigger the left-indicator input.
2. Main Node should send CAN ID 1 with Data1=1 and Data2=0.
3. Indicator Node should sequence LEDs from LED0 to LED7.
4. Trigger the right-indicator input.
5. Main Node should send CAN ID 1 with Data1=0 and Data2=1.
6. Indicator Node should sequence LEDs from LED7 to LED0.

Temperature test:
1. Connect DS18B20 DQ to P0.20.
2. Provide the required pull-up resistor on the 1-Wire data line.
3. Verify the temperature is shown on the LCD.


11. TROUBLESHOOTING
-------------------
CAN transmission does not work:
- Verify H1-to-H1 and L1-to-L1.
- Verify common GND between all nodes.
- Verify all nodes are powered.
- Verify all nodes use 125 kbps.
- Verify CAN termination.
- Check that the receiving node is running and initialized.

Fuel value does not appear:
- Verify P0.28/AIN1 connection.
- Check ADC value (AdcDval) and equivalent analog reading (eAR).
- Verify Fuel Node transmits CAN ID 3.
- Verify Main Node calls Init_CAN1() and receives ID 3.

Indicator does not operate:
- Verify Main Node sends CAN ID 1.
- Verify Indicator Node receives ID 1.
- Verify Data1/Data2 combinations.
- Verify LED connections P0.0 to P0.7.

CAN transmit function appears to stop:
- Check the CAN physical wiring and common ground first.
- CAN1_Tx() waits for transmit status, so a CAN bus problem can prevent the
  function from returning as expected.


12. CURRENT PROJECT NOTES
-------------------------
- Fuel Node currently sets DLC=4 even though the application uses Data1 for the
  fuel percentage. A DLC matching the intended payload can be used if the code
  is revised later.
- Main Node currently sets DLC=8 for the indicator frame even though its
  application information is carried in Data1 and Data2.
- These notes describe the uploaded source as it currently exists; no source
  code has been modified by this README.


Project:
CAN Enabled Driver Info & Monitor Panel

Platform:
LPC2129 / ARM7TDMI-S
