// ============================================================
//  ESP32 Kebun Pintar
//  Sensor kelembapan tanah -> IOT Hub, pompa air relay,
//  penyiraman otomatis dengan pengaman.
//
//  Wiring:
//    Sensor tanah kapasitif  : AOUT -> GPIO34 (ADC1!), VCC 3V3, GND
//    Relay pompa            : IN -> GPIO26, VCC 5V/3V3, GND
//    (jangan pakai GPIO ADC2 saat Wi-Fi aktif)
// ============================================================

#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>

// ---------- konfigurasi ----------
#define WIFI_SSID "ISI_SSID_WIFI"
#define WIFI_PASS "ISI_PASSWORD_WIFI"

#define HUB_HOST "192.168.1.36"   // PC yang menjalankan iot-hub
#define HUB_PORT 8745
#define SENSOR_ID "tanah-tanaman"

#define SOIL_PIN 34
#define PUMP_PIN 26
#define RELAY_ACTIVE_LOW true     // banyak modul relay aktif LOW - sesuaikan

#define DRY_ADC 3200             // bacaan saat sensor di udara (kering)
#define WET_ADC 1300             // bacaan saat sensor di air (basah)

#define READ_INTERVAL_MS 60000UL
#define AUTO_WATER true          // siram otomatis saat tanah kering
#define AUTO_THRESHOLD 20        // di bawah persen ini -> siram
#define AUTO_WATER_SECONDS 5     // lama pompa menyala
#define AUTO_COOLDOWN_MS 600000UL // minimal 10 menit antar siraman otomatis

WebServer server(80);

unsigned long lastReadAt = 0;
unsigned long lastAutoAt = 0;
unsigned long pumpStopAt = 0;
bool pumpOn = false;

// ---------------------------------------------------------- pompa
void pump(bool on) {
  pumpOn = on;
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(PUMP_PIN, on ? LOW : HIGH);
  } else {
    digitalWrite(PUMP_PIN, on ? HIGH : LOW);
  }
}

void pumpFor(int seconds) {
  if (seconds <= 0) { pump(false); pumpStopAt = 0; return; }
  pump(true);
  pumpStopAt = millis() + (unsigned long)seconds * 1000UL;
  Serial.printf("Pompa ON %d detik\n", seconds);
}

// ---------------------------------------------------------- tanah
int readSoilPercent() {
  int raw = analogRead(SOIL_PIN);
  // rata-rata 8 sampel agar stabil
  int total = raw;
  for (int i = 0; i < 7; i++) { total += analogRead(SOIL_PIN); delay(5); }
  raw = total / 8;
  int percent = map(raw, DRY_ADC, WET_ADC, 0, 100);
  percent = constrain(percent, 0, 100);
  return percent;
}

// ---------------------------------------------------------- hub
bool ensureWifi() {
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) delay(300);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi OK: ");
    Serial.println(WiFi.localIP());
    return true;
  }
  Serial.println("Wi-Fi gagal");
  return false;
}

void sendReading(int moisture) {
  if (!ensureWifi()) return;
  HTTPClient http;
  String url = "http://" + String(HUB_HOST) + ":" + String(HUB_PORT) + "/api/sensors/" + SENSOR_ID;
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  String body = "{\"moisture\":" + String(moisture) + "}";
  int code = http.POST(body);
  Serial.printf("POST %s -> %d\n", url.c_str(), code);
  http.end();
}

// ---------------------------------------------------------- server manual
void handlePump() {
  int seconds = 5;
  if (server.hasArg("sec")) seconds = server.arg("sec").toInt();
  pumpFor(seconds);
  server.send(200, "application/json", "{\"ok\":true,\"pump\":" + String(pumpOn ? "true" : "false") + ",\"seconds\":" + String(seconds) + "}");
}

// ---------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  pinMode(PUMP_PIN, OUTPUT);
  pump(false);

  analogReadResolution(12);
  ensureWifi();

  server.on("/pump", handlePump);
  server.on("/", []() {
    server.send(200, "text/plain", "Kebun Pintar - coba /pump?sec=5");
  });
  server.begin();
  Serial.println("Server kebun siap (port 80)");
}

void loop() {
  server.handleClient();

  // matikan pompa saat waktunya habis
  if (pumpOn && pumpStopAt > 0 && millis() >= pumpStopAt) {
    pump(false);
    pumpStopAt = 0;
    Serial.println("Pompa OFF");
  }

  if (millis() - lastReadAt >= READ_INTERVAL_MS) {
    lastReadAt = millis();
    int moisture = readSoilPercent();
    Serial.printf("Kelembapan tanah: %d%%\n", moisture);
    sendReading(moisture);

    if (AUTO_WATER && moisture < AUTO_THRESHOLD && millis() - lastAutoAt > AUTO_COOLDOWN_MS && !pumpOn) {
      lastAutoAt = millis();
      pumpFor(AUTO_WATER_SECONDS);
      sendReading(moisture);  // hub bisa memicu aturan lain
    }
  }
  delay(20);
}
