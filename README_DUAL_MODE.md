# RoboCar Dual-Mode Controller with Custom Buttons

## 🎉 New Features

### ✨ Dual Connection Mode
- **Bluetooth Classic** - Traditional HC-05/HC-06 or ESP32 Bluetooth
- **WiFi** - More stable, longer range via ESP32 Web Server
- **Switch modes** on the fly without reinstalling

### 🎨 Customizable Buttons
- **Add unlimited buttons** with custom labels and commands
- **Edit existing buttons** - change labels, commands, colors
- **Delete unwanted buttons** - remove what you don't need
- **Reset to defaults** - restore original 5 buttons
- **Persistent storage** - buttons saved automatically

### 💪 Both Work Simultaneously!
- ESP32 supports **BOTH Bluetooth AND WiFi at the same time**
- Switch between modes without restarting ESP32
- Use whichever is more convenient

## 📱 Android App Features

### Connection Modes

#### Bluetooth Mode
1. **Automatic device discovery** from paired devices
2. **Classic Bluetooth** (SPP) for maximum compatibility
3. **Auto-reconnect** support
4. Works with HC-05, HC-06, or ESP32

#### WiFi Mode
1. **Direct IP connection** to ESP32
2. **No router needed** - ESP32 creates its own WiFi network
3. **HTTP-based communication** for stability
4. **Faster response** than Bluetooth
5. **Longer range** (up to 50m vs 10m for Bluetooth)

### Custom Button Editor

**Features:**
- ✅ Add new buttons with custom commands
- ✅ Edit button labels and commands
- ✅ Delete unwanted buttons
- ✅ Arrange buttons in grid layout
- ✅ Choose button colors
- ✅ Save/Load button configurations

**Example Custom Commands:**
- `HONK` → Send 'H' command for horn
- `LIGHTS` → Send 'X' command to toggle lights
- `SPEED_HIGH` → Send '3' for high speed
- `SPEED_LOW` → Send '1' for low speed
- `DANCE` → Send 'D' for preset movement pattern

## 🚀 Quick Start

### Option 1: WiFi Mode (Recommended - Most Stable)

1. **Upload ESP32 Code**
   - Open `esp32_dual_mode.ino` in Arduino IDE
   - Upload to ESP32
   - ESP32 creates "RoboCar" WiFi network

2. **Connect Phone**
   - Go to phone WiFi settings
   - Connect to "RoboCar" network
   - Password: `12345678`

3. **Open App**
   - Launch RoboCar app
   - Select "WiFi" mode
   - Enter IP: `192.168.4.1`
   - Port: `80`
   - Click "Connect"

4. **Control!**
   - Use default or custom buttons
   - Enjoy stable connection! 🎉

### Option 2: Bluetooth Mode

1. **Upload ESP32/Arduino Code**
   - Use `esp32_dual_mode.ino` for ESP32
   - OR use `arduino_example.ino` for Arduino + HC-05

2. **Pair Device**
   - Go to phone Bluetooth settings
   - Pair with "RoboCar-ESP32" or "HC-05"

3. **Open App**
   - Launch RoboCar app
   - Select "Bluetooth" mode
   - Choose your device from list
   - Click on device to connect

4. **Control!**
   - Use default or custom buttons
   - Works great for short range!

## 🎮 Creating Custom Buttons

### Via App (Easy Method)

1. Open RoboCar app
2. Tap "Customize Buttons" on main screen
3. Tap "+ Add Button"
4. Enter:
   - **Label**: What shows on button (e.g., "HORN")
   - **Command**: What to send (e.g., "H")
5. Tap "Add"
6. Tap "Save" when done

### Example Custom Buttons

```
Button Label    Command     Description
───────────────────────────────────────
HORN            H           Activate horn
LIGHTS ON       X           Turn on lights
LIGHTS OFF      Y           Turn off lights
TURBO           T           High speed mode
SLOW            W           Low speed mode
SPIN            P           Spin in place
REVERSE BEEP    E           Reverse with beeper
AUTO MODE       A           Autonomous mode
```

## 🔧 ESP32 Dual-Mode Setup

### Hardware Connections

```
ESP32 Pin    L298N Pin    Description
─────────────────────────────────────────
GPIO 26  →   IN1         Left motor direction 1
GPIO 27  →   IN2         Left motor direction 2
GPIO 33  →   IN3         Right motor direction 1
GPIO 14  →   IN4         Right motor direction 2
GPIO 25  →   ENA         Left motor speed (PWM)
GPIO 32  →   ENB         Right motor speed (PWM)
GND      →   GND         Common ground
```

### WiFi Configuration

Edit in `esp32_dual_mode.ino`:
```cpp
const char* ap_ssid = "RoboCar";        // WiFi name
const char* ap_password = "12345678";   // WiFi password (min 8 chars)
```

### Access Points

After uploading:
- **Bluetooth Name**: `RoboCar-ESP32`
- **WiFi Network**: `RoboCar`
- **WiFi Password**: `12345678`
- **IP Address**: `192.168.4.1`
- **Port**: `80`

## 📊 Comparison: Bluetooth vs WiFi

| Feature | Bluetooth | WiFi |
|---------|-----------|------|
| **Range** | ~10 meters | ~50 meters |
| **Stability** | Good | Excellent |
| **Speed** | Fast | Very Fast |
| **Setup** | Easy (pair once) | Very Easy (type IP) |
| **Latency** | 50-100ms | 20-50ms |
| **Interference** | Can drop | Very stable |
| **Battery** | Good | Moderate |
| **Best For** | Indoor, short range | Outdoor, long range |

