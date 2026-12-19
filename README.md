# ECE 528/L Lab 5 - Light Detection

**California State University, Northridge**
**ECE 528/L: Robotics and Embedded Systems with Lab**
**Authors:** Jose Flores and Erendira Miranda
**Fall 2026**

## Project Overview

This lab interfaces the OPT3001 ambient light sensor on the TI BP-BASSENSORSMKII BoosterPack with the MSP432P401R LaunchPad. The MSP432 communicates with the sensor through the EUSCI_B1 I2C peripheral and converts the sensor result into a lux measurement.

The measured light intensity controls the TI-RSLK MAX drive motors. Low light stops the robot. As the light level increases, the motor duty cycle increases gradually, with a maximum duty cycle of 70%.

## Objectives

- Configure EUSCI_B1 for I2C master communication.
- Communicate with the OPT3001 using its 7-bit I2C address.
- Initialize the OPT3001 configuration and read its result register.
- Convert the OPT3001 exponent and result fields into lux.
- Use a periodic Timer_A1 interrupt to update motor behavior.
- Verify the I2C transaction and 400 kHz clock using an oscilloscope.

## Hardware

| Component | Purpose |
|---|---|
| MSP432P401R LaunchPad | Microcontroller and I2C master |
| TI-RSLK MAX chassis | Mobile robot platform |
| BP-BASSENSORSMKII BoosterPack | OPT3001 ambient light sensor |
| OPT3001 | Digital light measurement in lux |
| USB-A to Micro-USB cable | Programming and UART terminal |
| Oscilloscope | I2C signal and frequency verification |

## Wiring

The BP-BASSENSORSMKII BoosterPack is installed directly on the LaunchPad. For the oscilloscope verification, the connections are:

| Oscilloscope channel | MSP432 pin | Signal |
|---|---|---|
| CH1 | P6.5 | I2C SCL |
| CH2 | P6.4 | I2C SDA |
| CH3 | P8.0 | Initialization debug signal |
| Ground | GND | Common ground |

The OPT3001 driver uses P4.5 for sensor power, P4.2 for the open-drain interrupt line, P6.4 for SDA, and P6.5 for SCL. The sensor address is 0x44 with ADDR connected to ground.

## Software Structure

```text
ece528L_light_detection/
└── Light_Detection/
    ├── main.c
    ├── inc/
    │   ├── EUSCI_B1_I2C.h
    │   ├── OPT3001.h
    │   ├── Motor.h
    │   └── timer and hardware headers
    ├── src/
    │   ├── EUSCI_B1_I2C.c
    │   ├── OPT3001.c
    │   ├── Motor.c
    │   ├── Timer_A0_PWM.c
    │   ├── Timer_A1_Interrupt.c
    │   └── supporting drivers
    ├── .project
    ├── .cproject
    └── msp432p401r.cmd
```

## Implementation

### I2C Driver

`EUSCI_B1_I2C.c` configures EUSCI_B1 as a single-master, 7-bit-address I2C controller using SMCLK. The BRW value is 30, which produces an expected 400 kHz SCL clock from a 12 MHz SMCLK source. The driver supports single-byte and multi-byte transmit and receive operations.

### OPT3001 Driver

`OPT3001.c` powers and configures the sensor for automatic full-scale operation and continuous conversion. The conversion time is set to 100 ms. The result register is read as two bytes and interpreted using:

```text
lux = 0.01 * 2^Exponent * Result
```

### Light-to-Motor Algorithm

The controller uses the following thresholds:

- Below 500 lux: motors stop.
- From 500 to 5,000 lux: motors run at a 25% duty cycle.
- Above 5,000 lux: duty cycle increases linearly with light intensity.
- At 50,000 lux and above: duty cycle is limited to 70%.

The left and right motors use the same duty cycle. Timer_A1 calls `Controller_1` at 1 kHz, while the main loop samples the light sensor every 100 ms.

## Build and Run

1. Fork this repository into your GitHub account.
2. Clone your fork using the SSH link from GitHub.
3. Import the `Light_Detection` CCS project.
4. Connect the BP-BASSENSORSMKII BoosterPack and install the chassis batteries.
5. Connect the MSP432 to the computer with the USB cable.
6. Build the project in Code Composer Studio.
7. Load and run the generated `.out` file on the MSP432.
8. Open the Application/User UART terminal at 115200 baud, 8 data bits, no parity, and 1 stop bit.
9. Shine a flashlight on the OPT3001 and observe the lux values and motor response.

## Verification and Results

- The UART terminal displayed the OPT3001 exponent, mantissa, and calculated lux value.
- The lux value increased when a flashlight was moved closer to the sensor.
- The motors remained stopped at low light levels.
- The motors moved forward when the light level exceeded the start threshold.
- The motor duty cycle increased with light intensity and remained below the 70% limit.
- The I2C transaction used the OPT3001 7-bit address 0x44.
- The measured SCL frequency was approximately 400 kHz.
- The oscilloscope debug signal on P8.0 identified the OPT3001 initialization transaction.

## Demonstration Video

[Watch the Lab 5 light-detection demonstration](https://youtu.be/tU24wyXimlo)

The demonstration shows the light sensor response and the robot motor behavior as the light intensity changes.

## Post-Lab Questions

### 1. What happens if the pull-up resistors are significantly increased?

Increasing the pull-up resistance makes the rising edges of SCL and SDA slower because the bus capacitance takes longer to charge. The signals can become rounded, fail to reach a valid logic-high level within the required time, and cause communication errors. A larger resistance also reduces the maximum reliable I2C clock frequency.

### 2. How can multiple devices use the same I2C bus?

All devices share the SCL and SDA lines, but each peripheral has a unique 7-bit address. The master places the selected device address on the bus at the beginning of a transaction. The device with the matching address acknowledges and participates, while the other devices ignore the transaction.

### 3. What are advantages and disadvantages of I2C?

Advantages:

1. It uses only two signal wires regardless of the number of peripherals.
2. Multiple devices can share the same bus through unique addresses.
3. It supports acknowledgement, repeated starts, and master-controlled communication.

Disadvantages:

1. It is slower than SPI for high-throughput data transfers.
2. Pull-up resistors and bus capacitance limit speed and cable length.
3. Address conflicts can occur when two devices use the same fixed address.

### 4. What was the measured SCL frequency?

The measured SCL frequency was approximately 400 kHz, which matches the expected software configuration. Any small difference is caused by the clock divider resolution, oscillator tolerance, oscilloscope cursor placement, and probe or wiring capacitance.

## Repository Contents

- Complete Code Composer Studio project.
- MSP432 startup and linker files.
- EUSCI_B1 I2C driver.
- OPT3001 sensor driver.
- Motor PWM and timer drivers.
- Main light-detection application.
- Hardware and configuration header files.
- Lab demonstration video link.

## Authors

**Jose Flores and Erendira Miranda**
California State University, Northridge
ECE 528/L - Robotics and Embedded Systems with Lab
