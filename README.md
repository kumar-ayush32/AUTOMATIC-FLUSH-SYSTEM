# Automatic Flush System using ESP32 and Solenoid Valve

A touch-free automatic flush system built on a custom PCB. An **ESP32** reads an **HC-SR04 ultrasonic sensor** and opens a **12 V solenoid valve** through a relay, but only after a real use is detected. This improves hygiene, avoids false flushes and saves water.

> Course project for **Wireless Sensor Networks (ECL419)**, Dept. of Electronics and Communication Engineering, VNIT Nagpur.

---

## How it works

The system flushes **once per use**: it waits for a person to stay near the sensor, then flushes after they walk away.

| State | What happens |
|---|---|
| `WAIT_NEAR` | Waits for a person within **25 cm** |
| `NEAR_TIMING` | Person must stay within 25 cm for **5 s**. Leaving early resets the cycle |
| `ARMED` | Waits for the person to move beyond **30 cm** |
| `RELAY_ACTIVE` | Relay turns on and the valve opens for **5 s**, then the cycle restarts |

**False triggers are avoided by:**
- **Median filter:** each distance is the median of 5 readings taken 30 ms apart, so one bad echo cannot cause a flush.
- **Confirmation counts:** 3 readings in a row are needed to cancel the timer or to confirm the person has walked away.
- **Hysteresis:** the 25 to 30 cm gap stops the state from flickering at the boundary.

## Hardware

- ESP32 DevKit V1 (WROOM-32)
- HC-SR04 ultrasonic sensor
- 5 V relay module (SRD-05VDC)
- 12 V normally closed solenoid valve
- Custom PCB designed in KiCad
- 12 V DC adapter for the valve, 5 V supply or USB for the ESP32

**Pin mapping**

| Signal | ESP32 GPIO |
|---|---|
| HC-SR04 TRIG | GPIO18 |
| HC-SR04 ECHO (through a 1k/2k voltage divider) | GPIO19 |
| Relay IN | GPIO25 |

## Custom PCB

- Designed in KiCad with single-layer (top copper) routing
- Every ESP32 pin is broken out to two 15-pin headers, so the signals can be rerouted with jumper wires
- The ESP32, sensor and relay plug into headers and can be swapped without desoldering
- Barrel jack and screw terminal for power input, with wide tracks for the supply and relay current
- The 12 V valve side is kept apart from the 3.3 V logic side, with the relay isolating the two

## Results

The fabricated PCB was assembled and tested with the sensor, relay, solenoid valve and power supplies. When a person stayed within 25 cm for 5 seconds and then moved beyond 30 cm, the relay switched on and the valve opened for 5 seconds. It flushed **once per use with no false triggers**.

Possible extensions: Wi-Fi monitoring, battery operation and a waterproof enclosure.

## Repository structure

```
├── CAD/          3D-printable enclosure for the PCB (PCB Case.stl)
├── Code/         Arduino sketch for the ESP32
├── PCB/          KiCad schematic, PCB layout and fabrication files
├── Automatic_Flush_System_ESP32_PCB_Report_final.pdf   Full project report
├── LICENSE
└── README.md
```

## Getting started

1. Open the sketch in `Code/` with the Arduino IDE (ESP32 board package installed).
2. Select **ESP32 Dev Module** and upload.
3. Open the Serial Monitor at **9600 baud** to watch the distance readings and state changes.
4. Distances, hold time, flush duration and relay logic (`RELAY_ACTIVE_LOW`) can be changed in the settings at the top of the sketch.

## Team

- Siddhant Gupta (BT23ECE008)
- Divyansh Agarwal (BT23ECE028)
- Kumar Ayush (BT23ECE032)
- Atharva Pal Singh (BT23ECE116)
- Tanmay Lakhambare (BT23ECE121)

**Guide:** Dr. Pradnya Ghare, VNIT Nagpur
