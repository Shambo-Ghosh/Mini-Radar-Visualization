# Pin Mapping & Logic Level Guide

This document provides a highly detailed mapping of the connections between the **ESP32 DevKit V1**, the **HC-SR04 Ultrasonic Sensor**, and the **SG90 Servo Motor**, along with the electrical design calculations for safe 3.3V logic interfacing.

---

## 1. Pin Mapping Table

| Component | Component Pin | ESP32 GPIO / Pin | Signal Type | Electrical Specification | Note |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **HC-SR04** | VCC | `VIN` (or `5V`) | Power (Input) | 5.0V DC | Requires 5V for full ultrasonic transducer performance |
| **HC-SR04** | GND | `GND` | Ground | 0V | Common ground reference |
| **HC-SR04** | TRIG | `GPIO 12` (D12) | Digital Output | 3.3V Logic | Direct connection (HC-SR04 trigger reads 3.3V as HIGH) |
| **HC-SR04** | ECHO | `GPIO 14` (D14) | Digital Input | 2.5V Logic (Shifted) | **Must connect via Voltage Divider** (5V to 2.5V) |
| **SG90 Servo**| VCC | `VIN` (or `5V`) | Power (Input) | 4.8V – 6.0V DC | Powered from USB 5V rail |
| **SG90 Servo**| GND | `GND` | Ground | 0V | Common ground reference |
| **SG90 Servo**| PWM | `GPIO 13` (D13) | PWM Output | 3.3V Logic | Direct connection (SG90 reads 3.3V PWM as valid) |

---

## 2. Electrical Design: Voltage Divider on ECHO Pin

The **HC-SR04** operates strictly on a **5V voltage rail**. When its receiver registers the returning ultrasonic echo, it pulls its `ECHO` pin **HIGH to 5V**.

However, the **ESP32 DevKit V1 is NOT 5V tolerant**; its GPIO pins are rated for a maximum input voltage of **3.3V** ($V_{DD}$). Exposing a GPIO directly to a 5V signal can cause:
1. Internal electrostatic discharge (ESD) protection diode stress.
2. Permanent damage to the silicon chip (latch-up).
3. Over-current conditions resulting in logic read issues or board failure.

### Voltage Divider Calculation

To safely step down the 5V signal from the `ECHO` pin to a 3.3V-compliant logic level, we use a simple **two-resistor voltage divider** between the `ECHO` pin, ESP32 `GPIO 14`, and `GND`.

```text
               HC-SR04 ECHO Pin (5V Output)
                      |
                     [R1] (2kΩ Resistor)
                      |
                      +------> To ESP32 GPIO 14 (Sense Pin: 2.5V Input)
                      |
                     [R2] (2kΩ Resistor)
                      |
                     GND (0V)
```

The output voltage ($V_{out}$) flowing into `GPIO 14` is governed by Ohm's Law and the voltage divider formula:

$$V_{out} = V_{in} \cdot \left( \frac{R_2}{R_1 + R_2} \right)$$

Given our hardware details of $R_1 = 2\text{ k}\Omega$ and $R_2 = 2\text{ k}\Omega$:

$$V_{out} = 5.0\text{V} \cdot \left( \frac{2000}{2000 + 2000} \right)$$

$$V_{out} = 5.0\text{V} \cdot \left( \frac{2000}{4000} \right) = 5.0\text{V} \cdot 0.5 = 2.5\text{V}$$

### Logic Level Compatibility Analysis

- **ESP32 Logic HIGH Threshold ($V_{IH}$):** The ESP32 hardware datasheet specifies that a digital input is read as `HIGH` (logical 1) when the voltage is greater than $0.75 \cdot V_{DD}$.
  
  $$V_{IH(\text{min})} = 0.75 \cdot 3.3\text{V} = 2.475\text{V}$$
  
- **Result:** Our divided output voltage is $2.5\text{V}$, which comfortably satisfies:
  
  $$V_{out} (2.5\text{V}) > V_{IH(\text{min})} (2.475\text{V})$$

The 2.5V signal is recognized as a clean, noise-free logic `HIGH` by `GPIO 14`, while keeping the pin fully insulated from the dangerous 5V rail.

---

## 3. Power and Grounding Best Practices

1. **Common Ground:** Connect the `GND` lines of the ESP32, the HC-SR04, and the SG90 Servo together on the breadboard. Without a common ground reference, the control signals will fluctuate, causing jittery servo behavior and false distance spikes.
2. **USB Power Constraints:** A single SG90 Servo and HC-SR04 can be powered safely off the ESP32 `VIN` pin when connected to a standard computer USB 2.0/3.0 port (which supplies up to 500mA–900mA). If you experience brownouts (ESP32 resetting itself during sweeps), attach a external 5V regulator or power supply to the breadboard rails.
