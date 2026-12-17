

#define BLYNK_TEMPLATE_ID "TMPL3RSDYkW0h"
#define BLYNK_TEMPLATE_NAME "BUS SAFETY"
#define BLYNK_AUTH_TOKEN "SSVFlkRoiOiPTnSqleiEwLAcMsq6BFkA"

#define BLYNK_PRINT Serial


#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <TinyGPS++.h>

/* ---------------- WIFI ---------------- */
char ssid[] = "SKGRAND";
char pass[] = "12345678";


/* ---------------- PIN DEFINITIONS ---------------- */
#define FLAME_PIN   14
#define MQ2_PIN     27
#define DHT_PIN     4
#define BUZZER      25
#define RELAY_PUMP  26
#define RELAY_FAN   33
#define BUTTON_PIN  32

#define GPS_RX      16
#define GPS_TX      17

#define DHTTYPE     DHT11

/* ---------------- OBJECTS ---------------- */
DHT dht(DHT_PIN, DHTTYPE);
TinyGPSPlus gps;
BlynkTimer timer;

/* Use ESP32 Hardware Serial2 for GPS */
#define gpsSerial Serial2

/* ---------------- FUNCTIONS ---------------- */
void sendDHT();
void sendGPS();
void checkSystem();


void setup() {
  
  delay(2000);  

  Serial.begin(9600);
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  pinMode(FLAME_PIN, INPUT);
  pinMode(MQ2_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RELAY_PUMP, LOW);
  digitalWrite(RELAY_FAN, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();

  /* -------- WiFi + Blynk -------- */
  WiFi.mode(WIFI_STA);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  /* -------- Timers -------- */
  timer.setInterval(2000L, sendDHT);
  timer.setInterval(5000L, sendGPS);
  timer.setInterval(500L, checkSystem);
  updatePumpFanStatus(false, false);
}

void loop() {
  
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  Blynk.run();
  timer.run();
}


void checkSystem() {

  int flame  = digitalRead(FLAME_PIN);
  int smoke  = digitalRead(MQ2_PIN);
  int button = digitalRead(BUTTON_PIN);

  if (button == LOW) {   
    digitalWrite(RELAY_PUMP, HIGH);
    digitalWrite(RELAY_FAN, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V0, "🛑 MANUAL EMERGENCY");
    Blynk.virtualWrite(V1, "MANUAL");
    updatePumpFanStatus(true, true);
  }
  
  else if (flame == LOW && smoke == LOW){
    digitalWrite(RELAY_PUMP, HIGH);
    digitalWrite(RELAY_FAN, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V0, "🔥 FIRE DETECTED");
    Blynk.virtualWrite(V1, "💨 SMOKE DETECTED");
    updatePumpFanStatus(true, true);
  }

  else if (flame == LOW) {  
    digitalWrite(RELAY_PUMP, HIGH);
    digitalWrite(RELAY_FAN, LOW);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V0, "🔥 FIRE DETECTED");
    Blynk.virtualWrite(V1, "SAFE");
    updatePumpFanStatus(true, false);
  }

  else if (smoke == LOW) {  
    digitalWrite(RELAY_PUMP, LOW);
    digitalWrite(RELAY_FAN, HIGH);
    digitalWrite(BUZZER, LOW);

    Blynk.virtualWrite(V1, "💨 SMOKE DETECTED");
    Blynk.virtualWrite(V0, "SAFE");
    updatePumpFanStatus(false, true);
  }

  else {  
    digitalWrite(RELAY_PUMP, LOW);
    digitalWrite(RELAY_FAN, LOW);
    digitalWrite(BUZZER, LOW);

    Blynk.virtualWrite(V0, "SAFE");
    Blynk.virtualWrite(V1, "SAFE");
    updatePumpFanStatus(false, false);
  }
}


void sendDHT() {

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {
    Blynk.virtualWrite(V2, t);
    Blynk.virtualWrite(V3, h);
  }
}


void sendGPS() {

  if (gps.location.isValid()) {

    float lat = gps.location.lat();
    float lng = gps.location.lng();

    Blynk.virtualWrite(V4, lat);
    Blynk.virtualWrite(V7, lng);

    String link = "https://maps.google.com/?q=" +
                  String(lat, 6) + "," +
                  String(lng, 6);

    Blynk.virtualWrite(V8, link);
  }
}
void updatePumpFanStatus(bool pumpON, bool fanON) {
  Blynk.virtualWrite(V5, pumpON ? 1 : 0);
  Blynk.virtualWrite(V6, fanON ? 1 : 0);
}

