#include <WiFi.h>

// ================== KONFIGURASI WIFI ==================
const char* ssid     = "GEDUNG B - WPA";       // ganti
const char* password = "123123123";  // ganti

// ================== KONFIGURASI SENSOR HUJAN ==================
#define RAIN_AO 34     // AO sensor hujan
#define RAIN_DO 5      // DO sensor hujan

// ================== KONFIGURASI SENSOR CAHAYA ==================
#define LIGHT_DO 26    // DO sensor cahaya

// ================== TIMER ==================
unsigned long lastTime = 0;
unsigned long timerDelay = 2000; // 2 detik

void setup() {
  Serial.begin(9600);
  delay(1000);

  // Set pin mode
  pinMode(RAIN_AO, INPUT);
  pinMode(RAIN_DO, INPUT);
  pinMode(LIGHT_DO, INPUT);

  Serial.println("Monitoring Sensor Hujan + Sensor Cahaya dengan WiFi");
  Serial.println("----------------------------------------------------");

  // Koneksi ke WiFi
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi TERHUBUNG!");
  Serial.print("IP Address ESP32: ");
  Serial.println(WiFi.localIP());
  Serial.println("----------------------------------------------------");
}

void loop() {
  if (millis() - lastTime > timerDelay) {
    lastTime = millis();

    // ====== BACA SENSOR HUJAN ======
    int rainRaw = analogRead(RAIN_AO);                // 0–4095
    int rainPercent = map(rainRaw, 4095, 0, 0, 100);  // 0 kering, 100 basah
    int rainDigital = digitalRead(RAIN_DO);           // 0 atau 1

    // ====== BACA SENSOR CAHAYA ======
    int lightDigital = digitalRead(LIGHT_DO);         // 0 atau 1

    Serial.println("===== DATA SENSOR =====");

    // Info WiFi
    Serial.print("Status WiFi : ");
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("Terhubung | IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("TIDAK TERHUBUNG");
    }

    // ====== TAMPILKAN DATA HUJAN ======
    Serial.println("--- SENSOR HUJAN ---");
    Serial.print("Rain Raw    : ");
    Serial.println(rainRaw);

    Serial.print("Rain %      : ");
    Serial.print(rainPercent);
    Serial.println(" %");

    Serial.print("Rain DO     : ");
    Serial.println(rainDigital);

    if (rainPercent > 60) {
      Serial.println("Status AO  : HUJAN LEBAT");
    } else if (rainPercent > 20) {
      Serial.println("Status AO  : GERIMIS");
    } else {
      Serial.println("Status AO  : TIDAK HUJAN / KERING");
    }

    if (rainDigital == 0) {
      Serial.println("Status DO  : TERDETEKSI AIR/HUJAN");
    } else {
      Serial.println("Status DO  : TIDAK TERDETEKSI AIR");
    }

    // ====== TAMPILKAN DATA CAHAYA ======
    Serial.println("--- SENSOR CAHAYA ---");
    Serial.print("Light DO    : ");
    Serial.println(lightDigital);

    if (lightDigital == 0) {
      Serial.println("Status     : TERANG / ADA CAHAYA");
    } else {
      Serial.println("Status     : GELAP / TIDAK ADA CAHAYA");
    }

    Serial.println("================================\n");
  }
}
