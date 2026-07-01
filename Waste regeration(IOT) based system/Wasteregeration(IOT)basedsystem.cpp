#include <Servo.h>

// Create Servo Object
Servo myServo;

// Pin Definitions
const int irPin = 3;
const int moisturePin = A0;
const int servoPin = 9;

// Moisture Threshold
const int threshold = 700;

void setup() {
  pinMode(irPin, INPUT);

  Serial.begin(9600);

  myServo.attach(servoPin);
  myServo.write(90);   // Initial Center Position

  Serial.println("=== Smart Waste Segregation System ===");
}

void loop() {

  int irValue = digitalRead(irPin);

  // Object detected
  if (irValue == LOW) {

    Serial.println("\nObject Detected");

    // Read moisture sensor
    int moistureValue = analogRead(moisturePin);

    Serial.print("Moisture Value: ");
    Serial.println(moistureValue);

    // Wet Waste
    if (moistureValue > threshold) {

      Serial.println("Wet Waste");

      myServo.write(160);
      delay(2000);

    }

    // Dry Waste
    else {

      Serial.println("Dry Waste");

      myServo.write(20);
      delay(2000);

    }

    // Return to center
    myServo.write(90);
    delay(1500);

    // Wait until object is removed
    while (digitalRead(irPin) == LOW) {
      delay(100);
    }

  }

  delay(200);
}