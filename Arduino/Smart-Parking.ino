#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// ==========================================
// WIFI DAN FIREBASE
// ==========================================

const char* WIFI_SSID = "NAMA_WIFI";
const char* WIFI_PASSWORD = "PASSWORD_WIFI";

const char* FIREBASE_URL =
  "https://smartparking-39aaf-default-rtdb.firebaseio.com";

// ==========================================
// PIN ESP32
// ==========================================

// SENSOR MASUK
#define TRIG_MASUK 5
#define ECHO_MASUK 18

// SENSOR KELUAR
#define TRIG_KELUAR 17
#define ECHO_KELUAR 19

// SERVO
#define SERVO_PIN 23

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// SERVO
Servo palang;

// ==========================================
// PENGATURAN PARKIR
// ==========================================

const int totalSlot = 4;
volatile int slotTersedia = 4;

const int batasJarak = 10;

const int posisiTutup = 100;
const int posisiBuka = 0;

// ==========================================
// PENGATURAN WAKTU
// ==========================================

// Waktu kendaraan meninggalkan sensor
const unsigned long waktuTunggu = 700;

// COOLDOWN SENSOR LAWAN
// 8000 = 8 DETIK
const unsigned long cooldownSensor = 8000;

// Jeda pembacaan sensor
const unsigned long jedaSensor = 30;

// ==========================================
// STATUS SISTEM
// ==========================================

// 0 = STANDBY
// 1 = MASUK
// 2 = KELUAR

volatile int statusSistem = 0;

volatile bool palangTerbuka = false;

// ==========================================
// STATUS PENGUNCIAN SENSOR
// ==========================================

bool kunciSensorMasuk = false;
bool kunciSensorKeluar = false;

// Status cooldown
bool cooldownSensorMasuk = false;
bool cooldownSensorKeluar = false;

// Waktu mulai cooldown
unsigned long waktuCooldownMasuk = 0;
unsigned long waktuCooldownKeluar = 0;

// ==========================================
// WAKTU PROSES KENDARAAN
// ==========================================

unsigned long waktuKosong = 0;

// ==========================================
// FIREBASE
// ==========================================

const unsigned long intervalFirebase = 500;

volatile uint32_t firebaseVersion = 1;

void mintaUpdateFirebase() {
  firebaseVersion++;
}

// ==========================================
// INTRO SMART PARKING
// ==========================================

void introSmartParking() {

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("WELCOME!");

  Serial.println();
  Serial.println("==========================");
  Serial.println("     SMART PARKING");
  Serial.println("   SYSTEM INITIALIZING");
  Serial.println("==========================");

  delay(1800);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INITIALIZING...");

  lcd.setCursor(0, 1);
  lcd.print("PLEASE WAIT");

  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PREPARING");

  lcd.setCursor(0, 1);
  lcd.print("SENSOR & GATE");

  delay(1200);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SYSTEM READY");

  lcd.setCursor(0, 1);
  lcd.print("SMART PARKING");

  delay(1500);

  Serial.println("INTRO SELESAI");
}

// ==========================================
// MEMBACA JARAK SENSOR
// ==========================================

float bacaJarak(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 12000);

  if (durasi == 0) {
    return 999;
  }

  return durasi * 0.0343 / 2;
}

// ==========================================
// STATUS PROSES PARKIR
// ==========================================

String prosesParkir() {

  if (statusSistem == 1) {
    return "MASUK";
  }

  if (statusSistem == 2) {
    return "KELUAR";
  }

  if (cooldownSensorMasuk || cooldownSensorKeluar) {
    return "COOLDOWN";
  }

  return "STANDBY";
}

// ==========================================
// KONEKSI WIFI
// ==========================================

void koneksiWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println("MENGHUBUNGKAN WIFI...");

  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long mulai = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - mulai < 10000) {

    vTaskDelay(pdMS_TO_TICKS(250));
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println();
    Serial.println("WIFI TERHUBUNG");

    Serial.print("IP ESP32: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println();
    Serial.println("WIFI GAGAL");
  }
}

