# IoT Based Smart Water Tank Monitoring & Automatic Pump Control System

An IoT-based system that automates water level monitoring and pump control for residential, commercial, and agricultural water tanks — preventing overflow, avoiding dry-running pump damage, and enabling remote monitoring via the cloud.

## 📌 Overview

Traditional water tanks rely on manual checks to turn pumps on/off, leading to water wastage, pump damage, and inconsistent supply. This project solves that with an **ESP8266 (NodeMCU)** microcontroller, an **ultrasonic sensor** for real-time level sensing, a **relay/motor driver** for automated pump control, a **16x2 LCD** for local status display, and **Arduino IoT Cloud** integration for remote monitoring through a mobile app.

## ✨ Features

- **Automatic pump control** — turns the pump ON/OFF based on live water level thresholds, with no manual intervention.
- **Real-time local display** — current water level and pump status shown on a 16x2 LCD.
- **Remote monitoring** — water level, pump status, and alerts accessible from anywhere via the Arduino IoT Cloud app.
- **Overflow & dry-run protection** — prevents tank overflow and protects the pump from running dry.
- **Buzzer alerts** — audible warning when water level is critically low.
- **Energy efficient** — pump runs only when needed, reducing electricity usage.

## 🛠️ Hardware Used

| Component | Purpose |
|---|---|
| NodeMCU (ESP8266) | Main microcontroller with built-in Wi-Fi |
| HC-SR04 Ultrasonic Sensor | Measures water level (distance-based) |
| Relay / Motor Driver | Switches the water pump on/off |
| 16x2 I2C LCD | Local real-time status display |
| Micro DC Submersible Pump | Water pump (6–9V DC) |
| 7805 / 7812 Voltage Regulators | Stable +5V / +12V power supply |
| Buzzer | Low-water audible alert |

## 💻 Software / Tools

- Arduino IDE
- Arduino IoT Cloud (remote dashboard & mobile app)
- Proteus (circuit simulation)

## ⚙️ How It Works

1. The ultrasonic sensor continuously measures the distance to the water surface and sends the reading to the ESP8266.
2. The ESP8266 compares the reading against predefined thresholds:
   - **Low level** → pump turns ON, buzzer alerts
   - **OK level** → pump stays OFF
   - **Tank full** → pump turns OFF
3. Status is displayed locally on the LCD and pushed to Arduino IoT Cloud in real time.
4. Users can view water level and pump status remotely, and receive alerts for low-water conditions.

## 📂 Repository Structure

```
├── Smart_Water_Tank_Monitor.ino   # Main Arduino sketch
├── docs/
│   └── circuit-diagram.png        # System circuit diagram
└── README.md
```

## 🚀 Getting Started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add ESP8266 board support.
2. Install required libraries via Library Manager: `hd44780`, `ArduinoIoTCloud`, `Arduino_ConnectionHandler`, `Arduino_DebugUtils`, `ArduinoMqttClient`.
3. Open `Smart_Water_Tank_Monitor.ino` and replace the placeholder values with your own Wi-Fi credentials and Arduino IoT Cloud device keys:
   ```cpp
   const char DEVICE_LOGIN_NAME[] = "YOUR_DEVICE_LOGIN_NAME";
   const char SSID[]              = "YOUR_WIFI_SSID";
   const char PASS[]              = "YOUR_WIFI_PASSWORD";
   const char DEVICE_KEY[]        = "YOUR_DEVICE_SECRET_KEY";
   ```
4. Connect the hardware as per the circuit diagram in `docs/`.
5. Upload the sketch to your NodeMCU board.

> ⚠️ **Security note:** Never commit real Wi-Fi passwords or device secret keys to a public repository. Keep them in a local, git-ignored file if you extend this project.

## 🔮 Future Enhancements

- Machine learning-based consumption prediction
- Water quality sensing (pH, turbidity)
- Solar power integration for off-grid deployment
- LoRaWAN / NB-IoT support for long-range rural connectivity
- Voice assistant integration

## 📄 License

This project is open-sourced for academic and personal use. Feel free to fork and adapt it.

---
**Author:** Vishnuvardhan M — B.Sc. Computer Science, Kongu Arts and Science College (Autonomous), Bharathiar University
