/*
 * ESP32 WiFi-Only RC Car Controller
 * Compatible with RoboCar Android App (WiFi Mode)
 * 
 * WiFi only version - More stable, longer range!
 * Uses your existing pin configuration
 */

#include <WiFi.h>
#include <WebServer.h>

// WiFi Access Point credentials
const char* ap_ssid = "Redmi 12c";
const char* ap_password = "11111111";  // Minimum 8 characters

// Web Server on port 80
WebServer server(80);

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

void setup() {
  Serial.begin(9600);
  Serial.println("\n╔═══════════════════════════════════╗");
  Serial.println("║  ESP32 WiFi RC Car Controller     ║");
  Serial.println("╚═══════════════════════════════════╝");
  
  // Setup motor pins
  setupMotors();
  
  // Setup WiFi Access Point
  setupWiFi();
  
  // Setup Web Server
  setupWebServer();
  
  Serial.println("\n✅ System Ready!");
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  Serial.println("📡 WiFi Network:   RoboCar");
  Serial.println("🔑 WiFi Password:  12345678");
  Serial.println("🌐 IP Address:     " + WiFi.softAPIP().toString());
  Serial.println("📱 Connect your phone to 'RoboCar'");
  Serial.println("🎮 Use Android app in WiFi mode");
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
}

void loop() {
  // Handle WiFi web server requests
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

void setupWiFi() {
  Serial.println("📡 Starting WiFi Access Point...");
  
  // Create WiFi Access Point
  WiFi.softAP(ap_ssid, ap_password);
  
  IPAddress IP = WiFi.softAPIP();
  Serial.print("   ✓ AP IP address: ");
  Serial.println(IP);
  Serial.println("   ✓ WiFi ready");
}

void setupWebServer() {
  Serial.println("🌐 Starting Web Server...");
  
  // Status endpoint - for connection testing
  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", "ESP32-RC-Car OK");
    Serial.println("📊 Status check");
  });
  
  // Control endpoint - receives commands from Android app
  server.on("/control", HTTP_GET, []() {
    if (server.hasArg("cmd")) {
      String cmd = server.arg("cmd");
      handleCommand(cmd);
      server.send(200, "text/plain", "OK: " + cmd);
    } else {
      server.send(400, "text/plain", "Error: Missing cmd parameter");
    }
  });
  
  // Root endpoint - web interface for testing
  server.on("/", HTTP_GET, []() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<title>ESP32 RC Car</title>";
    html += "<style>";
    html += "body{font-family:Arial,sans-serif;text-align:center;background:#1a1a1a;color:#fff;padding:20px;margin:0;}";
    html += "h1{color:#4CAF50;margin:20px 0;}";
    html += ".info{background:#2a2a2a;padding:20px;border-radius:15px;margin:20px auto;max-width:400px;box-shadow:0 4px 6px rgba(0,0,0,0.3);}";
    html += ".info p{margin:10px 0;font-size:16px;}";
    html += ".controls{margin:30px auto;max-width:300px;}";
    html += "button{background:#4CAF50;color:white;border:none;padding:25px;font-size:20px;";
    html += "margin:5px;border-radius:15px;cursor:pointer;min-width:80px;font-weight:bold;";
    html += "box-shadow:0 4px 6px rgba(0,0,0,0.3);transition:all 0.3s;}";
    html += "button:hover{background:#45a049;transform:translateY(-2px);box-shadow:0 6px 8px rgba(0,0,0,0.4);}";
    html += "button:active{background:#3d8b40;transform:translateY(0);box-shadow:0 2px 4px rgba(0,0,0,0.2);}";
    html += ".stop{background:#f44336;} .stop:hover{background:#da190b;}";
    html += ".row{display:flex;justify-content:center;gap:10px;margin:10px 0;}";
    html += ".speed{background:#2196F3;padding:15px;font-size:16px;} .speed:hover{background:#0b7dda;}";
    html += "</style></head><body>";
    html += "<h1>🚗 ESP32 RC Car</h1>";
    
    html += "<div class='info'>";
    html += "<h3>📡 Connection Info</h3>";
    html += "<p>Network: <strong>RoboCar</strong></p>";
    html += "<p>Password: <strong>12345678</strong></p>";
    html += "<p>IP: <strong>" + WiFi.softAPIP().toString() + "</strong></p>";
    html += "</div>";
    
    html += "<div class='info'>";
    html += "<h3>🎮 Test Controls</h3>";
    html += "<div class='controls'>";
    html += "<div class='row'><button onclick=\"send('F')\">⬆️<br>FORWARD</button></div>";
    html += "<div class='row'>";
    html += "<button onclick=\"send('L')\">⬅️<br>LEFT</button>";
    html += "<button class='stop' onclick=\"send('S')\">⏹️<br>STOP</button>";
    html += "<button onclick=\"send('R')\">➡️<br>RIGHT</button>";
    html += "</div>";
    html += "<div class='row'><button onclick=\"send('B')\">⬇️<br>BACKWARD</button></div>";
    html += "</div>";
    html += "</div>";
    
    html += "<div class='info'>";
    html += "<h3>⚡ Speed Control</h3>";
    html += "<div class='row'>";
    html += "<button class='speed' onclick=\"send('W')\">🐌 SLOW</button>";
    html += "<button class='speed' onclick=\"send('2')\">🚶 MEDIUM</button>";
    html += "<button class='speed' onclick=\"send('3')\">⚡ FAST</button>";
    html += "</div>";
    html += "</div>";
    
    html += "<p style='margin-top:30px;color:#888;'>💡 Use the Android app for full control!</p>";
    
    html += "<script>";
    html += "function send(cmd){";
    html += "fetch('/control?cmd='+cmd).then(r=>console.log('Sent:'+cmd));";
    html += "}";
    html += "</script>";
    html += "</body></html>";
    
    server.send(200, "text/html", html);
  });
  
  server.begin();
  Serial.println("   ✓ Web Server ready");
}

//===========================================
// Command Handler
//===========================================

void handleCommand(String cmd) {
  if (cmd.length() == 0) return;
  
  char command = cmd.charAt(0);
  
  Serial.print("📥 [WiFi] Command: ");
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
      Serial.println("   ⚡ Speed: FAST (255)");
      break;
      
    case '2':
      speedValue = 170;
      Serial.println("   ⚡ Speed: MEDIUM (170)");
      break;
      
    case 'W':
    case 'w':
      speedValue = 100;
      Serial.println("   🐌 Speed: SLOW (100)");
      break;
      
    default:
      Serial.println("   ❌ Unknown command: " + String(command));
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
  Serial.println("   ⬆️  FORWARD");
}

void backward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("   ⬇️  BACKWARD");
}

void left() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue / 2);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  blinkLED();
  Serial.println("   ⬅️  LEFT");
}

void right() {
  analogWrite(ENA, speedValue / 2);
  analogWrite(ENB, speedValue);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  blinkLED();
  Serial.println("   ➡️  RIGHT");
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("   ⏹️  STOP");
}

void blinkLED() {
  digitalWrite(LED, HIGH);
  delay(50);
  digitalWrite(LED, LOW);
}
