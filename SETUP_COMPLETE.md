# 🎉 RoboCar Project - Complete Setup Guide

## ✅ What You Have Now

### 📱 Android App (Dual-Mode with Custom Buttons)
- **Built Successfully!** ✓
- APK Location: `app/build/outputs/apk/debug/app-debug.apk`

**Features:**
- ✅ Bluetooth Mode - Classic Bluetooth connection
- ✅ WiFi Mode - Stable HTTP connection (RECOMMENDED)
- ✅ Custom Buttons - Add unlimited buttons with your own commands
- ✅ Button Editor - Edit, delete, rearrange buttons
- ✅ Auto-save Settings - Remembers your preferences
- ✅ Mode Selection - Choose Bluetooth or WiFi on startup

### 🤖 ESP32 Code (3 Versions)

#### 1. **`esp32_rc_car_wifi_only.ino`** ⭐ RECOMMENDED
**WiFi only - Most stable!**
- Creates "RoboCar" WiFi network
- Web server on port 80
- IP: 192.168.4.1
- Works with your pin configuration
- Includes web interface for testing

#### 2. **`esp32_rc_car_bluetooth_only.ino`**
**Bluetooth only - Simpler**
- Bluetooth name: "ESP32-RC-Car"
- Classic Bluetooth Serial
- Works with your pin configuration
- No WiFi needed

#### 3. **`esp32_rc_car_dual_mode.ino`**
**Both Bluetooth AND WiFi**
- Supports both simultaneously!
- Switch between modes without reprogramming
- Maximum flexibility

---

## 🚀 Quick Start Guide

### Option A: WiFi Mode (RECOMMENDED - Most Stable)

#### Step 1: Upload ESP32 Code
```
1. Open Arduino IDE
2. Open: esp32_rc_car_wifi_only.ino
3. Select Board: ESP32 Dev Module
4. Select Port: Your ESP32 port
5. Click Upload
6. Wait for "Done uploading"
```

#### Step 2: Connect Phone to ESP32 WiFi
```
1. Go to Phone Settings → WiFi
2. Connect to "RoboCar"
3. Password: 12345678
4. Wait for connection
```

#### Step 3: Install & Use Android App
```
1. Install: adb install app/build/outputs/apk/debug/app-debug.apk
   OR copy APK to phone and install
2. Open RoboCar app
3. Tap "📡 WiFi"
4. IP Address: 192.168.4.1
5. Port: 80
6. Tap "Connect"
7. Control your car! 🎮
```

---

### Option B: Bluetooth Mode

#### Step 1: Upload ESP32 Code
```
1. Open: esp32_rc_car_bluetooth_only.ino
2. Upload to ESP32
```

#### Step 2: Pair ESP32
```
1. Phone Settings → Bluetooth
2. Find "ESP32-RC-Car"
3. Tap to pair
```

#### Step 3: Use App
```
1. Open RoboCar app
2. Tap "📱 Bluetooth"
3. Select "ESP32-RC-Car"
4. Tap to connect
5. Control! 🎮
```

---

## 🎨 Creating Custom Buttons

### In the App:

```
1. Main screen → "Customize Buttons"
2. Tap "+ Add Button"
3. Enter:
   - Label: "LED ON"
   - Command: "1"
4. Tap "Add"
5. Tap "Save"
6. New button appears on controller!
```

### In ESP32 Code:

The code already supports these commands:
```
F - Forward
B - Backward
L - Left
R - Right
S - Stop
1 - LED ON
0 - LED OFF
3 - Fast speed (255)
2 - Medium speed (170)
W - Slow speed (100)
```

**Add your own:**
```cpp
// In handleCommand() function, add:
case 'H':  // Horn
  digitalWrite(HORN_PIN, HIGH);
  delay(200);
  digitalWrite(HORN_PIN, LOW);
  Serial.println("🔊 HORN");
  break;
```

Then create button in app:
- Label: "HORN"
- Command: "H"

---

## 📊 Your Hardware Setup

### Connections (from your original code):
```
ESP32 Pin    →    L298N Pin
━━━━━━━━━━━━━━━━━━━━━━━━━━
GPIO 23  (ENA) →  Left motor speed
GPIO 19  (ENB) →  Right motor speed
GPIO 22  (IN1) →  Left motor direction 1
GPIO 21  (IN2) →  Left motor direction 2
GPIO 18  (IN3) →  Right motor direction 1
GPIO 5   (IN4) →  Right motor direction 2
GPIO 2   (LED) →  Status LED
```

