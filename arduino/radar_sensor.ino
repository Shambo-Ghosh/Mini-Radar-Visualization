#include <ESP32Servo.h>

// =========================================================================
// MINI RADAR VISUALIZATION SYSTEM - HARDWARE FIRMWARE (ESP32)
// Author: Shambo Ghosh
// Date: 20th May 2026
// =========================================================================

// Pin Definitions
const int trigPin = 12;  // Trig Pin connected to ESP32 GPIO 12 (Output)
const int echoPin = 14;  // Echo Pin connected to ESP32 GPIO 14 (Input via 5V->3.3V Divider)
const int servoPin = 13; // Servo signal Pin connected to ESP32 GPIO 13 (PWM)

long duration;
int distance;

Servo myServo; 

void setup() {
  // Initialize pins
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT); 
  
  // Initialize hardware serial for high-speed telemetry
  Serial.begin(115200); 
  
  // ESP32 Servo configuration
  // standard SG90 motor operates at 50Hz (20ms periods)
  myServo.setPeriodHertz(50); 
  // Attaches the servo with standard microsecond ranges (500us to 2400us)
  myServo.attach(servoPin, 500, 2400); 
}

void loop() {
  // Sweep from 15 to 165 degrees
  for (int i = 15; i <= 165; i++) {  
    myServo.write(i);
    delay(30); // Allow physical motor to rotate and settle
    distance = calculateDistance();
    
    sendData(i, distance);
  }
  
  // Sweep back from 165 to 15 degrees
  for (int i = 165; i > 15; i--) {  
    myServo.write(i);
    delay(30); // Allow physical motor to rotate and settle
    distance = calculateDistance();
    
    sendData(i, distance);
  }
}

/**
 * Calculates the distance to the nearest target in centimeters
 * by measuring the round-trip flight time of an ultrasonic pulse.
 */
int calculateDistance() { 
  // Ensure trigger pin is low
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  
  // Send a 10 microsecond HIGH pulse to trigger sensor emission
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read duration of echo pulse in microseconds
  duration = pulseIn(echoPin, HIGH); 
  
  // Distance = (Time of flight / 2) * Speed of sound (0.0343 cm/us)
  distance = duration * 0.034 / 2;
  return distance;
}

/**
 * Transmits structured telemetry over serial in "angle,distance." format
 * matching the parser specification of the Processing visualization frontend.
 */
void sendData(int angle, int dist) {
  Serial.print(angle); 
  Serial.print(","); 
  Serial.print(dist); 
  Serial.print("."); 
}
