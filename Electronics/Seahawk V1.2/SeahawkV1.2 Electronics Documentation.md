# **Circuit Documentation**

## **1\. Circuit Summary**

This circuit is a battery-powered multi-motor system containing:

> * One battery supplying three electronic speed controllers (ESCs).  
> * Three brushless DC (BLDC) motors, each driven by one ESC.  
> * An Arduino Mega 2560 R3 used as the control and sensor-processing controller.  
> * Three ESC control signals connected to Arduino PWM-capable pins.  
> * An MPU6050 inertial measurement unit connected to the Arduino through I²C.  
> * A turbidity sensor connected to analog input A0.  
> * A CCTV infrared LED board powered through a rocker switch.  
> * An LM2596 buck converter intended to provide a lower-voltage supply.  
> * An Ethernet Pro board connected to the Arduino through the SPI interface.  
> * A RunCam Thumb Pro connected to one twisted-pair cable.  
> * Two 200 Ω resistors used as I²C pull-up resistors.

No microcontroller code was supplied, so the code section documents the absence of firmware rather than describing program behavior.  
**Important electrical concerns**

> 1. The battery voltage and current rating are not specified. These values must be compatible with the ESCs, motors, buck converter, and infrared LED board.  
> 2. The 5 V outputs from all four listed ESC connections are tied together, including the 5 V output of the ESC whose motor is not connected in the net list. Parallel ESC BEC outputs can conflict and may damage the ESCs or create excessive current. Normally, only one BEC output should power the Arduino, or the BEC outputs should be isolated.  
> 3. The LM2596 output is connected to the Arduino \+3V3 pin. The actual adjusted output voltage must be exactly suitable for that pin. An LM2596 must not be connected to a 3.3 V rail unless it has been correctly adjusted and verified with a meter.  
> 4. The MPU6050 pin names are generic (pin1 through pin4), so the actual device-pin functions must be confirmed before assembly.  
> 5. The RunCam RX and TX connections are labeled as can\_L and can\_H, but no CAN transceiver is present. A direct UART connection or CAN connection should not be assumed from these labels.  
> 6. Several component pins are not connected according to the supplied exhaustive net list.

## ---

**2\. Component List**

### **Power and Switching**

> * **Battery** — Provides the main DC supply.  
> * **Switch Push On Off 16mm** — Connects the battery positive terminal to the main positive power bus through its \+ and C terminals.  
> * **Rocker Switch (SPST)** — Controls power to the infrared LED board.  
> * **Step-down buck converter LM2596** — Converts the battery voltage to a lower regulated voltage.

### **Motor Drive**

> * **Three Electronic Speed Controllers (ESCs)** — Receive PWM throttle commands from the Arduino and drive the BLDC motors.  
> * **Three BLDC motors** — Three-phase motors driven by the ESC phase outputs.

### **Controller and Sensors**

> * **Arduino Mega 2560 R3** — Main controller.  
> * **MPU6050** — I²C accelerometer and gyroscope module.  
> * **Turbidity sensor** — Provides an analog signal proportional to turbidity.  
> * **Two 200 Ω resistors** — Connected as pull-ups on the I²C clock and data lines.

### **Communications and Video**

> * **Ethernet Pro** — Connected to the Arduino SPI interface.  
> * **RunCam Thumb Pro** — Provides RX and TX connections.  
> * **Two twisted-pair wire components** — One is used in the RunCam connection; the other has no connections in the supplied net list.  
> * **RJ45 Cat6 T568 connector** — No connections are specified in the supplied net list.

### **Lighting**

> * **CCTV 36 IR LED board** — Powered from the battery through the rocker switch.

## ---

**3\. Component Wiring Details**

### **Battery**

> * VCC connects to:  
  * Push switch \+.  
> * GND connects to the common ground net, including:  
  * All three ESC Battery GND terminals.  
  * All three ESC GND out terminals.  
  * Turbidity sensor Gnd.  
  * CCTV IR LED board GND.  
  * LM2596 In \-ve.  
  * MPU6050 pin2.  
  * Arduino Mega GND.

The battery positive terminal does not connect directly to the ESC battery-positive terminals. Instead, the supplied net list routes battery positive through the push switch.

### ---

**Push On/Off Switch**

> * \+ connects to the battery VCC.  
> * C connects to:  
  * All three ESC Battery VCC terminals.  
  * LM2596 in \+ve.  
  * Rocker switch terminal 2\.

The NC, NO, and \- terminals are not connected.

### ---

**Rocker Switch**

