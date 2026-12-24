#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define PIR_PIN 27
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2
#define BUZZER_PIN 4

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Broker MQTT publik
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic_sensor = "smarthome/2405101035/sensor";
const char* topic_kontrol = "smarthome/2405101035/kontrol";

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);

bool modeAlarmAktif = true;

void callback(char* topic, byte* payload, unsigned int length) {
  String pesan = "";
  for (int i = 0; i < length; i++) {
    pesan += (char)payload[i];
  }
  Serial.print("Perintah dari Node-RED: ");
  Serial.println(pesan);

  if (pesan == "ARM") {
    modeAlarmAktif = true;
  } else if (pesan == "DISARM") {
    modeAlarmAktif = false;
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }
}

void setup_wifi() {
  delay(10);
  Serial.print("Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi terhubung!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT...");
    String clientId = "ESP32-SmartHome-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("Terhubung!");
      client.subscribe(topic_kontrol);
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  dht.begin();

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  int gerak = digitalRead(PIR_PIN);
  float suhu = dht.readTemperature();
  float lembap = dht.readHumidity();

  if (isnan(suhu) || isnan(lembap)) {
    suhu = 0;
    lembap = 0;
  }

  String statusKeamanan = "AMAN";
  if (modeAlarmAktif && (gerak == HIGH || suhu >= 35.0)) {
    statusKeamanan = "BAHAYA";
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000); // Bunyikan buzzer
  } else if (!modeAlarmAktif) {
    statusKeamanan = "NONAKTIF";
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  String payload = "{\"suhu\":" + String(suhu, 1) +
                   ",\"kelembapan\":" + String(lembap, 1) +
                   ",\"gerak\":" + String(gerak) +
                   ",\"status\":\"" + statusKeamanan + "\"}";

  client.publish(topic_sensor, payload.c_str());
  Serial.print("Terkirim: ");
  Serial.println(payload);

  delay(2000);
}