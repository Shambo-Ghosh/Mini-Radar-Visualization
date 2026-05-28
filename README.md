# Mini Radar Visualization System 📡

[![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-blue.svg?logo=espressif&style=flat-square)](https://www.espressif.com/)
[![Firmware: Arduino C++](https://img.shields.io/badge/Firmware-Arduino%20C%2B%2B-00979D.svg?logo=arduino&style=flat-square)](https://www.arduino.cc/)
[![Frontend: Processing Java](https://img.shields.io/badge/Frontend-Processing%20Java-0F2B46.svg?logo=processing&style=flat-square)](https://processing.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](https://opensource.org/licenses/MIT)
[![Build: Success](https://img.shields.io/badge/Build-Passing-brightgreen.svg?style=flat-square)](#)

A real-time, micro-controller-driven radar scanning system that uses an **ESP32 DevKit V1**, an **HC-SR04 Ultrasonic Sensor**, and an **SG90 Servo Motor** to detect spatial obstacles. The physical sensor sweeps across a $15^\circ$ to $165^\circ$ field of view, sending high-speed telemetry over Serial to a custom-designed, retro-sci-fi GUI running inside the **Processing IDE** that renders scanning arcs, sweeping beams, and dynamic threat indicators.

Designed with rigorous engineering practices, this project showcases logic level shifting, asynchronous UART parsing, hardware pulse-timing, and modular application design—making it a perfect addition to an embedded systems portfolio or a hands-on college engineering exhibition.

---

## 🚀 Key Features

- **Automated Sweeping Scan:** Programmed hardware control drives the servo on a steady back-and-forth $15^\circ$ to $165^\circ$ rotation with configurable step delays.
- **Precision Object Spotting:** Employs high-frequency acoustic ranging to locate targets up to 40cm away with sub-centimeter accuracy.
- **Dynamic Glow sweeps frontend:** Processing GUI renders a beautiful vector radar sweep complete with retro-green gradient trails (motion blur effect).
- **Active Threat Tracking:** Real-time visual plotting draws heavy red warning markers at exact coordinate ranges when an obstacle penetrates the 40cm safe zone.
- **Telemetry Readout Dashboard:** Integrated UI panel displaying instantaneous sweep angle, physical distance (in cm), and visual system status alerts ("In Range" vs "Out of Range").
- **Robust Serial Communications:** Custom serial parsing with input null-checks and frame boundary verification, preventing starting glitches or UI freezing.

---

## 🛠️ Hardware Specifications

To build this system, you will need the following hardware components:

| Component | Qty | Key Technical Details | Purpose |
| :--- | :--- | :--- | :--- |
| **ESP32 DevKit V1** | 1 | dual-core Xtensa microprocessor, 240MHz, 3.3V logic level | System controller, servo PWM generation, and pulse sensor timing |
| **HC-SR04 Sensor** | 1 | Ultrasonic ranging transducer, 40kHz, 5V supply | Emits acoustic pulses and detects bounce-backs for distance measurements |
| **SG90 Servo Motor** | 1 | Micro-servo, metal/plastic gear, $180^\circ$ sweep, 5V supply | Physically sweeps the HC-SR04 sensor back and forth |
| **Resistors (2kΩ)** | 2 | $1/4$ Watt carbon film, $\pm 5\%$ tolerance | Form a voltage divider stepping the 5V Echo pulse down to a safe 2.5V |
| **Solderless Breadboard** | 1 | Half-size or full-size (400+ tie points) | Houses the circuit connections and resistors |
| **Jumper Wires** | — | Flexible Male-to-Male & Female-to-Male jumpers | Bridges component pins to the breadboard rows |

---

## 🔌 Connection Map

Due to the voltage difference between the ESP32 (3.3V) and the HC-SR04 (5V), a **voltage divider** is integrated into the Echo line. This shifts the 5V signal safely down to 2.5V, protecting the ESP32 GPIO pin while remaining high enough to be registered as logic HIGH.

### Pinout Table
| ESP32 DevKit V1 Pin | Component Pin | Connection Detail / Resistor Node |
| :--- | :--- | :--- |
| **`VIN` (5V USB Rail)** | VCC (HC-SR04) & VCC (SG90 Servo) | Connects to breadboard 5V positive power rail |
| **`GND`** | GND (HC-SR04) & GND (SG90 Servo) | Connects to breadboard negative ground rail |
| **`GPIO 12` (D12)** | TRIG (HC-SR04) | Direct connection (3.3V signal is readable by HC-SR04) |
| **`GPIO 14` (D14)** | ECHO (HC-SR04) | **Connected to the midpoint node of two 2kΩ resistors in series** |
| **`GPIO 13` (D13)** | PWM (SG90 Servo Signal) | Direct connection (Orange/Yellow servo line) |

> 📑 **Wiring instructions & electrical equations:** For detailed breadboard placements, resistor nodes, and logic calculations, see the [docs/pin_mapping.md](docs/pin_mapping.md) and [docs/circuit_diagram_description.md](docs/circuit_diagram_description.md) guides.

---

## 💻 Software Prerequisites

To upload firmware and run the visualization, install the following software packages:

1. **Arduino IDE:** Used to compile and write the C++ code to the ESP32.
   - [Download Arduino IDE](https://www.arduino.cc/en/software)
   - **ESP32 Board Package:** Paste the following URL into *Preferences -> Additional Boards Manager URLs*:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - **Library Dependency:** Open the Library Manager (*Ctrl+Shift+I*), search for **ESP32Servo** by Kevin Harrington, and install the latest version.
2. **Processing IDE:** Used to run the beautiful retro radar graphical display.
   - [Download Processing IDE (v4.x recommended)](https://processing.org/download)

---

## ⚙️ Step-by-Step Setup Guide

Follow this sequence to set up your system:

### Step 1: Assemble the Circuit
Assemble the components on your breadboard according to the [docs/circuit_diagram_description.md](docs/circuit_diagram_description.md) document. Pay close attention to the voltage divider wiring on the **ECHO** pin!

### Step 2: Upload the Arduino Firmware
1. Connect the ESP32 to your computer using a high-quality micro-USB data cable.
2. Launch the **Arduino IDE** and open [arduino/radar_sensor.ino](arduino/radar_sensor.ino).
3. In *Tools -> Board*, search for your board type (typically `DOIT ESP32 DEVKIT V1`) and select it.
4. Select the corresponding active USB port (*Tools -> Port*).
5. Compile and upload the sketch by clicking the **Upload** arrow button (or press *Ctrl+U*).
6. Once the code is uploaded successfully, the servo motor will begin scanning back and forth immediately. 
   *(Note: You can open the Serial Monitor at 115200 baud to verify telemetry data is printing as `"angle,distance."` frames).*

### Step 3: Run the Processing Visualizer
1. Close the Arduino Serial Monitor (only one program can occupy a Serial port at a time).
2. Launch the **Processing IDE** and open [processing/radar_visualization.pde](processing/radar_visualization.pde).
3. Review the `setup()` port configuration step:
   ```java
   String portName = Serial.list()[0];
   ```
   If you have other devices connected to your computer, change the index `[0]` to `[1]` or `[2]` until it targets the correct COM port of your ESP32.
4. Press the **Run** button (play icon on top left, or *Ctrl+R*).
5. A $1200\times700$ pixel radar visualizer window will open. As the servo sweeps, you will see a bright green sweep beam, radial grids, and red warning lines mapping physical objects in front of the sensor!

---

## 🧠 Theory of Operation

```mermaid
graph LR
    A[ESP32 Controller] -->|3.3V PWM D13| B[SG90 Servo Sweeps 15°-165°]
    A -->|3.3V Trigger D12| C[HC-SR04 Sensor]
    C -->|Ultrasonic Sonic Burst| D((Obstacle))
    D -->|Echo Echo Return| C
    C -->|5V Pulse ECHO| E[2kΩ/2kΩ Voltage Divider]
    E -->|Safe 2.5V Pulse D14| A
    A -->|Serial over USB 115200 baud| F[Processing IDE GUI]
    F -->|Render Graphic UI| G[Green Sweep & Red Threat Warnings]
```

1. **Ranging Physics:** The ESP32 triggers the HC-SR04 by sending a 10µs pulse on GPIO 12. The sensor fires a 40kHz sonic burst. The time taken for this burst to travel, bounce off an obstacle, and return is measured via the `pulseIn()` duration on GPIO 14.
2. **Kinematic Sweeps:** By iterating the target servo angle inside nested loops, the ESP32 ensures a continuous scanning path. A short delay (30ms) between steps gives the servo mechanical head time to settle, preventing vibrational sensor distortions.
3. **Serial Packaging:** Telemetry is written to Serial as standard text packets. A single frame is packaged as `"<angle>,<distance>."`. The comma separates the fields, and the period serves as a packet terminator.
4. **Raster Rendering:** Processing intercepts the serial stream, buffers until the period character, splits the string via index offsets, and calculates coordinate maps. Since the radar uses polar coordinates $(r, \theta)$, they are translated to Cartesian coordinates $(x, y)$ inside the canvas before rendering vectors:
   $$x = r \cdot \cos(\theta)$$
   $$y = -r \cdot \sin(\theta)$$

---

## 📂 Repository File Structure

```text
mini-radar-visualization/
├── arduino/
│   └── radar_sensor.ino              # C++ firmware running on ESP32 DevKit V1
├── processing/
│   └── radar_visualization.pde       # Java Processing sketch rendering the radar UI
├── docs/
│   ├── circuit_diagram_description.md # Comprehensive text assembly instructions
│   └── pin_mapping.md                 # Pin tables, electrical formulas & voltage dividers
├── assets/
│   └── wiring_diagram_placeholder.txt # Media guidelines and markdown asset instructions
└── README.md                          # Main repository dashboard & project showcase
```

---

## 🌍 Real-World Applications

Ultrasonic sweeping radar concepts form the basis of several real-world commercial and industrial systems, such as:
- **Warehouse Automated Guided Vehicles (AGVs):** Low-cost sweeping proximity arrays for collision avoidance inside tight shelving corridors.
- **Robotic Vacuum Cleaners (SLAM):** Auxiliary obstacle mapping sensors to identify table/chair legs and walls in household settings.
- **Smart Security Gates:** Wide-angle sweep sensors mounted at building entrances to track and count pedestrian throughput.
- **Automotive Parking Systems:** Proximity warnings that identify concrete walls and fire hydrants, alerting drivers with auditory and color-coded visual cues.

---

## 🔮 Future Enhancements

Here are several ways this repository can be expanded or customized for more advanced college assignments:
- **LiDAR Integration:** Replace the HC-SR04 with a micro-LiDAR module (like the TF-Luna) to increase maximum detection range and narrow the scanning beam width.
- **ESP32 Wi-Fi Socket Server:** Modify the sketch to transmit telemetry data over local Wi-Fi UDP sockets rather than a wired USB cable, allowing a completely wireless, remote radar node.
- **Threat Sound Alerts:** Use Processing’s `processing.sound` library to trigger distinct warning chirps or frequencies that change pitch as objects get closer to the radar hub.
- **Multiple Sensor Fusion:** Mount multiple HC-SR04 sensors side-by-side on the scanning arm to compare echo responses, improving reliability and mapping resolution.

---

## 📄 License & Attribution

This project is open-source and available under the terms of the [MIT License](LICENSE).
Created and maintained by **Shambo Ghosh** (Release Date: 20th May 2026).
*Feel free to star ⭐️ the repository if you found this project helpful!*
