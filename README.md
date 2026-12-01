# ESP32 Wi-Fi Motor Speed Controller 🚀

A Wi-Fi based DC motor speed controller built using ESP32 and L298N motor driver. This project allows you to control a 12V DC motor's speed and direction directly from a mobile phone or PC web browser.

No external application or internet connection is required. ESP32 creates its own Wi-Fi hotspot and hosts a web control interface.

## ✨ Features

- Wireless motor control using Wi-Fi
- Real-time motor speed control (0–100%)
- Forward and Reverse direction control
- Motor ON/OFF control
- Mobile and PC browser support
- No internet connection required
- Simple and responsive web interface

## 🛠️ Components Required

- ESP32 DevKit V1
- L298N Motor Driver
- 12V DC Motor
- 12V DC Power Supply
- Jumper Wires
- USB Cable

## 🔌 Circuit Connections

### ESP32 to L298N

| ESP32 Pin | L298N Pin |
|---|---|
| GPIO 25 | ENA |
| GPIO 26 | IN1 |
| GPIO 27 | IN2 |
| GND | GND |

### L298N to Motor

| L298N Pin | Connection |
|---|---|
| OUT1 | Motor Wire 1 |
| OUT2 | Motor Wire 2 |
| +12V / VS | 12V Power Supply (+) |
| GND | Power Supply (-) |

**Important:**
- Remove the ENA jumper from the L298N module.
- Connect ESP32 GND and L298N GND together.
- Use an external 12V power supply for the motor.
- Do not connect 12V directly to the ESP32.

## 📶 Wi-Fi Configuration

ESP32 creates its own Wi-Fi hotspot.

| Setting | Value |
|---|---|
| Wi-Fi Name | ESP32-MOTOR |
| Password | 12345678 |
| Web Interface | http://192.168.4.1 |

### How to Use

1. Upload the Arduino code to ESP32.
2. Connect your phone or PC to the `ESP32-MOTOR` Wi-Fi network.
3. Enter the password `12345678`.
4. Open a web browser.
5. Visit `192.168.4.1`.
6. Use the web interface to control the motor.

## 🎮 Controls

| Control | Function |
|---|---|
| FORWARD | Rotate motor forward |
| REVERSE | Rotate motor in reverse |
| Speed Slider | Adjust motor speed from 0–100% |
| STOP | Stop the motor |

## 💻 Software Requirements

- Arduino IDE 2
- ESP32 Board Package (Arduino-ESP32 Core 3.x)
- ESP32 WiFi Library
- WebServer Library

## 📁 Project Structure

```text
ESP32-WiFi-Motor-Speed-Controller/
│
├── ESP32_Motor_Controller/
│   └── ESP32_Motor_Controller.ino
│
├── Circuit_Diagram/
│   └── circuit_diagram.png
│
└── README.md
```

## ⚠️ Safety Notes

- Check the motor's voltage and stall current before connecting it.
- Make sure the L298N driver can handle the motor current.
- The L298N can become hot during operation.
- Stop the motor before changing direction.
- Use a suitable external power supply.

## 🔧 Future Improvements

- Add two-motor control
- Add motor RPM monitoring
- Add live speed feedback
- Improve the web interface

## 👨‍💻 Author

**Daksh Kumar**

GitHub: [@GeForce-daksh](https://github.com/GeForce-daksh)

Instagram: @maxturbodiy

Youtube: @MaxturboDIY

---

⭐ If you like this project, consider giving this repository a star!

**Built with ESP32, L298N and Arduino IDE.**
