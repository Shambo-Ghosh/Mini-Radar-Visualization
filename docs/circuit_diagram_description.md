# Text-Based Circuit Assembly Guide

This document provides a descriptive, step-by-step walkthrough to build the **Mini Radar Visualization System** on a standard half-size or full-size solderless breadboard. Following these steps will allow you to recreate the hardware setup perfectly without needing a graphical wiring diagram.

---

## 1. Breadboard Overview & Preparation

To prevent electrical shorts, perform all wiring while the ESP32 is **disconnected** from your computer's USB port.

### Component Placement:
1. **ESP32 DevKit V1:** Place the ESP32 micro-controller board near one end of the breadboard. Position it such that it spans across the central dividing channel (often called the *gutter* or *trench*). This ensures that pins on the left side of the ESP32 are electrically isolated from the pins on the right side.
2. **Breadboard Rails:**
   - Designate one outer long column as the **5V Power Rail** (we will connect this to `VIN` on the ESP32).
   - Designate the adjacent outer long column as the **Ground Rail (GND)** (we will connect this to a `GND` pin on the ESP32).

---

## 2. Power and Ground Wiring (Step-by-Step)

Create the common electrical framework first:
1. Connect a jumper wire from the **ESP32 `VIN` pin** (usually located on the bottom left/right of the board) to the designated **5V Power Rail** on the breadboard.
2. Connect a jumper wire from one of the **ESP32 `GND` pins** to the designated **Ground Rail (GND)** on the breadboard.

---

## 3. Connecting the HC-SR04 Ultrasonic Sensor

The HC-SR04 is mounted on the servo horn (described in Section 5). For breadboard connection, run flexible female-to-male jumper wires from the sensor to the breadboard:

1. **Power (VCC):** Connect a wire from the sensor's `VCC` pin to the **5V Power Rail**.
2. **Ground (GND):** Connect a wire from the sensor's `GND` pin to the **Ground Rail (GND)**.
3. **Trigger (TRIG):** Connect a wire from the sensor's `TRIG` pin directly to the row corresponding to **ESP32 `GPIO 12` (labeled D12)**.
4. **Echo Signal (ECHO) - Creating the Voltage Divider:**
   - Find an unused, empty terminal strip (5-hole row) on the breadboard. Let's call this **Row A**.
   - Find a second empty terminal strip row. Let's call this **Row B**.
   - Connect a wire from the sensor's **`ECHO` pin** to **Row A**.
   - Plug one end of the first **2kΩ resistor** into **Row A**, and plug its other end into **Row B**.
   - Plug one end of the second **2kΩ resistor** into **Row B**, and plug its other end into the **Ground Rail (GND)**.
   - Connect a jumper wire from **Row B** (the junction node between the two resistors) directly to the **ESP32 `GPIO 14` pin (labeled D14)**.
   
   > [!NOTE]
   > This configuration forms the voltage divider. Row B sits exactly at the midpoint, tapping a safe 2.5V from the 5V Echo pulse.

---

## 4. Connecting the SG90 Servo Motor

The SG90 servo motor has a 3-wire cable (typically colored Orange/Yellow for Signal, Red for Power, and Brown/Black for Ground):

1. **Signal (PWM):** Connect the Orange (or Yellow) signal wire to the row corresponding to **ESP32 `GPIO 13` (labeled D13)**.
2. **Power (VCC):** Connect the Red power wire to the breadboard's **5V Power Rail**.
3. **Ground (GND):** Connect the Brown (or Black) ground wire to the breadboard's **Ground Rail (GND)**.

---

## 5. Mechanical Assembly (Mounting)

To make a physical sweeping radar unit:
1. Secure the SG90 Servo motor base onto a flat, stable surface (e.g., using double-sided tape, hot glue, or a small bracket).
2. Attach a single-arm or double-arm plastic horn onto the servo shaft.
3. Mount the HC-SR04 sensor vertically onto the servo horn:
   - You can use double-sided foam tape to stick the back of the HC-SR04 circuit board to the flat side of the servo horn.
   - **Caution:** Make sure the metal contacts on the back of the HC-SR04 do not touch any metallic parts of the servo, which could cause a short. Use electrical tape as insulation.
4. When the servo sweeps, the HC-SR04 eyes should point forward, scanning the horizontal horizon from left (15 degrees) to right (165 degrees) smoothly.

---

## 6. Pre-Power Check List

Before plugging in the USB cable:
- [ ] **No Direct 5V to GPIO:** Verify that the wire going to ESP32 `GPIO 14` is connected to the junction between the resistors (Row B), NOT to the direct Echo pin row (Row A).
- [ ] **No Short Circuits:** Check that no bare resistor leads are touching each other or adjacent rows.
- [ ] **Power Rails Safe:** Verify that 5V and GND rails are completely isolated from each other.
- [ ] **Shared Ground:** Ensure that both the Servo's GND and the Ultrasonic Sensor's GND trace back to the same breadboard ground rail which is tied directly to the ESP32's GND pin.
