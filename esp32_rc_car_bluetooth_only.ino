/*
 * ESP32 Bluetooth-Only RC Car Controller
 * Compatible with RoboCar Android App (Bluetooth Mode)
 * 
 * Simpler version - Bluetooth only (no WiFi)
 * Uses your existing pin configuration
 */

#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please enable it in Arduino IDE Tools menu
#endif

BluetoothSerial SerialBT;

// Motor pins (your configuration)
#define ENA 23
#define ENB 19
#define IN1 22
#define IN2 21
#define IN3 18
#define IN4 5

// LED indicator
#define LED 2

// Motor speed
int speedValue = 200;

// Command storage
char command;

void setup() {
  Serial.begin(9600);
  Serial.println("\n╔═══════════════════════════════════╗");
  Serial.println("║  ESP32 Bluetooth RC Car           ║");
  Serial.println("╚═══════════════════════════════════╝");
  
  // Initialize Bluetooth
  SerialBT.begin("ESP32-RC-Car");
  Serial.println("📱 Bluetooth: ESP32-RC-Car");
  Serial.println("🎮 Commands: F B L R S");
  
  // Setup motor pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(LED, OUTPUT);
  
  // Initial state
  stopCar();
  digitalWrite(LED, LOW);
  
  Serial.println("✅ Ready! Pair with 'ESP32-RC-Car'\n");
}

void loop() {
  if (SerialBT.available()) {
    command = SerialBT.read();
    Serial.print("📥 Received: ");
    Serial.println(command);
    
    switch (command) {
      case 'F':
      case 'f':
        forward();
        break;
        
      case 'B':
      case 'b':
        backward();
        break;
        
      case 'L':
      case 'l':
        left();
        break;
        
      case 'R':
      case 'r':
        right();
        break;
        
      case 'S':
      case 's':
        stopCar();
        break;
        
      // Custom commands (use with custom buttons in app)
      case '1':
        digitalWrite(LED, HIGH);
        Serial.println("💡 LED ON");
        break;
        
      case '0':
        digitalWrite(LED, LOW);
        Serial.println("💡 LED OFF");
        break;
        
      case '3':  // Fast speed
        speedValue = 255;
        Serial.println("⚡ FAST mode");
        break;
        
      case '2':  // Medium speed
        speedValue = 170;
        Serial.println("⚡ MEDIUM mode");
        break;
        
      case 'W':  // Slow speed
      case 'w':
        speedValue = 100;
        Serial.println("🐌 SLOW mode");
        break;
        
      default:
        Serial.println("❌ Unknown command");
        break;
    }
  }
}

//===========================================
// Motor Control Functions
//===========================================

void forward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  blinkLED();
  Serial.println("⬆️  Forward");
}

void backward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("⬇️  Backward");
}

void left() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue / 2);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  blinkLED();
  Serial.println("⬅️  Left");
}

void right() {
  analogWrite(ENA, speedValue / 2);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("➡️  Right");
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("⏹️  Stop");
}

void blinkLED() {
  digitalWrite(LED, HIGH);
  delay(50);
  digitalWrite(LED, LOW);
}
