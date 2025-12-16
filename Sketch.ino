
//   BLYNK SETUP : SESUAIKAN DENGAN TOKEN YANG DIBERIKAN BLYNK

#define BLYNK_TEMPLATE_ID "TMPL6C1-tLn3s"
#define BLYNK_TEMPLATE_NAME "SISTEM PENGUKUR KETINGGIAN AIR"
#define BLYNK_AUTH_TOKEN "4wUNpe1q0xZF5yKRwtYDSjoL4i-MUp7R"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>


//   SESUAIKAN DENGAN WIFI YANG AKAN ANDA GUNAKAN 
char ssid[] = "oje";
char pass[] = "rogerrrr";



//   PIN SENSOR ULTRASONIK

#define TRIG 5
#define ECHO 18


//   SESUAIKAN DENGAN WADAH YANG DIGUNAKAN

// Jarak saat gelas kosong (0%)
const float JARAK_EMPTY = 16.05;   // cm

// Jarak saat gelas penuh (100%)
const float JARAK_FULL  = 3.00;   // cm

// Untuk jaga-jaga kalau mau dipakai
// selisih jarak (tinggi efektif air)
const float RANGE_JARAK = (JARAK_EMPTY - JARAK_FULL); // harusnya ~5.95 cm

BlynkTimer timer;


//   FUNGSI BACA JARAK SEKALI

float bacaJarakSekali() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // timeout 25 ms supaya tidak nge-freeze kalau tidak ada pantulan
  long durasi = pulseIn(ECHO, HIGH, 25000);

  if (durasi == 0) {
    // gagal baca
    return -1;
  }

  // kecepatan suara 0.0343 cm/us, dibagi 2 karena bolak-balik
  float jarak = durasi * 0.0343 / 2.0;
  return jarak;
}


//   FUNGSI BACA JARAK STABIL

float bacaJarakStabil(byte jumlahSample = 7) {
  float total = 0;
  byte hitungValid = 0;

  for (byte i = 0; i < jumlahSample; i++) {
    float j = bacaJarakSekali();

    if (j > 0 && j < 30.0) {   // 30 cm batas aman
      total += j;
      hitungValid++;
    }

    delay(50); // jeda antar pembacaan
  }

  if (hitungValid == 0) {
    return -1; // semua bacaan invalid
  }

  return total / hitungValid;  // average
}


//   FUNGSI UTAMA: HITUNG % & KIRIM KE BLYNK

void kirimDataKeBlynk() {
  float jarak_sensor = bacaJarakStabil();

  if (jarak_sensor < 0) {
    Serial.println("Gagal baca jarak (tidak ada data valid)!");
    return;
  }


  float persen = ((JARAK_EMPTY - jarak_sensor) / RANGE_JARAK) * 100.0;

  // Batasi supaya tidak lewat 0–100
  if (persen < 0) persen = 0;
  if (persen > 100) persen = 100;

  // (Opsional) hitung tinggi air kira-kira dalam cm
  float tinggi_air = (persen / 100.0) * RANGE_JARAK;

  Serial.print("Jarak Sensor Ke Air : ");
  Serial.print(jarak_sensor);
  Serial.print(" cm | Perkiraan Tinggi Air : ");
  Serial.print(tinggi_air);
  Serial.print(" cm | Level Air : ");
  Serial.print(persen);
  Serial.println(" %");

  // Kirim ke Gauge di Blynk (V0)
  Blynk.virtualWrite(V0, persen);
}


//   SETUP

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.println("Menghubungkan ke Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Jalankan pembacaan & kirim data tiap 500 ms
  timer.setInterval(500L, kirimDataKeBlynk);
}


//   LOOP

void loop() {
  Blynk.run();
  timer.run();
}
