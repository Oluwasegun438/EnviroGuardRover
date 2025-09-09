#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

// PIR Sensor
#define PIR_PIN 15

// MQ-3 (simulated by potentiometer)
#define MQ3_PIN 39   // ADC input-only

// Buzzer
#define BUZZER_PIN 2

// Ultrasonic sensors (Front, Left, Right)
#define TRIG_F 5
#define ECHO_F 34
#define TRIG_L 19
#define ECHO_L 35
#define TRIG_R 18
#define ECHO_R 36

// Motor Driver Pins
#define IN1 26
#define IN2 27
#define ENA 25
#define IN3 33
#define IN4 14
#define ENB 32

// -------------------- Functions --------------------
long readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999; // no echo
  return duration * 0.034 / 2; // cm
}

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(PIR_PIN, INPUT);
  pinMode(MQ3_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  Serial.println("System Initialized...");
}

// -------------------- Loop --------------------
void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int pirVal = digitalRead(PIR_PIN);
  int gasValue = analogRead(MQ3_PIN);

  long distF = readUltrasonic(TRIG_F, ECHO_F);
  long distL = readUltrasonic(TRIG_L, ECHO_L);
  long distR = readUltrasonic(TRIG_R, ECHO_R);

  lcd.clear();

  // First row: Temperature + Humidity
  lcd.setCursor(0, 0);
  lcd.print("TEMP:"); lcd.print(temp, 1); lcd.print("C");
  lcd.setCursor(11, 0);
  lcd.print("HUM:"); lcd.print(hum, 0); lcd.print("%");

  // Second row: Gas & Human
  lcd.setCursor(0, 1);
  if (gasValue > 2000) {
    lcd.print("⚠ GAS ALERT!");
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("ALERT: Toxic Gas Detected!");
  } else {
    lcd.print("GAS:"); lcd.print(gasValue);
    lcd.setCursor(10, 1);
    lcd.print("HUMAN:"); lcd.print(pirVal ? "Yes" : "No");
    digitalWrite(BUZZER_PIN, LOW);
  }

  // ---------------- Obstacle Avoidance ----------------
  int safeDistance = 20; // cm
  if (distF < safeDistance) {
    stopMotors();
    delay(300);

    // Decide using left & right sensors
    if (distL > distR) {
      turnLeft();
      Serial.println("Turning Left");
    } else {
      turnRight();
      Serial.println("Turning Right");
    }
    delay(500);
  } else {
    moveForward();
    Serial.println("Moving Forward");
  }

  delay(300);
}