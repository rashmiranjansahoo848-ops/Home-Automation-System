# Circuit Details - Home Automation System

## ESP32 to Relay Module

| ESP32 Pin | Relay Input | Controlled Device |
|---|---|---|
| GPIO 26 | IN1 | Light |
| GPIO 27 | IN2 | Fan |
| GPIO 14 | IN3 | Socket / Demo Appliance |
| GND | GND | Common Ground |

## Relay Power

Connect relay-module power according to the requirements of your specific relay board. Some boards use 5V logic/power arrangements that may not be directly compatible with 3.3V ESP32 GPIO levels.

## Important Notes

- All low-voltage control grounds should be connected as required by the relay module.
- Confirm whether your relay board is active LOW or active HIGH.
- The provided code assumes an active-LOW relay board by default.
- Verify relay input compatibility before connecting it to the ESP32.

## Electrical Safety

Do not connect mains electricity directly to the ESP32. Any mains appliance wiring must use properly rated and enclosed components and should be performed by a qualified person.
