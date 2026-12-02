# Code
 
ESP32 Arduino sketch that reads the HC-SR04 sensor and switches the relay to open the solenoid valve.
 
## Upload
 
Open the sketch in the Arduino IDE, select **ESP32 Dev Module** and upload. No external libraries are needed. Open the Serial Monitor at **9600 baud** to see the readings.
 
## Pins
 
| GPIO | Connected to |
|---|---|
| 18 | HC-SR04 TRIG |
| 19 | HC-SR04 ECHO (through a 1k/2k divider) |
| 25 | Relay IN |
 
Distances, timings and relay logic can be changed in the settings at the top of the sketch.
