/*
 * ESP32 Dual-Mode RC Car Controller
 * Compatible with RoboCar Android App
 * 
 * Supports BOTH Bluetooth AND WiFi simultaneously!
 * Uses your existing pin configuration
 * 
 * Author: Updated for dual-mode operation
 * Date: November 2025
 */

#include <WiFi.h>
#include <WebServer.h>
#include "BluetoothSerial.h"

// Check if Bluetooth is enabled
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please enable it in menuconfig
#endif

BluetoothSerial SerialBT;
WebServer server(80);

// WiFi Access Point credentials
const char* ap_ssid = "RoboCar";
const char* ap_password = "12345678";  // Minimum 8 characters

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
  Serial.println("\n\n");
  Serial.println("╔════════════════════════════════════════╗");
  Serial.println("║  ESP32 Dual-Mode RC Car Controller    ║");
  Serial.println("║  Bluetooth + WiFi Support              ║");
  Serial.println("╚════════════════════════════════════════╝");
  
  // Setup motors
  setupMotors();
  
  // Setup Bluetooth
  setupBluetooth();
  
  // Setup WiFi Access Point
  setupWiFi();
  
  // Setup Web Server
  setupWebServer();
  
  Serial.println("\n✅ System Ready!");
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  Serial.println("📱 Bluetooth Name: ESP32-RC-Car");
  Serial.println("📡 WiFi Network:   RoboCar");
  Serial.println("🔑 WiFi Password:  12345678");
  Serial.println("🌐 IP Address:     " + WiFi.softAPIP().toString());
  Serial.println("🎮 Commands: F(Forward) B(Backward) L(Left) R(Right) S(Stop)");
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
}

void loop() {
  // Handle Bluetooth commands
  if (SerialBT.available()) {
    command = SerialBT.read();
    handleCommand(command, "Bluetooth");
  }
  
  // Handle WiFi web server
  server.handleClient();
  
  delay(10);
}

//===========================================
// Setup Functions
//===========================================

void setupMotors() {
  Serial.println("⚙️  Setting up motors...");
  
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(LED, OUTPUT);
  
  stopCar();
  digitalWrite(LED, LOW);
  
  Serial.println("   ✓ Motors configured");
}

void setupBluetooth() {
  Serial.println("📱 Starting Bluetooth...");
  SerialBT.begin("ESP32-RC-Car");
  Serial.println("   ✓ Bluetooth ready");
}

void setupWiFi() {
  Serial.println("📡 Starting WiFi Access Point...");
  
  WiFi.softAP(ap_ssid, ap_password);
  IPAddress IP = WiFi.softAPIP();
  
  Serial.print("   ✓ AP IP address: ");
  Serial.println(IP);
}

void setupWebServer() {
  Serial.println("🌐 Starting Web Server...");
  
  // Status endpoint - for connection testing
  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", "ESP32-RC-Car OK");
  });
  
  // Control endpoint - receives commands from Android app
  server.on("/control", HTTP_GET, []() {
    if (server.hasArg("cmd")) {
      String cmd = server.arg("cmd");
      handleCommand(cmd.charAt(0), "WiFi");
      server.send(200, "text/plain", "OK: " + cmd);
    } else {
      server.send(400, "text/plain", "Error: Missing cmd parameter");
    }
  });
  
  // Root endpoint - info page
  server.on("/", HTTP_GET, []() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>ESP32 RC Car</title>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>";
    html += "body{font-family:Arial;text-align:center;background:#1e1e1e;color:#fff;padding:20px;}";
    html += "h1{color:#4CAF50;} .info{background:#2e2e2e;padding:15px;border-radius:10px;margin:10px;}";
    html += "button{background:#4CAF50;color:white;border:none;padding:20px 40px;font-size:18px;";
    html += "margin:10px;border-radius:10px;cursor:pointer;} button:active{background:#45a049;}";
    html += "</style></head><body>";
    html += "<h1>🚗 ESP32 RC Car</h1>";
    html += "<div class='info'><h3>Connection Info</h3>";
    html += "<p>📱 Bluetooth: ESP32-RC-Car</p>";
    html += "<p>📡 WiFi: RoboCar</p>";
    html += "<p>🌐 IP: " + WiFi.softAPIP().toString() + "</p></div>";
    html += "<div class='info'><h3>Test Controls</h3>";
    html += "<button onclick=\"fetch('/control?cmd=F')\">⬆️ Forward</button><br>";
    html += "<button onclick=\"fetch('/control?cmd=L')\">⬅️ Left</button>";
    html += "<button onclick=\"fetch('/control?cmd=S')\">⏹️ Stop</button>";
    html += "<button onclick=\"fetch('/control?cmd=R')\">➡️ Right</button><br>";
    html += "<button onclick=\"fetch('/control?cmd=B')\">⬇️ Backward</button>";
    html += "</div><p>Use the Android app for full control!</p>";
    html += "</body></html>";
    server.send(200, "text/html", html);
  });
  
  server.begin();
  Serial.println("   ✓ Web Server ready");
}

//===========================================
// Command Handler
//===========================================

void handleCommand(char cmd, String source) {
  Serial.print("📥 [");
  Serial.print(source);
  Serial.print("] Command: ");
  Serial.println(cmd);
  
  switch (cmd) {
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
      
    // LED control (custom buttons)
    case '1':
      digitalWrite(LED, HIGH);
      Serial.println("   💡 LED ON");
      break;
      
    case '0':
      digitalWrite(LED, LOW);
      Serial.println("   💡 LED OFF");
      break;
      
    // Speed control (custom buttons)
    case '3':
      speedValue = 255;
      Serial.println("   ⚡ Speed: FAST");
      break;
      
    case '2':
      speedValue = 170;
      Serial.println("   ⚡ Speed: MEDIUM");
      break;
      
    case 'W':
    case 'w':
      speedValue = 100;
      Serial.println("   🐌 Speed: SLOW");
      break;
      
    default:
      Serial.println("   ❌ Unknown command");
      break;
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
  Serial.println("   ⬆️  Forward");
}

void backward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("   ⬇️  Backward");
}

void left() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue / 2);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  blinkLED();
  Serial.println("   ⬅️  Left");
}

void right() {
  analogWrite(ENA, speedValue / 2);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("   ➡️  Right");
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("   ⏹️  Stop");
}

void blinkLED() {
  digitalWrite(LED, HIGH);
  delay(50);
  digitalWrite(LED, LOW);
}
