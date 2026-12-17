#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL3RSDYkW0h"
#define BLYNK_TEMPLATE_NAME "BUS SAFETY"
#define BLYNK_AUTH_TOKEN "SSVFlkRoiOiPTnSqleiEwLAcMsq6BFkA"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// -------- WiFi --------
char ssid[] = "SKGRAND";
char pass[] = "12345678";

// -------- Pins --------
#define MQ3_PIN    A0
#define RELAY_PIN  D1
#define BUZZER_PIN D2

// -------- Motor Driver --------
#define ENA D5
#define IN1 D6
#define IN2 D7

// -------- Ultrasonic Sensor --------
#define TRIG_PIN D3
#define ECHO_PIN D4

long duration;
int distance;

int slowDistance = 70;   // cm
int stopDistance = 20;   // cm

int motorSpeed = 0;

// -------- Time Settings --------
unsigned long checkInterval = 60000;
unsigned long testDuration  = 10000;
unsigned long previousCheck = 0;

// -------- Thresholds --------
int alcoholThreshold = 721; 
int testDetectLevel  = 700;

// -------- System State --------
bool engineLocked = true;

// -------- Buzzer Patterns --------
void buzzerTestPattern() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN, LOW);
  delay(500);
}

void buzzerFastWarning() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  }
}

void buzzerAlcoholAlert() {
  digitalWrite(BUZZER_PIN, HIGH);
}

// -------- Motor Control --------
void motorStopSlow() {
  for (int i = motorSpeed; i >= 0; i -= 5) {
    analogWrite(ENA, i);
    delay(50);
  }
  motorSpeed = 0;
}

void motorStartSlow() {
  for (int i = motorSpeed; i <= 1023; i += 5) {
    analogWrite(ENA, i);
    delay(50);
  }
  motorSpeed = 1023;
}

// -------- Ultrasonic Function --------
int getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}

// -------- Alcohol Test --------
bool performAlcoholTest() {

  bool alcoholDetected = false;
  bool testTaken = false;

  Blynk.virtualWrite(V11, "Testing...");
  Blynk.virtualWrite(V10, 0);

  unsigned long testStart = millis();

  while (millis() - testStart < testDuration) {

    buzzerTestPattern();

    int sensorValue = analogRead(MQ3_PIN);
    Serial.println(sensorValue);

    if (sensorValue > testDetectLevel) {
      testTaken = true;
    }

    if (sensorValue >= alcoholThreshold) {
      alcoholDetected = true;
      break;
    }
  }

  digitalWrite(BUZZER_PIN, LOW);

  if (!testTaken) {

    Blynk.virtualWrite(V11, "Test Missed");

    buzzerFastWarning();

    motorStopSlow();

    engineLocked = true;
    digitalWrite(RELAY_PIN, LOW);

    return false;
  }

  if (alcoholDetected) {

    Blynk.virtualWrite(V11, "Alcohol Detected");
    Blynk.virtualWrite(V10, 1);

    Blynk.logEvent("alcohol_alert", "Alcohol detected! Engine locked");

    buzzerAlcoholAlert();
    delay(3000);
    digitalWrite(BUZZER_PIN, LOW);

    motorStopSlow();

    engineLocked = true;
    digitalWrite(RELAY_PIN, LOW);

    return false;
  }

  Blynk.virtualWrite(V11, "Clean Test");

  engineLocked = false;

  digitalWrite(RELAY_PIN, HIGH);

  motorStartSlow();

  return true;
}

// -------- Manual Re-Test --------
BLYNK_WRITE(V12) {
  if (param.asInt()) {
    performAlcoholTest();
  }
}

// -------- Setup --------
void setup() {

  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(RELAY_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Blynk.virtualWrite(V11, "Startup Test");

  performAlcoholTest();
}

// -------- Loop --------
void loop() {

  Blynk.run();

  // Engine status
  if (engineLocked) {
    digitalWrite(RELAY_PIN, LOW);
    Blynk.virtualWrite(V9, 0);
  } else {
    digitalWrite(RELAY_PIN, HIGH);
    Blynk.virtualWrite(V9, 1);
  }

  // -------- Ultrasonic Logic --------
  int dist = getDistance();

  Serial.print("Distance: ");
  Serial.println(dist);

  if (!engineLocked) {

    if (dist <= stopDistance && dist > 0) {

      Serial.println("STOP - Obstacle");

      motorStopSlow();
      Blynk.virtualWrite(V13, "STOP");
    } 
    else if (dist <= slowDistance) {

      Serial.println("SLOW DOWN");

      analogWrite(ENA, 400);
      motorSpeed = 400;

      Blynk.virtualWrite(V13, "SLOW");
    } 
    else {

      if (motorSpeed < 1023) {
        analogWrite(ENA, 1023);
        motorSpeed = 1023;
      }

      Blynk.virtualWrite(V13, "NORMAL");
    }
  }

  // -------- Periodic Alcohol Check --------
  unsigned long currentMillis = millis();

  if (currentMillis - previousCheck >= checkInterval) {

    previousCheck = currentMillis;

    performAlcoholTest();
  }
}
