

## Deskripsi Proyek

* Sistem ini merupakan aplikasi IoT untuk memantau ketinggian air menggunakan mikrokontroler ESP32 dan sensor ultrasonik HC-SR04.
* Data ketinggian air diukur berdasarkan jarak sensor ke permukaan air, kemudian dikonversi menjadi nilai persentase (0–100%).
* Hasil pengukuran dikirim secara real-time ke platform Blynk untuk ditampilkan dalam bentuk visual.

---

## Fitur Sistem

* Pengukuran jarak permukaan air menggunakan sensor ultrasonik HC-SR04.
* Pengambilan beberapa sampel pembacaan untuk meningkatkan kestabilan data.
* Konversi jarak menjadi level air dalam satuan persentase.
* Pengiriman data monitoring ke aplikasi Blynk secara berkala.
* Tampilan data melalui widget Gauge menggunakan Virtual Pin V0.
* Monitoring dan debugging melalui Serial Monitor.

---

## Komponen yang Digunakan

* ESP32
* Sensor ultrasonik HC-SR04
* Kabel jumper
* Wadah atau gelas air sebagai media pengujian
* Jaringan WiFi
* Aplikasi Blynk IoT

---

## Konfigurasi Pin dan Catu Daya

* VCC HC-SR04 dihubungkan ke pin 3.3V ESP32.
* GND HC-SR04 dihubungkan ke GND ESP32.
* Pin TRIG HC-SR04 dihubungkan ke GPIO 5 ESP32.
* Pin ECHO HC-SR04 dihubungkan ke GPIO 18 ESP32.

---

## Catatan Tegangan

* Sensor HC-SR04 pada proyek ini dioperasikan menggunakan tegangan 3.3V dari ESP32.
* Tegangan output pin ECHO akan mengikuti tegangan catu daya sensor sehingga aman langsung dihubungkan ke ESP32.
* Pengoperasian pada 3.3V masih memberikan akurasi yang cukup untuk pengukuran jarak pendek.

---

## Konfigurasi Blynk

* Platform Blynk digunakan sebagai antarmuka monitoring IoT.
* Data level air dikirim melalui Virtual Pin V0.
* Widget yang digunakan adalah Gauge dengan rentang nilai 0 hingga 100.

---

## Konfigurasi Jaringan WiFi

* Nama jaringan (SSID) dan kata sandi WiFi dikonfigurasi langsung di dalam kode program.
* ESP32 akan otomatis menghubungkan diri ke jaringan WiFi dan server Blynk saat perangkat dinyalakan.

---

## Kalibrasi Ketinggian Air

* Nilai JARAK_EMPTY digunakan sebagai jarak sensor saat wadah kosong yang merepresentasikan level 0%.
* Nilai JARAK_FULL digunakan sebagai jarak sensor saat wadah penuh yang merepresentasikan level 100%.
* Nilai kalibrasi harus disesuaikan dengan dimensi wadah yang digunakan agar hasil pengukuran akurat.

---

## Alur Kerja Sistem

* ESP32 mengirimkan sinyal ultrasonik melalui pin TRIG.
* Sensor menerima pantulan sinyal melalui pin ECHO.
* Durasi pantulan dihitung untuk mendapatkan jarak permukaan air.
* Beberapa data jarak diambil dan dirata-ratakan untuk meningkatkan kestabilan pembacaan.
* Jarak diolah menjadi persentase level air.
* Data persentase dikirim ke aplikasi Blynk secara periodik.

---

## Interval Pengiriman Data

* Pengiriman data ke Blynk dilakukan setiap 500 milidetik menggunakan BlynkTimer.
* Interval dapat diubah sesuai kebutuhan sistem dan kestabilan pembacaan sensor.

---

## Output Serial Monitor

* Menampilkan jarak sensor ke permukaan air dalam satuan sentimeter.
* Menampilkan perkiraan tinggi air berdasarkan hasil konversi.
* Menampilkan level air dalam bentuk persentase.

---

## Troubleshooting

* Jika data tidak muncul di Blynk, pastikan token Blynk dan Virtual Pin sudah benar.
* Jika pembacaan nilai tidak stabil, pastikan sensor terpasang lurus dan permukaan air tenang.
* Jika sensor gagal membaca jarak, periksa koneksi pin TRIG dan ECHO serta catu daya 3.3V.

---

## Lisensi dan Penggunaan

* Proyek ini dibuat untuk keperluan pembelajaran dan pengembangan sistem IoT.
* Kode sumber bebas digunakan, dimodifikasi, dan dikembangkan sesuai kebutuhan pengguna.

---
