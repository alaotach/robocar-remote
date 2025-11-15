# RoboCar Bluetooth Controller

A complete Android app for controlling a Bluetooth-based robocar (ESP32 + L298N motor driver) using Kotlin and Jetpack Compose.

## Features

- ✅ Classic Bluetooth API (not BLE)
- ✅ Runtime permission handling for Android 12+
- ✅ Device selection from paired Bluetooth devices
- ✅ Simple controller UI with 5 directional buttons
- ✅ Coroutines for async Bluetooth I/O
- ✅ Modern UI with Jetpack Compose
- ✅ Toast notifications for connection status
- ✅ Automatic disconnection on app close

## Requirements

- **Android Studio**: Arctic Fox or later
- **Min SDK**: 24 (Android 7.0)
- **Target SDK**: 36 (Android 14+)
- **Kotlin**: 2.0.21
- **Gradle**: 8.13.0

## Hardware Setup

The app is designed to work with:
- **Bluetooth Module**: HC-05, HC-06, or ESP32 (Classic Bluetooth)
- **Motor Driver**: L298N
- **Microcontroller**: Arduino, ESP32, or similar

### Expected Commands

The app sends single-character commands:
- `F` - Forward
- `B` - Backward
- `L` - Left
- `R` - Right
- `S` - Stop

### Sample Arduino/ESP32 Code

```cpp
void setup() {
  Serial.begin(9600); // For HC-05/HC-06
  // Configure motor pins here
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    
    switch(command) {
      case 'F':
        // Move forward
        break;
      case 'B':
        // Move backward
        break;
      case 'L':
        // Turn left
        break;
      case 'R':
        // Turn right
        break;
      case 'S':
        // Stop
        break;
    }
  }
}
```

## Installation

1. Clone this repository or copy the files to your Android Studio project
2. Open the project in Android Studio
3. Sync Gradle files
4. Build and run on your Android device (Bluetooth doesn't work on emulators)

## Usage

1. **Pair Your Device**: Before using the app, pair your Bluetooth module (HC-05/ESP32) with your Android device via Settings > Bluetooth
2. **Launch the App**: Open the RoboCar app
3. **Grant Permissions**: Allow Bluetooth permissions when prompted
4. **Select Device**: Choose your paired Bluetooth device from the list (e.g., "HC-05")
5. **Control the Car**: Use the directional buttons to control your robocar

## Project Structure

```
app/src/main/
├── java/com/alaotach/robocar/
│   ├── MainActivity.kt           # Main activity with Compose UI
│   ├── BluetoothManager.kt      # Bluetooth connection handler
│   └── ui/theme/                # Compose theme files
│       ├── Color.kt
│       ├── Theme.kt
│       └── Type.kt
├── res/
│   ├── values/
│   │   ├── strings.xml
│   │   ├── colors.xml
│   │   └── themes.xml
│   └── ...
└── AndroidManifest.xml          # App permissions and configuration
```

## Key Components

### MainActivity.kt
- Handles permission requests
- Manages UI state (connected/disconnected)
- Provides two screens:
  - Device selection screen
  - Controller screen with directional buttons

### BluetoothManager.kt
- Manages Bluetooth connections using coroutines
- Handles device pairing and connection
- Sends commands over Bluetooth SPP (Serial Port Profile)
- Provides connection status and error handling

## Permissions

The app requests the following permissions:

**Android 11 and below:**
- `BLUETOOTH`
- `BLUETOOTH_ADMIN`

**Android 12 and above:**
- `BLUETOOTH_CONNECT`
- `BLUETOOTH_SCAN`

## Dependencies

```kotlin
// Jetpack Compose
implementation(platform("androidx.compose:compose-bom:2024.10.01"))
implementation("androidx.compose.ui:ui")
implementation("androidx.compose.material3:material3")
implementation("androidx.activity:activity-compose:1.9.3")

// Coroutines
implementation("org.jetbrains.kotlinx:kotlinx-coroutines-android:1.9.0")

// Lifecycle
implementation("androidx.lifecycle:lifecycle-runtime-ktx:2.8.7")
```

## Troubleshooting

### Connection Issues
- Ensure the Bluetooth module is powered on
- Check that the device is paired in Android Bluetooth settings
- Verify the baud rate matches between the app and your hardware (default: 9600)
- Make sure no other app is connected to the Bluetooth module

### Permissions Not Granted
- Go to Settings > Apps > RoboCar > Permissions
- Enable all Bluetooth permissions manually

### App Crashes on Connection
- Check logcat for error messages
- Ensure the Bluetooth module is using SPP (Serial Port Profile)
- Verify the UUID matches (default: 00001101-0000-1000-8000-00805F9B34FB)

## License

This project is open source and available for educational and commercial use.

## Contributing

Feel free to submit issues, fork the repository, and create pull requests for any improvements.

## Author

Created as a complete Android Bluetooth controller example for robotics projects.
