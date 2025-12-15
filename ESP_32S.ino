#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid     = "NewViet 4G";
const char* password = "Tsherw1n@18";

const char* serverUrl = "http://10.222.238.29:5000/api/motion";
//const char* serverUrl = "http://192.168.1.181:5000/api/motion";

const int pirPin = 13;
const int ledPin = 2;

unsigned long lastSend = 0;
const unsigned long cooldown = 10000; // 10s, tránh gửi liên tục

void setup() {
  Serial.begin(115200);

  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // Kết nối WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    unsigned long now = millis();
    if (now - lastSend > cooldown) {
      Serial.println("Motion detected! Sending HTTP POST...");
      digitalWrite(ledPin, HIGH);
      sendMotionHttp();
      lastSend = now;
    }
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(100);
}

void sendMotionHttp() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  HTTPClient http;
  http.begin(serverUrl);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"sensor_id\":\"pir_1\",\"status\":\"motion\"}";

  int httpResponseCode = http.POST(payload);

  Serial.print("HTTP Response code: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Server response: " + response);
  } else {
    Serial.println("Error on sending POST");
  }

  http.end();
}
