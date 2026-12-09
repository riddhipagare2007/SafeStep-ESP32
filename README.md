# 🛡️ SafeStep – ESP32 Smart Fall Detection System

An IoT-based smart fall detection prototype using ESP32 and MPU6050 to monitor human movement, detect potential falls, and generate emergency alerts through a buzzer and Bluetooth-connected smartphone.

## 📌 Project Overview

SafeStep is an embedded safety-monitoring system designed to identify potential fall events using real-time motion data.

The system uses an MPU6050 accelerometer and gyroscope to monitor body movement. The ESP32 processes sensor readings and detects possible falls based on sudden acceleration changes, low-acceleration conditions, and impact detection.

When a potential fall is detected:
- 🔊 An active buzzer generates an audio alert.
- 📱 A Bluetooth notification is sent to a connected smartphone.
- ⚡ The system continues monitoring movement.

## 🏗️ System Architecture

```text
       HUMAN BODY MOVEMENT
                |
                v
           MPU6050
      Accelerometer + Gyroscope
                |
                | I2C
                v
              ESP32
        Data Processing
        Fall Detection
                |
          Fall Detected
             /    \
            v      v
         Buzzer  Bluetooth
                    |
                    v
                Smartphone
                 Fall Alert
```

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| MPU6050 | Motion sensing |
| Active Buzzer | Audio alert |
| Smartphone | Receives Bluetooth notification |
| Jumper Wires | Circuit connections |
| Breadboard | Prototyping |

## 🔌 Circuit Connections

### MPU6050 – ESP32

| MPU6050 | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 22 |
| SCL | GPIO 23 |

### Active Buzzer – ESP32

| Buzzer | ESP32 |
|---|---|
| Positive (+) | GPIO 25 |
| Negative (-) | GND |

## 💻 Technologies Used

- ESP32 Microcontroller
- MPU6050 IMU Sensor
- Arduino IDE
- Embedded C/C++
- I2C Communication
- Bluetooth Serial Communication

## ⚙️ Working Principle

1. The MPU6050 continuously measures acceleration and angular velocity.
2. The ESP32 reads sensor data through I2C.
3. The resultant acceleration magnitude is calculated:

   \[
   A = \sqrt{A_x^2 + A_y^2 + A_z^2}
   \]

4. The system checks for possible low-acceleration and sudden-impact conditions.
5. If the configured fall detection conditions are satisfied, an alert is triggered.
6. The buzzer activates.
7. A Bluetooth notification is transmitted to the connected smartphone.

## 🚨 Expected Output

**Normal Condition**
- Continuous movement monitoring.
- Buzzer remains OFF.
- No notification is generated.

**Potential Fall Detected**

```text
************************
     FALL DETECTED!
************************
Emergency Alert Triggered
```

The smartphone receives the notification through a Bluetooth Serial Terminal application.

## 📲 Communication Interfaces

| Interface | Function |
|---|---|
| I2C | MPU6050 to ESP32 |
| Bluetooth Serial | ESP32 to Smartphone |

## 🚀 Future Improvements

- GPS-based location tracking.
- GSM-based emergency SMS.
- Dedicated Android application.
- Cloud-based monitoring.
- Fall confirmation and cancellation feature.
- Machine-learning-based fall classification.
- Improved false-positive reduction.
- Wearable battery-powered design.

## 🎯 Applications

- Elderly care monitoring.
- Personal safety monitoring.
- Assisted living environments.
- Wearable safety systems.
- IoT-based healthcare research.

## ⚠️ Disclaimer

SafeStep is an educational prototype and has not been medically validated. It should not be used as the sole means of personal safety or emergency response.

## 👩‍💻 Project Status

**Prototype / Development**

This project demonstrates the integration of embedded systems, motion sensing, real-time processing, and wireless communication.

---

**SafeStep – Making Personal Safety Smarter Through IoT.**
