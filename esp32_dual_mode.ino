/*
 * ESP32 Dual-Mode RoboCar Controller
 * Supports BOTH Bluetooth Serial AND WiFi Web Server simultaneously
 * Works with the RoboCar Android app
 * 
 * Features:
 * - Bluetooth Classic (Serial)
 * - WiFi Access Point with Web Server
 * - Same command protocol for both modes
 * - L298N motor driver support
 * - Customizable commands
 */

#include <WiFi.h>
#include <WebServer.h>
#include "BluetoothSerial.h"

// Check if Bluetooth is enabled
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` and enable it
#endif

BluetoothSerial SerialBT;
WebServer server(80);

// WiFi Access Point credentials
const char* ap_ssid = "RoboCar";
const char* ap_password = "12345678";  // Min 8 characters

// Motor driver pins (L298N)
#define ENA 25  // Left motor PWM
#define IN1 26  // Left motor direction
#define IN2 27  // Left motor direction
#define ENB 32  // Right motor PWM
#define IN3 33  // Right motor direction
#define IN4 14  // Right motor direction

// PWM settings
#define PWM_FREQ 5000
#define PWM_RESOLUTION 8
#define PWM_CHANNEL_A 0
#define PWM_CHANNEL_B 1

// Motor speed (0-255)
#define MOTOR_SPEED 200

// Connection status LED (optional)
#define LED_PIN 2

void setup() {
  Serial.begin(115200);
  Serial.println("=== RoboCar Dual-Mode Controller ===");
  
  // Setup motors
  setupMotors();
  
  // Setup Bluetooth
  setupBluetooth();
  
  // Setup WiFi Access Point
  setupWiFi();
  
  // Setup Web Server routes
  setupWebServer();
  
  // LED indicator
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  
  Serial.println("System Ready!");
  Serial.println("Bluetooth Name: RoboCar-ESP32");
  Serial.println("WiFi AP: RoboCar");
  Serial.println("WiFi Password: 12345678");
  Serial.println("IP Address: " + WiFi.softAPIP().toString());
  Serial.println("=====================================");
}

void loop() {
  // Handle Bluetooth commands
  if (SerialBT.available()) {
    String command = SerialBT.readStringUntil('\n');
    command.trim();
    handleCommand(command);
    Serial.println("BT Command: " + command);
  }
  
  // Handle WiFi web server
  server.handleClient();
  
  delay(10);
}

//===========================================
// Setup Functions
//===========================================

void setupMotors() {
  Serial.println("Setting up motors...");
  
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configure PWM
  ledcSetup(PWM_CHANNEL_A, PWM_FREQ, PWM_RESOLUTION);
  ledcSetup(PWM_CHANNEL_B, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(ENA, PWM_CHANNEL_A);
  ledcAttachPin(ENB, PWM_CHANNEL_B);
  
  stopMotors();
  Serial.println("Motors ready");
}

void setupBluetooth() {
  Serial.println("Starting Bluetooth...");
  SerialBT.begin("RoboCar-ESP32");
  Serial.println("Bluetooth ready");
}

void setupWiFi() {
  Serial.println("Starting WiFi Access Point...");
  
  WiFi.softAP(ap_ssid, ap_password);
  IPAddress IP = WiFi.softAPIP();
  
  Serial.print("AP IP address: ");
  Serial.println(IP);
}

void setupWebServer() {
  Serial.println("Starting Web Server...");
  
  // Status endpoint
  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", "RoboCar OK");
  });
  
  // Control endpoint
  server.on("/control", HTTP_GET, []() {
    if (server.hasArg("cmd")) {
      String command = server.arg("cmd");
      handleCommand(command);
      server.send(200, "text/plain", "Command received: " + command);
      Serial.println("WiFi Command: " + command);
    } else {
      server.send(400, "text/plain", "Missing cmd parameter");
    }
  });
  
  // Root endpoint
  server.on("/", HTTP_GET, []() {
    String html = "<html><head><title>RoboCar</title></head>";
    html += "<body><h1>RoboCar Controller</h1>";
    html += "<p>Use the Android app to control</p>";
    html += "<p>Endpoints:</p>";
    html += "<ul>";
    html += "<li>/status - Check status</li>";
    html += "<li>/control?cmd=F - Send command</li>";
    html += "</ul>";
    html += "<p>Commands: F (Forward), B (Backward), L (Left), R (Right), S (Stop)</p>";
    html += "</body></html>";
    server.send(200, "text/html", html);
  });
  
  server.begin();
  Serial.println("Web Server ready");
}

//===========================================
// Command Handler
//===========================================

void handleCommand(String command) {
  // Support single character or full command
  if (command.length() == 0) return;
  
  char cmd = command.charAt(0);
  
  switch(cmd) {
    case 'F':
    case 'f':
      moveForward();
      break;
    case 'B':
    case 'b':
      moveBackward();
      break;
    case 'L':
    case 'l':
      turnLeft();
      break;
    case 'R':
    case 'r':
      turnRight();
      break;
    case 'S':
    case 's':
      stopMotors();
      break;
    default:
      Serial.println("Unknown command: " + command);
      break;
  }
}

//===========================================
// Motor Control Functions
//===========================================

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
  blinkLED();
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
  blinkLED();
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
  blinkLED();
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
  blinkLED();
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, 0);
  ledcWrite(PWM_CHANNEL_B, 0);
}

void blinkLED() {
  digitalWrite(LED_PIN, LOW);
  delay(50);
  digitalWrite(LED_PIN, HIGH);
}