> * Terminal 2 connects to the switched battery-positive bus.  
> * Terminal 1 connects to the CCTV IR LED board 12V input.

This switch controls the infrared LED board independently of the motor ESC signal connections, although it shares the main battery supply.

### ---

**Step-Down Buck Converter LM2596**

> * in \+ve connects to the switched battery-positive bus.  
> * In \-ve connects to the common ground net.  
> * out \+ve connects to the Arduino Mega \+3V3 pin.  
> * out \-ve connects to the Arduino Mega GND pin.

The converter output voltage must be adjusted and verified before connecting it to the Arduino. The supplied wiring does not connect the buck converter output to the Arduino \+ 5VCC pin.

### ---

**Electronic Speed Controller 1**

> * Battery VCC connects to the switched battery-positive bus.  
> * Battery GND connects to common ground.  
> * 5v out connects to the shared 5 V net.  
> * GND out connects to common ground.  
> * Signal connects to Arduino Mega D5 (PWM).  
> * Motor outputs:  
  * M1 connects to BLDC motor 1 Wire C.  
  * M2 connects to BLDC motor 1 Wire B.  
  * M3 connects to BLDC motor 1 Wire A.

### ---

**Electronic Speed Controller 2**

> * Battery VCC connects to the switched battery-positive bus.  
> * Battery GND connects to common ground.  
> * 5v out connects to the shared 5 V net.  
> * GND out connects to common ground.  
> * Signal connects to Arduino Mega D6 (PWM).  
> * Motor outputs:  
  * M1 connects to BLDC motor 2 Phase 1\.  
  * M2 connects to BLDC motor 2 Phase 2\.  
  * M3 connects to BLDC motor 2 Phase 3\.

### ---

**Electronic Speed Controller 3**

> * Battery VCC connects to the switched battery-positive bus.  
> * Battery GND connects to common ground.  
> * 5v out connects to the shared 5 V net.  
> * GND out connects to common ground.  
> * Signal connects to Arduino Mega D9 (PWM).  
> * Motor outputs:  
  * M1 connects to BLDC motor 3 Phase 1\.  
  * M2 connects to BLDC motor 3 Phase 2\.  
  * M3 connects to BLDC motor 3 Phase 3\.

### ---

**Electronic Speed Controller 4**

A fourth ESC is present in the component list.

> * Battery VCC connects to the switched battery-positive bus.  
> * Battery GND connects to common ground.  
> * 5v out connects to the shared 5 V net.  
> * GND out connects to common ground.  
> * Signal connects to Arduino Mega D11 (PWM).

No motor is connected to this ESC in the supplied net list. Its M1, M2, and M3 outputs are therefore unconnected.  
The parts list contains four ESCs but only three BLDC motors. The fourth ESC may be intentional as a spare or may indicate an incomplete motor connection.

### ---

**BLDC Motor 1**

> * Wire A connects to ESC 1 M3.  
> * Wire B connects to ESC 1 M2.  
> * Wire C connects to ESC 1 M1.

### ---

**BLDC Motor 2**

> * Wire A connects to ESC 2 M3.  
> * Wire B connects to ESC 2 M2.  
> * Wire C connects to ESC 2 M1.

### ---

**BLDC Motor 3**

> * Phase 1 connects to ESC 3 M1.  
> * Phase 2 connects to ESC 3 M2.  
> * Phase 3 connects to ESC 3 M3.

### ---

**Arduino Mega 2560 R3**

#### **Power**

> * \+ 5VCC connects to the shared ESC BEC 5 V net.  
> * GND connects to common ground.  
> * \+3V3 connects to the LM2596 out \+ve.

#### **Motor control**

> * D5 (PWM) connects to ESC 1 Signal.  
> * D6 (PWM) connects to ESC 2 Signal.  
> * D9 (PWM) connects to ESC 3 Signal.  
> * D11 (PWM) connects to ESC 4 Signal.

#### **I²C sensor interface**

> * D20 (SDA) connects to:  
  * MPU6050 pin4.  
  * One 200 Ω resistor.  
> * D21 (SCL) connects to:  
  * MPU6050 pin3.  
  * The other 200 Ω resistor.

#### **Analog sensor interface**

> * A0 connects to the turbidity sensor A0.

#### **SPI interface**

The following Ethernet Pro connections are made to the Arduino ICSP header:

