# Robo Watchman — Wiring

Wire everything with USB and the external power supply unplugged.

| Part | Pin or lead | Connect to |
| --- | --- | --- |
| HC-SR04 ultrasonic sensor | VCC | Uno 5V |
| HC-SR04 ultrasonic sensor | GND | Uno GND |
| HC-SR04 ultrasonic sensor | TRIG | Uno D4 (trigger) |
| HC-SR04 ultrasonic sensor | ECHO | Uno D5 (echo) |
| SG90 servo | Signal (orange) | Uno D9 |
| SG90 servo | Power (red) | External regulated +5 V |
| SG90 servo | Ground (brown) | Shared GND |
| External 5 V supply | Ground / negative | Uno GND and servo ground |
| Passive piezo buzzer | Signal / + | Uno D3 |
| Passive piezo buzzer | Ground / − | Uno GND |
| Red LED | Anode (long leg) | Uno D6 through its own 330 Ω resistor |
| Red LED | Cathode (short leg) | Uno GND |
| Green LED | Anode (long leg) | Uno D7 through its own 330 Ω resistor |
| Green LED | Cathode (short leg) | Uno GND |

## Power and first test

- Power the Uno over USB. Use the separate regulated 5 V, 2 A supply for the servo. **Join the grounds, but do not connect the external +5 V lead to the Uno's 5V pin.**

- Check that each LED has its own resistor in series. Resistors can face either way.

- Leave enough slack in the sensor wires for the head to sweep from 30° to 150° without snagging.

- Plug in USB and press **Deploy** in Schematik. Power the servo and check that the head moves freely before closing the case.

## Expected behavior

| Distance | Output |
| --- | --- |
| More than 50 cm, with a valid echo | Green LED |
| More than 15 cm and up to 50 cm | Red LED |
| 15 cm or less, with a valid echo | Red LED and short beeps |
| No valid echo | Both LEDs off; no new beep |