// ==========================================
// KIRIM DATA FIREBASE
// ==========================================

bool kirimFirebase() {

  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  HTTPClient http;

  String url = String(FIREBASE_URL) + "/parking.json";

  int available = slotTersedia;
  int used = totalSlot - available;

  int status = statusSistem;

  bool gate = palangTerbuka;

  bool lockMasuk = kunciSensorMasuk;
  bool lockKeluar = kunciSensorKeluar;

  String gateStatus = gate ? "OPEN" : "CLOSED";

  String proses = "STANDBY";

  if (status == 1) {
    proses = "MASUK";
  }
  else if (status == 2) {
    proses = "KELUAR";
  }
  else if (cooldownSensorMasuk || cooldownSensorKeluar) {
    proses = "COOLDOWN";
  }

  String sensorMasuk =
    lockMasuk ? "LOCKED" : "ACTIVE";

  String sensorKeluar =
    lockKeluar ? "LOCKED" : "ACTIVE";

  String json = "{";

  json += "\"available\":" + String(available) + ",";
  json += "\"used\":" + String(used) + ",";
  json += "\"totalSlots\":" + String(totalSlot) + ",";

  json += "\"gate\":\"" + gateStatus + "\",";
  json += "\"process\":\"" + proses + "\",";

  json += "\"entrySensor\":\"" + sensorMasuk + "\",";
  json += "\"exitSensor\":\"" + sensorKeluar + "\",";

  json += "\"updated\":" + String(millis());

  json += "}";

  http.setConnectTimeout(1000);
  http.setTimeout(1000);
  http.setReuse(false);

  if (!http.begin(url)) {
    Serial.println("HTTP BEGIN GAGAL");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  int kode = http.PUT(json);

  Serial.println("========================");
  Serial.println("UPDATE FIREBASE");
  Serial.println(json);

  bool berhasil = false;

  if (kode >= 200 && kode < 300) {

    Serial.println("FIREBASE BERHASIL");
    berhasil = true;

  } else {

    Serial.print("FIREBASE ERROR: ");
    Serial.println(kode);

    if (kode < 0) {
      Serial.println(http.errorToString(kode));
    }
  }

  http.end();

  return berhasil;
}

// ==========================================
// TASK FIREBASE - CORE 0
// ==========================================

void tugasFirebase(void *parameter) {

  uint32_t versiTerkirim = 0;

  unsigned long waktuKirimTerakhir = 0;

  for (;;) {

    if (WiFi.status() != WL_CONNECTED) {
      koneksiWiFi();
    }

    if (WiFi.status() == WL_CONNECTED) {

      uint32_t versiSekarang = firebaseVersion;

      bool adaPerubahan =
        versiSekarang != versiTerkirim;

      bool waktuUpdate =
        millis() - waktuKirimTerakhir >= intervalFirebase;

      if (adaPerubahan || waktuUpdate) {

        waktuKirimTerakhir = millis();

        bool berhasil = kirimFirebase();

        if (berhasil) {
          versiTerkirim = versiSekarang;
        }
      }
    }

    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

// ==========================================
// TAMPILAN LCD
// ==========================================


void tampilLCD() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SLOT: ");
  lcd.print(slotTersedia);
  lcd.print("/");
  lcd.print(totalSlot);

  lcd.setCursor(0, 1);

  if (palangTerbuka) {
    lcd.print("GATE: OPEN");
  }
  else {
    lcd.print("GATE: CLOSED");
  }
}


// ==========================================
// BUKA PALANG
// ==========================================

void bukaPalang() {

  palang.write(posisiBuka);

  palangTerbuka = true;

  Serial.println("GATE OPEN");

  tampilLCD();

  mintaUpdateFirebase();
}

// ==========================================
// TUTUP PALANG
// ==========================================

void tutupPalang() {

  palang.write(posisiTutup);

  palangTerbuka = false;

  Serial.println("GATE CLOSED");

  tampilLCD();

  mintaUpdateFirebase();
}

// ==========================================
// MULAI COOLDOWN SENSOR KELUAR
// ==========================================

void mulaiCooldownKeluar() {

  kunciSensorKeluar = true;

  cooldownSensorKeluar = true;

  waktuCooldownKeluar = millis();

  Serial.println("========================");
  Serial.println("SENSOR KELUAR COOLDOWN");
  Serial.println("MENUNGGU 8 DETIK");
  Serial.println("========================");

  mintaUpdateFirebase();
}

// ==========================================
// MULAI COOLDOWN SENSOR MASUK
// ==========================================

void mulaiCooldownMasuk() {

  kunciSensorMasuk = true;

  cooldownSensorMasuk = true;

  waktuCooldownMasuk = millis();

  Serial.println("========================");
  Serial.println("SENSOR MASUK COOLDOWN");
  Serial.println("MENUNGGU 8 DETIK");
  Serial.println("========================");

  mintaUpdateFirebase();
}

// ==========================================
// PROSES SELESAI COOLDOWN
// ==========================================

void updateCooldown() {

  // COOLDOWN SENSOR KELUAR

  if (cooldownSensorKeluar) {

    if (millis() - waktuCooldownKeluar >= cooldownSensor) {

      cooldownSensorKeluar = false;

      kunciSensorKeluar = false;

      Serial.println("========================");
      Serial.println("COOLDOWN SELESAI");
      Serial.println("SENSOR KELUAR AKTIF");
      Serial.println("========================");

      tampilLCD();

      mintaUpdateFirebase();
    }
  }

  // COOLDOWN SENSOR MASUK

  if (cooldownSensorMasuk) {

    if (millis() - waktuCooldownMasuk >= cooldownSensor) {

      cooldownSensorMasuk = false;

      kunciSensorMasuk = false;

      Serial.println("========================");
      Serial.println("COOLDOWN SELESAI");
      Serial.println("SENSOR MASUK AKTIF");
      Serial.println("========================");

      tampilLCD();

      mintaUpdateFirebase();
    }
  }
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // SENSOR MASUK
  pinMode(TRIG_MASUK, OUTPUT);
  pinMode(ECHO_MASUK, INPUT);

  digitalWrite(TRIG_MASUK, LOW);

  // SENSOR KELUAR
  pinMode(TRIG_KELUAR, OUTPUT);
  pinMode(ECHO_KELUAR, INPUT);

  digitalWrite(TRIG_KELUAR, LOW);

  // LCD
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // SERVO
  ESP32PWM::allocateTimer(0);

  palang.setPeriodHertz(50);

  palang.attach(SERVO_PIN, 500, 2400);

  palang.write(posisiTutup);

  palangTerbuka = false;

  // INTRO
  introSmartParking();

  // WIFI
  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("CONNECT WIFI");

  // TASK FIREBASE CORE 0
  xTaskCreatePinnedToCore(
    tugasFirebase,
    "FirebaseTask",
    8192,
    NULL,
    1,
    NULL,
    0
  );

  tampilLCD();

  Serial.println("========================");
  Serial.println("SMART PARKING AKTIF");
  Serial.println("KAPASITAS: 4 SLOT");
  Serial.println("SENSOR MASUK: AKTIF");
  Serial.println("SENSOR KELUAR: AKTIF");
  Serial.println("COOLDOWN: 8 DETIK");
  Serial.println("FIREBASE: AKTIF");
  Serial.println("========================");

  mintaUpdateFirebase();
}

// ==========================================
// LOOP UTAMA - CORE 1
// ==========================================

void loop() {

  // UPDATE COOLDOWN
  updateCooldown();

  // ========================================
  // STANDBY - MEMERIKSA SENSOR YANG AKTIF
  // ========================================

  if (statusSistem == 0) {

    float jarakMasuk = 999;
    float jarakKeluar = 999;

    // SENSOR MASUK
    // Dibaca hanya jika tidak terkunci

    if (!kunciSensorMasuk) {

      jarakMasuk =
        bacaJarak(TRIG_MASUK, ECHO_MASUK);

      delay(jedaSensor);
    }

    // SENSOR KELUAR
    // Dibaca hanya jika tidak terkunci

    if (!kunciSensorKeluar) {

      jarakKeluar =
        bacaJarak(TRIG_KELUAR, ECHO_KELUAR);
    }

    Serial.print("MASUK: ");
    Serial.print(jarakMasuk);

    Serial.print(" cm | KELUAR: ");
    Serial.print(jarakKeluar);

    Serial.println(" cm");

    // ======================================
    // KENDARAAN MASUK
    // ======================================

    if (!kunciSensorMasuk &&
        jarakMasuk <= batasJarak) {

      if (slotTersedia > 0) {

        Serial.println("========================");
        Serial.println("KENDARAAN MASUK");
        Serial.println("SENSOR KELUAR DIMATIKAN");
        Serial.println("========================");

        statusSistem = 1;

        // KUNCI SENSOR KELUAR
        kunciSensorKeluar = true;

        cooldownSensorKeluar = false;

        // KURANGI SLOT
        slotTersedia--;

        // BUKA PALANG
        bukaPalang();

        waktuKosong = 0;

        mintaUpdateFirebase();

      } else {

        Serial.println("PARKIRAN PENUH");

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("PARKING FULL!");

        lcd.setCursor(0, 1);
        lcd.print("GATE: CLOSED");

        delay(500);

        tampilLCD();
      }
    }

    // ======================================
    // KENDARAAN KELUAR
    // ======================================

    else if (!kunciSensorKeluar &&
             jarakKeluar <= batasJarak) {

      if (slotTersedia < totalSlot) {

        Serial.println("========================");
        Serial.println("KENDARAAN KELUAR");
        Serial.println("SENSOR MASUK DIMATIKAN");
        Serial.println("========================");

        statusSistem = 2;

        // KUNCI SENSOR MASUK
        kunciSensorMasuk = true;

        cooldownSensorMasuk = false;

        // TAMBAH SLOT
        slotTersedia++;

        // BUKA PALANG
        bukaPalang();

        waktuKosong = 0;

        mintaUpdateFirebase();

      } else {

        Serial.println("PARKIRAN KOSONG");

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("PARKIR KOSONG");

        lcd.setCursor(0, 1);
        lcd.print("GATE: CLOSED");

        delay(500);

        tampilLCD();
      }
    }
  }

  // ========================================
  // PROSES KENDARAAN MASUK
  // SENSOR KELUAR TETAP TERKUNCI
  // ========================================

  else if (statusSistem == 1) {

    float jarakMasuk =
      bacaJarak(TRIG_MASUK, ECHO_MASUK);

    if (jarakMasuk > batasJarak) {

      if (waktuKosong == 0) {
        waktuKosong = millis();
      }

      if (millis() - waktuKosong >= waktuTunggu) {

        Serial.println("========================");
        Serial.println("KENDARAAN MASUK SELESAI");
        Serial.println("MENUTUP PALANG");
        Serial.println("========================");

        statusSistem = 0;

        // TUTUP PALANG
        tutupPalang();

        // MULAI COOLDOWN SENSOR KELUAR
        mulaiCooldownKeluar();

        waktuKosong = 0;

      }

    } else {

      waktuKosong = 0;
    }
  }

  // ========================================
  // PROSES KENDARAAN KELUAR
  // SENSOR MASUK TETAP TERKUNCI
  // ========================================

  else if (statusSistem == 2) {

    float jarakKeluar =
      bacaJarak(TRIG_KELUAR, ECHO_KELUAR);

    if (jarakKeluar > batasJarak) {

      if (waktuKosong == 0) {
        waktuKosong = millis();
      }

      if (millis() - waktuKosong >= waktuTunggu) {

        Serial.println("========================");
        Serial.println("KENDARAAN KELUAR SELESAI");
        Serial.println("MENUTUP PALANG");
        Serial.println("========================");

        statusSistem = 0;

        // TUTUP PALANG
        tutupPalang();

        // MULAI COOLDOWN SENSOR MASUK
        mulaiCooldownMasuk();

        waktuKosong = 0;

      }

    } else {

      waktuKosong = 0;
    }
  }

  delay(10);
}