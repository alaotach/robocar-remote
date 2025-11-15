// ESP32 Classic Bluetooth RoboCar Controller
// Compatible with the Android RoboCar app
// Uses ESP32 built-in Bluetooth (Classic, not BLE)

#include "BluetoothSerial.h"

// Check if Bluetooth is available
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` and enable it
#endif

BluetoothSerial SerialBT;

// Motor driver pins for L298N
#define ENA 25  // Left motor PWM (use PWM capable pins)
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

void setup() {
  // Initialize serial for debugging
  Serial.begin(115200);
  
  // Initialize Bluetooth with device name "RoboCar-ESP32"
  // This is the name that will appear in the Android app
  SerialBT.begin("RoboCar-ESP32");
  Serial.println("Bluetooth Started! Device name: RoboCar-ESP32");
  Serial.println("Pair with your Android device and connect.");
  
  // Configure motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configure PWM for motor speed control
  ledcSetup(PWM_CHANNEL_A, PWM_FREQ, PWM_RESOLUTION);
  ledcSetup(PWM_CHANNEL_B, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(ENA, PWM_CHANNEL_A);
  ledcAttachPin(ENB, PWM_CHANNEL_B);
  
  // Stop motors initially
  stopMotors();
  
  Serial.println("RoboCar Ready!");
}

void loop() {
  // Check if data is available from Bluetooth
  if (SerialBT.available()) {
    char command = SerialBT.read();
    
    // Debug print
    Serial.print("Received command: ");
    Serial.println(command);
    
    // Execute command
    switch(command) {
      case 'F':
        Serial.println("Moving Forward");
        moveForward();
        break;
      case 'B':
        Serial.println("Moving Backward");
        moveBackward();
        break;
      case 'L':
        Serial.println("Turning Left");
        turnLeft();
        break;
      case 'R':
        Serial.println("Turning Right");
        turnRight();
        break;
      case 'S':
        Serial.println("Stopping");
        stopMotors();
        break;
      default:
        Serial.println("Unknown command");
        break;
    }
  }
  
  delay(10); // Small delay to prevent overwhelming the CPU
}

// Move forward
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
}

// Move backward
void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
}

// Turn left (left motor backward, right motor forward)
void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
}

// Turn right (left motor forward, right motor backward)
void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(PWM_CHANNEL_A, MOTOR_SPEED);
  ledcWrite(PWM_CHANNEL_B, MOTOR_SPEED);
}

// Stop all motors
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, 0);
  ledcWrite(PWM_CHANNEL_B, 0);
}

// Optional: Callback when Bluetooth connection state changes
void callback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param) {
  if (event == ESP_SPP_SRV_OPEN_EVT) {
    Serial.println("Client Connected");
  }
  if (event == ESP_SPP_CLOSE_EVT) {
    Serial.println("Client Disconnected");
    stopMotors(); // Stop motors when disconnected
  }
}
