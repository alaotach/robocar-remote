# 🚗 RoboCar Bluetooth Controller - Quick Reference

## 📱 Android App Summary

### Key Files
```
MainActivity.kt          - Main UI with Compose
BluetoothManager.kt      - Bluetooth connection handler
build.gradle.kts         - Dependencies & configuration
AndroidManifest.xml      - Permissions
```

### Dependencies
- Jetpack Compose (Material3)
- Kotlin Coroutines
- Android Lifecycle

### Bluetooth Commands
| Button | Command | Hex |
|--------|---------|-----|
| ⬆️ Forward  | 'F' | 0x46 |
| ⬇️ Backward | 'B' | 0x42 |
| ⬅️ Left     | 'L' | 0x4C |
| ➡️ Right    | 'R' | 0x52 |
| ⏹️ Stop     | 'S' | 0x53 |

### Permissions (Android 12+)
```xml
BLUETOOTH_CONNECT
BLUETOOTH_SCAN
```

### Permissions (Android 11-)
```xml
BLUETOOTH
BLUETOOTH_ADMIN
```

---

## 🔧 Hardware Setup

### HC-05/HC-06 Module
```
VCC  → 5V
GND  → GND
TXD  → RX (Arduino Pin 0)
RXD  → TX (Arduino Pin 1) + Voltage Divider
```

### L298N Motor Driver
```
IN1  → Pin 2  (Left Motor Dir)
IN2  → Pin 3  (Left Motor Dir)
IN3  → Pin 4  (Right Motor Dir)
IN4  → Pin 5  (Right Motor Dir)
ENA  → Pin 9  (Left Motor Speed - PWM)
ENB  → Pin 10 (Right Motor Speed - PWM)
VCC  → 12V Battery
GND  → Common Ground
```

### ESP32 Built-in Bluetooth
```
IN1  → GPIO 26  (Left Motor Dir)
IN2  → GPIO 27  (Left Motor Dir)
IN3  → GPIO 33  (Right Motor Dir)
IN4  → GPIO 14  (Right Motor Dir)
ENA  → GPIO 25  (Left Motor Speed - PWM)
ENB  → GPIO 32  (Right Motor Speed - PWM)
```

---

## 💻 Arduino/ESP32 Code

### Basic Handler (Both platforms)
```cpp
void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch(cmd) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;
    }
  }
}
```

### ESP32 Bluetooth Setup
```cpp
#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

void setup() {
  SerialBT.begin("RoboCar-ESP32");
}
```

---

## 🚀 Quick Start

### 1. Pair Device
Settings → Bluetooth → Pair HC-05 or ESP32

### 2. Install App
```bash
./gradlew installDebug
```

### 3. Grant Permissions
Allow Bluetooth permissions when prompted

### 4. Select Device
Tap on your HC-05/ESP32 from the list

### 5. Control!
Use the directional buttons

---

## 🐛 Troubleshooting

### Connection Fails
- ✅ Device is powered on
- ✅ Device is paired in Android settings
- ✅ No other app is using the device
- ✅ Correct baud rate (9600)

### No Devices Found
- ✅ Bluetooth is enabled
- ✅ Device is paired (not just discovered)
- ✅ Bluetooth permissions granted

### Robot Doesn't Move
- ✅ Motors are connected properly
- ✅ Motor driver has power
- ✅ Check Arduino serial monitor for commands
- ✅ Verify pin numbers match

### App Crashes
- ✅ Check logcat for errors
- ✅ Verify all permissions granted
- ✅ Test with Android 7.0+ device

---

## 📊 Bluetooth Protocol

**UUID**: `00001101-0000-1000-8000-00805F9B34FB` (SPP)
**Baud Rate**: 9600
**Data Bits**: 8
**Stop Bits**: 1
**Parity**: None
**Flow Control**: None

---

## 🎨 UI Screens

1. **Device Selection**
   - List of paired devices
   - Device name + MAC address
   - Refresh button

2. **Controller**
   - 5 directional buttons
   - Connection status
   - Disconnect button

---

## 📦 Project Structure

```
RoboCar/
├── app/
│   ├── src/main/
│   │   ├── java/com/alaotach/robocar/
│   │   │   ├── MainActivity.kt
│   │   │   ├── BluetoothManager.kt
│   │   │   └── ui/theme/
│   │   │       ├── Color.kt
│   │   │       ├── Theme.kt
│   │   │       └── Type.kt
│   │   ├── res/
│   │   └── AndroidManifest.xml
│   └── build.gradle.kts
├── gradle/
│   └── libs.versions.toml
├── README.md
├── IMPLEMENTATION.md
├── UI_OVERVIEW.md
├── arduino_example.ino
└── esp32_bluetooth_example.ino
```

---

## ⚡ Build Commands

```bash
# Clean
./gradlew clean

# Build Debug
./gradlew assembleDebug

# Install
./gradlew installDebug

# Build Release
./gradlew assembleRelease

# View logs
adb logcat | grep RoboCar
```

---

## 📝 Notes

- Bluetooth Classic (not BLE)
- SPP profile for serial communication
- Coroutines for async I/O
- Material Design 3 UI
- Android 7.0+ support
- Works on phones and tablets
- Portrait and landscape modes

---

## ✅ Requirements Checklist

- [x] Classic Bluetooth API
- [x] Permission handling (Android 12+)
- [x] Device selection from paired devices
- [x] 5 control buttons (F, B, L, R, S)
- [x] Single-character commands
- [x] Coroutines for Bluetooth I/O
- [x] Toast messages
- [x] Jetpack Compose UI
- [x] Connection management
- [x] Error handling

---

**🎉 Ready to use!**

Upload the Arduino/ESP32 code to your microcontroller, build and install the Android app, and start controlling your RoboCar!