> * Ethernet Pro MISO → Arduino ICSP port MISO.  
> * Ethernet Pro MOSI → Arduino ICSP port MOSI.  
> * Ethernet Pro SCLK → Arduino ICSP port SCK.  
> * Ethernet Pro 5V → Arduino ICSP port \+VCC.  
> * Ethernet Pro GND → Arduino ICSP port GND.  
> * Ethernet Pro RESET → Arduino ICSP port Reset.

The Ethernet Pro chip-select pin \*CS is not connected in the supplied net list. Ethernet communication will generally require a valid chip-select connection and suitable firmware configuration.

### ---

**MPU6050**

Only four MPU6050 pins are connected:

> * pin1 connects to the sensor supply net, together with:  
  * Turbidity sensor Vcc.  
  * Both resistor pin1 terminals.  
  * All ESC 5v out terminals.  
  * Arduino Mega \+ 5VCC.  
> * pin2 connects to common ground.  
> * pin3 connects to:  
  * One 200 Ω resistor pin2.  
  * Arduino Mega D21 (SCL).  
> * pin4 connects to:  
  * The other 200 Ω resistor pin2.  
  * Arduino Mega D20 (SDA).

pin5, pin6, pin7, and pin8 are not connected.  
The resistor value of 200 Ω is unusually low for I²C pull-ups and may cause excessive bus current. Typical values are often in the approximate range of แท 1 kΩ to 10 kΩ, depending on bus speed and capacitance. Confirm the required value for the MPU6050 and Arduino bus.

### ---

**Turbidity Sensor**

> * Vcc connects to the shared 5 V net.  
> * Gnd connects to common ground.  
> * A0 connects to Arduino Mega A0.

### ---

**Resistor 1 — 200 Ω**

> * pin1 connects to the shared 5 V net.  
> * pin2 connects to Arduino Mega D21 (SCL) and MPU6050 pin3.

### ---

**Resistor 2 — 200 Ω**

> * pin1 connects to the shared 5 V net.  
> * pin2 connects to Arduino Mega D20 (SDA) and MPU6050 pin4.

### ---

**Ethernet Pro**

> * MISO connects to Arduino ICSP port MISO.  
> * MOSI connects to Arduino ICSP port MOSI.  
> * SCLK connects to Arduino ICSP port SCK.  
> * 5V connects to Arduino ICSP port \+VCC.  
> * GND connects to Arduino ICSP port GND.  
> * RESET connects to Arduino ICSP port Reset.

The following Ethernet Pro pins are not connected:

> * AD0 through AD5.  
> * IO0 through IO9.  
> * \*CS.  
> * AREF.  
> * 3.3V.  
> * VIN.

### ---

**RunCam Thumb Pro**

> * TX connects to can\_H on one twisted-pair wire.  
> * RX connects to can\_L on the same twisted-pair wire.

No power or ground connection is specified for the RunCam.

### ---

**Twisted-Pair Wire 1**

> * can\_H connects to RunCam TX.  
> * can\_L connects to RunCam RX.

### ---

**Twisted-Pair Wire 2**

No connections are specified for this wire component.

### ---

**CCTV 36 IR LED Board**

> * 12V connects to rocker switch terminal 1\.  
> * GND connects to common ground.

The required supply voltage is listed as 12 V, but the battery voltage is not specified. Verify compatibility before powering the board.

### ---

**RJ45 Cat6 T568 Connector**

No pins are connected in the supplied net list:

> * 1 R1+  
> * 2 R1-  
> * 3 R2+  
> * 4 R2-  
> * 5 R3+  
> * 6 R3-  
> * 7 5V  
> * 8 GND

The connector is currently electrically unused.

## ---

**4\. Documented Code**

No microcontroller code was supplied.  
The Arduino Mega is connected to:

> * Four ESC signal inputs on PWM-capable pins D5, D6, D9, and D11.  
> * An MPU6050 on the I²C bus.  
> * A turbidity sensor on analog input A0.  
> * An Ethernet Pro board through SPI.  
> * The fourth ESC has no corresponding motor connection in the supplied wiring.

Firmware will likely need to provide:

> 1. ESC initialization and throttle safety handling.  
> 2. PWM or servo-style ESC control signals.  
> 3. MPU6050 initialization and I²C data acquisition.  
> 4. Turbidity sensor analog sampling and calibration.  
> 5. Ethernet Pro initialization, including assignment of an unused chip-select pin.  
> 6. Fault handling for sensor, communication, and ESC failures.  
> 7. A startup sequence that keeps all ESC outputs at minimum throttle until the system is explicitly armed.

Because no code was provided, no specific pin initialization, control algorithm, communication protocol, or sensor calibration behavior can be documented.