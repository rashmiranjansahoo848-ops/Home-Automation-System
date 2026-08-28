# 🏠 Home Automation System

## Project Overview

This is an IoT-based Home Automation System using an ESP32 and Wi-Fi. The system provides a simple web dashboard for controlling connected appliances through relay modules.

## Features

- Wi-Fi-based appliance control
- Web dashboard
- Light ON/OFF control
- Fan ON/OFF control
- Socket/appliance ON/OFF control
- Real-time status display
- Expandable for additional devices

## Hardware Components

- ESP32 development board
- Relay module (3-channel or suitable equivalent)
- Jumper wires
- Suitable power supply
- Test loads for demonstration

## Project Structure

```text
Home-Automation-System/
├── Home_Automation_System.ino
├── README.md
├── circuit-details.md
└── required-libraries.txt
```

## How It Works

1. The ESP32 connects to the configured Wi-Fi network.
2. It starts a local web server.
3. The user opens the displayed ESP32 IP address in a browser.
4. The user selects ON or OFF for a device.
5. The ESP32 changes the corresponding relay state.
6. The dashboard displays the updated status.

## Setup

1. Install the ESP32 board package in Arduino IDE.
2. Connect the relay inputs according to `circuit-details.md`.
3. Enter your Wi-Fi credentials in the `.ino` file.
4. Upload the program to the ESP32.
5. Open Serial Monitor at 115200 baud.
6. Open the displayed IP address in a browser.

## Important Safety Note

For initial testing, use low-voltage test loads where possible. Mains-voltage appliance wiring can cause serious injury, fire, or equipment damage if done incorrectly. Use an appropriately rated relay system and qualified electrical assistance for any mains wiring.

## Future Improvements

- Mobile application
- Voice control
- MQTT integration
- Scheduling and timers
- Sensor-based automation
- Energy monitoring
- Cloud dashboard

## Author

Rasmi Ranjan Sahoo

## License

Educational and research use.