**Recommendation**: Use WiFi for best performance!

## 🎯 Command Protocol

### Default Commands

| Command | Action | Bluetooth | WiFi |
|---------|--------|-----------|------|
| F | Forward | ✅ | ✅ |
| B | Backward | ✅ | ✅ |
| L | Left | ✅ | ✅ |
| R | Right | ✅ | ✅ |
| S | Stop | ✅ | ✅ |

### Custom Commands (Add in ESP32 code)

```cpp
case 'H':
  activateHorn();
  break;
case 'X':
  toggleLights();
  break;
case '1':
  setSpeed(100);  // Low speed
  break;
case '3':
  setSpeed(255);  // High speed
  break;
```

## 📱 App Screens

### 1. Mode Selection
Choose Bluetooth or WiFi connection

### 2. Bluetooth Device Selection
Shows list of paired Bluetooth devices

### 3. WiFi Configuration
Enter ESP32 IP address and port

### 4. Controller
Grid of custom buttons for control

### 5. Button Editor
Add, edit, delete custom buttons

## 🛠️ Advanced Features

### Adding Sensors to ESP32

```cpp
// Add ultrasonic sensor
#define TRIG_PIN 5
#define ECHO_PIN 18

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

// In handleCommand(), add:
case 'D':  // Distance check
  int distance = getDistance();
  SerialBT.println("Distance: " + String(distance) + "cm");
  break;
```

### Adding Speed Control

```cpp
int currentSpeed = 200;

case '1': currentSpeed = 100; break;  // Slow
case '2': currentSpeed = 170; break;  // Medium
case '3': currentSpeed = 255; break;  // Fast

// Use currentSpeed instead of MOTOR_SPEED
```

### Auto-Stop Timer

```cpp
unsigned long lastCommandTime = 0;
#define TIMEOUT 1000  // Stop after 1 second of no commands

void loop() {
  // ... existing code ...
  
  if (millis() - lastCommandTime > TIMEOUT) {
    stopMotors();
  }
}

void handleCommand(String command) {
  lastCommandTime = millis();
  // ... rest of code ...
}
```

## 🐛 Troubleshooting

### WiFi Mode Issues

**Can't connect to ESP32 WiFi:**
- Ensure ESP32 is powered on
- Check LED on ESP32 (should be on)
- Try forgetting and reconnecting to "RoboCar" network
- Check password is exactly `12345678`

**Connection timeout:**
- Verify IP is `192.168.4.1`
- Port should be `80`
- Make sure phone is connected to "RoboCar" WiFi
- No other WiFi network is interfering

**Commands not working:**
- Check ESP32 serial monitor for received commands
- Verify motor connections
- Test with default buttons first

### Bluetooth Mode Issues

**Device not found:**
- Pair in phone's Bluetooth settings first
- Make sure Bluetooth is enabled on phone
- ESP32 Bluetooth name should be "RoboCar-ESP32"

**Connection drops:**
- Stay within 10 meters
- Remove obstacles between phone and ESP32
- Switch to WiFi mode for better stability

### Custom Buttons

**Buttons not saving:**
- Wait for "Buttons saved" toast message
- Check app permissions
- Try restarting app

**Custom command not working:**
- Verify command is added to ESP32 `handleCommand()` function
- Check serial monitor to see if command is received
- Commands are case-sensitive by default

## 📦 File Structure

```
RoboCar/
├── app/src/main/java/com/alaotach/robocar/
│   ├── MainActivity.kt          # Main app with all screens
│   ├── ConnectionManager.kt     # Handles both Bluetooth & WiFi
│   ├── BluetoothManager.kt      # Bluetooth-only (backup)
│   ├── WiFiManager.kt           # WiFi-only (backup)
│   ├── Models.kt                # Data classes for buttons
│   ├── PreferencesManager.kt    # Save/load settings
│   └── ui/theme/                # App theme
├── esp32_dual_mode.ino          # ESP32 with Bluetooth + WiFi
├── esp32_bluetooth_example.ino  # ESP32 Bluetooth only
├── arduino_example.ino          # Arduino + HC-05
└── README_DUAL_MODE.md          # This file
```

## 🎓 Learning Resources

### Adding More Features

**Speed indicators:**
- Add LED strip to show current speed
- Send speed level back to app via Bluetooth/WiFi

**Battery monitor:**
- Add voltage sensor to ESP32
- Display battery level in app

**Obstacle detection:**
- Add ultrasonic sensors
- Auto-stop when obstacle detected
- Show distance in app

**Camera streaming:**
- Add ESP32-CAM module
- Stream video to app via WiFi

## 🌟 Tips for Best Experience

1. **Use WiFi mode** for outdoor/long-range control
2. **Use Bluetooth** when you want simpler setup
3. **Customize buttons** for your specific robot features
4. **Add sensors** and create buttons for sensor readings
5. **Test commands** with serial monitor before adding to app
6. **Keep ESP32 powered** with good battery (7.4V recommended)
7. **Mount ESP32** securely on robot chassis

## 🔮 Future Enhancement Ideas

- [ ] Video streaming integration
- [ ] Voice control commands
- [ ] Joystick mode (analog control)
- [ ] Record and replay movement sequences
- [ ] Multiple robot control (fleet mode)
- [ ] Obstacle avoidance auto-mode
- [ ] Line following mode
- [ ] Bluetooth Low Energy (BLE) support
- [ ] Export/import button configurations
- [ ] Dark/light theme toggle

---

**Enjoy your fully customizable, dual-mode RoboCar! 🚗💨**

For questions or issues, check the troubleshooting section or serial monitor output.
