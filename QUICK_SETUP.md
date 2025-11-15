# 🚗 RoboCar - Quick Setup Guide

## 🎯 Choose Your Mode

### Option A: WiFi Mode (RECOMMENDED ⭐)
**Why?** More stable, longer range, better performance

```
1. Upload esp32_dual_mode.ino to ESP32
2. Phone WiFi → Connect to "RoboCar" (password: 12345678)
3. App → WiFi mode → IP: 192.168.4.1 → Connect
4. Done! Control your robot 🎮
```

### Option B: Bluetooth Mode
**Why?** Simpler pairing, works with Arduino + HC-05

```
1. Upload esp32_dual_mode.ino (ESP32) OR arduino_example.ino (Arduino)
2. Phone Bluetooth → Pair "RoboCar-ESP32" or "HC-05"
3. App → Bluetooth mode → Select device → Connect
4. Done! Control your robot 🎮
```

## 🎨 Custom Buttons in 30 Seconds

```
1. Main screen → "Customize Buttons"
2. "+ Add Button"
3. Label: "HORN"
   Command: "H"
4. Tap "Add"
5. Tap "Save"
6. Done! New button appears 🔘
```

## 📊 Feature Comparison

| What | Bluetooth | WiFi |
|------|-----------|------|
| Range | 10m | 50m |
| Stability | 😊 Good | 😍 Excellent |
| Setup | Pair once | Type IP once |
| Speed | Fast | Very Fast |
| **Best for** | Indoor | Outdoor |

## 🔧 Default ESP32 Settings

```
Bluetooth Name: RoboCar-ESP32
WiFi Network:   RoboCar
WiFi Password:  12345678
IP Address:     192.168.4.1
Port:           80
```

## 🎮 Default Buttons

| Button | Command | What it does |
|--------|---------|--------------|
| FORWARD | F | Move forward |
| BACKWARD | B | Move backward |
| LEFT | L | Turn left |
| RIGHT | R | Turn right |
| STOP | S | Stop all motors |

## ⚡ Add Custom Commands (ESP32)

Open `esp32_dual_mode.ino`, find `handleCommand()`, add:

```cpp
case 'H':
  // Your horn code here
  digitalWrite(HORN_PIN, HIGH);
  delay(200);
  digitalWrite(HORN_PIN, LOW);
  break;
```

Then create button in app:
- Label: "HORN"
- Command: "H"

## 🐛 Quick Fixes

**WiFi won't connect?**
→ Check phone is on "RoboCar" network
→ IP must be 192.168.4.1

**Bluetooth won't pair?**
→ Pair in phone Settings first
→ Then use app

**Motors don't move?**
→ Check wiring (see README)
→ Check power supply
→ Test with serial monitor

**Custom button not working?**
→ Add command to ESP32 code first
→ Then create button in app

## 📱 App Screens Flow

```
Mode Selection
    ↓
[Bluetooth]              [WiFi]
    ↓                      ↓
Device List           IP Address
    ↓                      ↓
Controller  ← → Button Editor
```

## 🎓 Example Custom Buttons

```
Label: "HORN"        Command: "H"   → Sound horn
Label: "LIGHTS"      Command: "X"   → Toggle lights
Label: "FAST"        Command: "3"   → High speed
Label: "SLOW"        Command: "1"   → Low speed
Label: "TURBO"       Command: "T"   → Maximum speed
Label: "SPIN"        Command: "P"   → Spin in place
Label: "DISTANCE"    Command: "D"   → Check distance
Label: "AUTO"        Command: "A"   → Auto mode
```

## 🚀 Pro Tips

1. **WiFi is faster** - Use for races and outdoor
2. **Customize everything** - Make buttons for all your features
3. **Test via Serial Monitor** - Debug commands easily
4. **Keep batteries charged** - Low voltage = weird behavior
5. **Add sensors** - Ultrasonic, IR, anything!
6. **Share configs** - Export your custom buttons

## 📦 What You Need

### Hardware
- ESP32 board (or Arduino + HC-05)
- L298N motor driver
- 2x DC motors
- Battery (7.4V recommended)
- Robot chassis
- Wires

### Software
- Arduino IDE with ESP32 support
- This Android app
- USB cable for programming

## 🎯 Success Checklist

- [ ] ESP32 code uploaded
- [ ] Motors wired to L298N
- [ ] L298N wired to ESP32
- [ ] Power connected (check voltage!)
- [ ] Phone connected to WiFi/Bluetooth
- [ ] App shows "Connected"
- [ ] Buttons respond immediately
- [ ] Robot moves as expected

## 🌟 Next Steps

- Add more sensors (ultrasonic, IR, etc.)
- Create custom movement patterns
- Add LED indicators
- Implement speed control
- Add auto-stop safety feature
- Build obstacle avoidance
- Add camera for FPV

---

**You're all set! Start controlling your robot!** 🎉

Need help? Check:
- README_DUAL_MODE.md (detailed guide)
- ESP32 Serial Monitor (debug output)
- App toast messages (error info)
