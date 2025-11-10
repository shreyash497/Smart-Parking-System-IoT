#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define TRIG_P1 4
#define ECHO_P1 5
#define TRIG_P2 18
#define ECHO_P2 27
#define TRIG_P3 21
#define ECHO_P3 22

HardwareSerial gpsSerial(2);
TinyGPSPlus gps;
#define GPS_RX 25
#define GPS_TX 16

const char* WIFI_SSID = "Pass";
const char* WIFI_PASS = "123456789";
const char* FIREBASE_URL = "https://smartparkingsystem-f2c45-default-rtdb.firebaseio.com/SmartParking.json";
const int threshold = 10;

long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  Wire.begin(23, 19);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  delay(2000);
  lcd.clear();

  pinMode(TRIG_P1, OUTPUT); pinMode(ECHO_P1, INPUT);
  pinMode(TRIG_P2, OUTPUT); pinMode(ECHO_P2, INPUT);
  pinMode(TRIG_P3, OUTPUT); pinMode(ECHO_P3, INPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  lcd.print("WiFi Connected");
  delay(1000);
  lcd.clear();
}

void loop() {
  long d1 = readDistance(TRIG_P1, ECHO_P1);
  long d2 = readDistance(TRIG_P2, ECHO_P2);
  long d3 = readDistance(TRIG_P3, ECHO_P3);

  bool p1_free = (d1 > threshold);
  bool p2_free = (d2 > threshold);
  bool p3_free = (d3 > threshold);
  bool parking1_free = (p1_free || p2_free);
  bool parking2_free = (p3_free);

  String recommended;
  if (parking1_free) recommended = "Parking1";
  else if (parking2_free) recommended = "Parking2";
  else recommended = "None";

  while (gpsSerial.available() > 0) gps.encode(gpsSerial.read());
  double lat = 0.0, lon = 0.0;
  if (gps.location.isValid()) {
    lat = gps.location.lat();
    lon = gps.location.lng();
  }

  Serial.printf("P1:%ld(%s) P2:%ld(%s) P3:%ld(%s)\n",
                d1, p1_free ? "Free" : "Full",
                d2, p2_free ? "Free" : "Full",
                d3, p3_free ? "Free" : "Full");
  Serial.printf("Recommended: %s\n", recommended.c_str());
  if (gps.location.isValid())
    Serial.printf("GPS: %.6f, %.6f\n", lat, lon);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.printf("P1:%s P2:%s", p1_free ? "Free" : "Full", p2_free ? "Free" : "Full");
  lcd.setCursor(0, 1);
  lcd.printf("P3:%s", p3_free ? "Free" : "Full");
  delay(1500);

  lcd.clear();
  if (recommended == "Parking1") lcd.print("Go to Parking1");
  else if (recommended == "Parking2") lcd.print("Go to Parking2");
  else lcd.print("All Full");
  delay(1500);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(FIREBASE_URL);
    http.addHeader("Content-Type", "application/json");
    String payload = "{";
    payload += "\"Parking1\": {";
    payload += "\"P1\": \"" + String(p1_free ? "Free" : "Full") + "\",";
    payload += "\"P2\": \"" + String(p2_free ? "Free" : "Full") + "\",";
    payload += "\"Lat\": 18.5204, \"Lon\": 73.8567},";
    payload += "\"Parking2\": {";
    payload += "\"P3\": \"" + String(p3_free ? "Free" : "Full") + "\",";
    payload += "\"Lat\": " + String(lat, 6) + ", \"Lon\": " + String(lon, 6) + "},";
    payload += "\"Recommended\": \"" + recommended + "\"";
    payload += "}";
    int httpResponseCode = http.PATCH(payload);
    Serial.printf("Firebase: %d\n", httpResponseCode);
    http.end();
  }
  delay(4000);
}
