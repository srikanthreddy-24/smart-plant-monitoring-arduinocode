#include <Servo.h>
#include <LiquidCrystal.h>

// Pin Definitions
const int trigPin = 8;          // Ultrasonic Sensor Trigger Pin
const int echoPin = 9;         // Ultrasonic Sensor Echo Pin
const int servo1Pin = 7;        // Servo Motor 1 Pin (for continuous movement)
const int servo2Pin = 6;        // Servo Motor 2 Pin (for rain shed)
const int moisturePin = A0;     // Soil Moisture Sensor Pin
const int rainPin = A1;         // Rain Drop Sensor Pin
const int buzzerPin = 10;        // Buzzer Pin
const int ledPin = 11;           // LED Pin (for rain indication)

// LCD Pins
const int rs = 13, en = 12, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Servo Objects
Servo servo1;  // Servo for continuous movement
Servo servo2;  // Servo for rain shed

// Variables
long duration;
int distance;
int moistureValue;
int rainValue;
bool isRaining = false;
int servo1Position = 0;  // Current position of Servo 1
int servo1Direction = 1; // Direction of Servo 1 movement (1 = forward, -1 = backward)

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.print("System Ready");

  // Initialize Servos
  servo1.attach(servo1Pin);  // Attach Servo 1
  servo2.attach(servo2Pin);  // Attach Servo 2
  servo1.write(servo1Position);  // Start position for Servo 1
  servo2.write(0);              // Start position for Servo 2 (shed open)

  // Initialize Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(moisturePin, INPUT);
  pinMode(rainPin, INPUT);

  // Wait for sensors to stabilize
  delay(1000);
}

void loop() {
  // Ultrasonic Sensor Logic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  // Calculate distance in cm

  // Buzzer Logic: Sound only if obstacle is detected
  if (distance <= 20) {  // If object is within 20 cm
    tone(buzzerPin, 1000);  // Activate buzzer (continuous sound)
  } else {
    noTone(buzzerPin);   // Turn off buzzer
  }

  // Servo 1 Logic: Continuous sweeping motion
  servo1Position += servo1Direction;  // Move Servo 1
  servo1.write(servo1Position);       // Update Servo 1 position

  // Change direction if Servo 1 reaches 0 or 180 degrees
  if (servo1Position >= 180 || servo1Position <= 0) {
    servo1Direction *= -1;  // Reverse direction
  }

  // Soil Moisture Sensor Logic
  moistureValue = analogRead(moisturePin);
  lcd.setCursor(0, 0);
  if (moistureValue < 450) {  // Adjust threshold based on calibration
    lcd.print("Soil: Wet    ");
  } else {
    lcd.print("Soil: Dry    ");
  }

  // Rain Drop Sensor Logic
  rainValue = analogRead(rainPin);
  lcd.setCursor(0, 1);
  if (rainValue < 500) {  // Adjust threshold as needed
    lcd.print("Status: Raining");
    isRaining = true;
    digitalWrite(ledPin, HIGH);  // Turn on LED
    servo2.write(90);            // Close shed (move Servo 2 to 90 degrees)
  } else {
    lcd.print("Status: Not Rain");
    isRaining = false;
    digitalWrite(ledPin, LOW);   // Turn off LED
    servo2.write(0);             // Open shed (move Servo 2 to 0 degrees)
  }

  // Small delay for stability
  delay(15);  // Adjust delay for smoother Servo 1 movement
}