---

## 🎯 Example Custom Buttons

Create these in the app:

| Label | Command | What it does |
|-------|---------|--------------|
| LED ON | 1 | Turn on LED |
| LED OFF | 0 | Turn off LED |
| FAST | 3 | Max speed (255) |
| MEDIUM | 2 | Medium speed (170) |
| SLOW | W | Low speed (100) |
| HORN | H | Sound horn (add to code) |
| LIGHTS | X | Toggle lights (add to code) |
| SPIN | P | 360° spin (add to code) |

---

## 🧪 Testing

### Test WiFi Connection:
```
1. Connect phone to "RoboCar" WiFi
2. Open browser
3. Go to: http://192.168.4.1
4. You'll see web control interface
5. Test buttons in browser
6. If works → use Android app!
```

### Test Bluetooth:
```
1. Open ESP32 Serial Monitor (9600 baud)
2. Pair phone with ESP32
3. Use app to send commands
4. Watch serial monitor for:
   📥 [Bluetooth] Command: F
   ⬆️  FORWARD
```

---

## 📁 Complete File List

### Android App:
```
✅ MainActivity.kt - Dual-mode app with custom buttons
✅ ConnectionManager.kt - Handles Bluetooth & WiFi
✅ Models.kt - Button data models
✅ PreferencesManager.kt - Settings storage
✅ build.gradle.kts - Dependencies
✅ AndroidManifest.xml - Permissions
```

### ESP32 Code:
```
✅ esp32_rc_car_wifi_only.ino - WiFi only (RECOMMENDED)
✅ esp32_rc_car_bluetooth_only.ino - Bluetooth only
✅ esp32_rc_car_dual_mode.ino - Both WiFi + Bluetooth
```

### Documentation:
```
✅ README_DUAL_MODE.md - Complete guide
✅ QUICK_SETUP.md - Quick reference
✅ THIS_FILE.md - Setup guide
```

---

## 💡 Pro Tips

1. **WiFi is more stable** than Bluetooth - use it for racing!
2. **Test web interface first** at http://192.168.4.1
3. **Check serial monitor** to debug commands
4. **Create custom buttons** for all your features
5. **Adjust speedValue** in code for your motors
6. **Add sensors** and create buttons for them
7. **Keep ESP32 powered** with good battery (7.4V recommended)

---

## 🐛 Troubleshooting

### WiFi won't connect
→ Check phone is on "RoboCar" network
→ Forget network and reconnect
→ IP must be exactly: 192.168.4.1

### Bluetooth won't pair
→ Pair in Settings first, then use app
→ Check ESP32 serial monitor shows "Bluetooth ready"

### Motors don't move
→ Check all wire connections
→ Verify power supply voltage
→ Check serial monitor for received commands
→ Test with web interface first

### App crashes
→ Grant all permissions
→ Clear app data and try again
→ Check logcat for errors

---

## 🎓 Next Steps

### Easy Additions:
- [ ] Add horn/buzzer on GPIO pin
- [ ] Add headlights LEDs
- [ ] Add ultrasonic distance sensor
- [ ] Add speed adjustment buttons
- [ ] Create "auto-stop" safety feature

### Advanced:
- [ ] Add camera for FPV
- [ ] Implement obstacle avoidance
- [ ] Add line following mode
- [ ] Create movement macros
- [ ] Add battery voltage monitoring

---

## ✅ Installation Checklist

- [ ] ESP32 code uploaded
- [ ] ESP32 powered on
- [ ] Motors connected to L298N
- [ ] L298N connected to ESP32
- [ ] Battery connected (7.4V+)
- [ ] Phone connected to WiFi/Bluetooth
- [ ] Android app installed
- [ ] App shows "Connected"
- [ ] Buttons respond immediately
- [ ] Car moves as expected

---

## 🎉 You're All Set!

**What works:**
✅ WiFi control (recommended)
✅ Bluetooth control (backup)
✅ Custom buttons
✅ Button editor
✅ Settings saved
✅ Web interface for testing
✅ Serial monitor debugging

**APK Location:**
`app/build/outputs/apk/debug/app-debug.apk`

**Install command:**
```bash
adb install app/build/outputs/apk/debug/app-debug.apk
```

---

**Happy driving! 🚗💨**

Need help? Check the serial monitor output - it shows all commands received!
