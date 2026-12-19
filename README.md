# 🚗 Project IoT Smart Parking

**Rancang Bangun Sistem Monitoring Ketersediaan Slot Parkir dan Palang Otomatis Berbasis IoT Menggunakan ESP32.**

## 1. Deskripsi Proyek

IoT Smart Parking merupakan sistem parkir pintar berbasis Internet of Things (IoT) yang dirancang untuk memantau ketersediaan slot parkir serta mengendalikan palang kendaraan secara otomatis.

Sistem ini menggunakan ESP32 DevKit V1 sebagai mikrokontroler utama yang terhubung dengan dua sensor ultrasonik HC-SR04 untuk mendeteksi kendaraan masuk dan keluar. Data hasil pendeteksian diproses oleh ESP32 untuk menghitung jumlah kendaraan dan menentukan ketersediaan slot parkir.

Motor servo digunakan sebagai aktuator untuk menggerakkan palang parkir secara otomatis, sedangkan LCD 16×2 I2C menampilkan informasi jumlah slot tersedia dan status palang.

Informasi kondisi parkir juga dikirimkan melalui jaringan Wi-Fi ke Firebase Realtime Database menggunakan HTTP PUT melalui REST API. Data tersebut selanjutnya digunakan oleh dashboard website untuk menampilkan informasi parkir secara online.

Proyek ini mengintegrasikan perangkat keras, pemrograman mikrokontroler, komunikasi cloud, dan dashboard monitoring dalam satu sistem parkir otomatis.

## 2. Tujuan Pengembangan

1. Membangun sistem monitoring parkir berbasis Internet of Things.
2. Mendeteksi kendaraan masuk dan keluar menggunakan sensor ultrasonik.
3. Menghitung jumlah kendaraan dan ketersediaan slot parkir secara otomatis.
4. Mengendalikan palang parkir menggunakan motor servo.
5. Menampilkan informasi parkir melalui LCD 16×2 I2C.
6. Mengintegrasikan ESP32 dengan Firebase Realtime Database.
7. Menyediakan dashboard website untuk pemantauan kondisi parkir.

## 3. Teknologi yang Digunakan

### A. Perangkat Keras (Hardware)

- **ESP32 DevKit V1:** Mikrokontroler utama untuk memproses data dan mengendalikan sistem.
- **2 Sensor Ultrasonik HC-SR04:** Mendeteksi kendaraan pada jalur masuk dan keluar.
- **Motor Servo:** Menggerakkan palang parkir secara otomatis.
- **LCD 16×2 I2C:** Menampilkan informasi ketersediaan slot dan status palang.
- **Breadboard:** Media perakitan rangkaian elektronik.
- **Kabel Jumper dan Resistor:** Menghubungkan komponen dan mendukung rangkaian pembagi tegangan.

### B. Perangkat Lunak (Software)

- **Arduino IDE:** Lingkungan pemrograman ESP32.
- **C/C++:** Bahasa pemrograman mikrokontroler.
- **HTML, CSS, dan JavaScript:** Pengembangan dashboard website.
- **Firebase Realtime Database:** Penyimpanan dan pertukaran data monitoring.
- **Firebase Hosting:** Hosting dashboard website.
- **GitHub:** Penyimpanan source code dan dokumentasi proyek.

## 4. Fitur Utama Sistem

### 1. Deteksi Kendaraan Masuk dan Keluar
Menggunakan dua sensor ultrasonik HC-SR04 yang ditempatkan pada jalur masuk dan keluar.

### 2. Penghitungan Slot Parkir
Menghitung jumlah kendaraan dan slot parkir tersedia dengan kapasitas maksimal empat kendaraan.

### 3. Palang Parkir Otomatis
Menggunakan motor servo untuk membuka dan menutup palang berdasarkan proses kendaraan masuk dan keluar.

### 4. Tampilan Informasi LCD
Menampilkan jumlah slot parkir tersedia dan kondisi palang melalui LCD 16×2 I2C.

### 5. Integrasi Firebase
Mengirimkan informasi kondisi parkir dari ESP32 ke Firebase Realtime Database melalui koneksi Wi-Fi.

### 6. Dashboard Monitoring
Menampilkan informasi:
- Total kapasitas parkir.
- Jumlah slot terisi.
- Jumlah slot tersedia.
- Status palang OPEN/CLOSED.
- Status proses STANDBY, MASUK, KELUAR, dan COOLDOWN.
- Status sensor masuk dan keluar.

### 7. Pengamanan Pembacaan Sensor
Menerapkan batas deteksi 10 cm, waktu tunggu 700 ms, serta cooldown sensor selama 8 detik untuk mengurangi pembacaan kendaraan secara berulang.

## 5. Struktur Folder dan File Repository

```text
Project-IoT-SmartParking/
│
├── Arduino/
│   └── Smart-Parking.ino
│
├── public/
│   ├── index.html
│   ├── 404.html
│   └── style.css
│
├── .firebaserc
├── .gitignore
├── firebase.json
│
├── Code Smart Parking.txt
├── Deploy Firebase.txt
├── README.md
└── README.txt
```

### Penjelasan Folder

**A. Arduino/**

Berisi program ESP32 untuk membaca sensor ultrasonik, menghitung kendaraan, mengendalikan motor servo, memperbarui LCD, dan mengirimkan data ke Firebase.

**B. public/**

Berisi file dashboard website yang digunakan untuk menampilkan informasi monitoring parkir melalui Firebase Hosting.

- `index.html`: Halaman utama dashboard.
- `404.html`: Halaman ketika alamat atau halaman tidak ditemukan.
- `style.css`: Mengatur desain dan tampilan dashboard.

### Penjelasan File Konfigurasi

- `.firebaserc`: Menyimpan konfigurasi alias project Firebase.
- `.gitignore`: Menentukan file yang tidak disertakan dalam pengelolaan Git.
- `firebase.json`: Mengatur konfigurasi Firebase Hosting.

### File Dokumentasi

- `Code Smart Parking.txt`: Dokumentasi kode program.
- `Deploy Firebase.txt`: Panduan deployment website ke Firebase Hosting.
- `README.md`: Dokumentasi utama repository.
- `README.txt`: Dokumentasi tambahan dalam format teks.

## 6. Cara Kerja Sistem

1. ESP32 diaktifkan dan menjalankan program dari Arduino IDE.
2. Kedua sensor ultrasonik melakukan pendeteksian kendaraan pada jalur masuk dan keluar.
3. Ketika kendaraan masuk terdeteksi dan slot masih tersedia, ESP32 mengurangi jumlah slot tersedia.
4. Motor servo membuka palang agar kendaraan dapat masuk.
5. Ketika kendaraan keluar terdeteksi, jumlah slot tersedia bertambah dan palang kembali terbuka.
6. Setelah kendaraan melewati sensor, sistem menunggu 700 ms sebelum menutup palang.
7. Sensor yang berlawanan diberikan cooldown selama 8 detik untuk mengurangi pembacaan ganda.
8. LCD memperbarui informasi jumlah slot dan status palang.
9. ESP32 mengirimkan data kondisi parkir ke Firebase Realtime Database.
10. Dashboard website menampilkan informasi terbaru berdasarkan data Firebase.

## 7. Alur Integrasi Sistem

```text
SENSOR HC-SR04 MASUK
          |
          |
SENSOR HC-SR04 KELUAR
          |
          v
         ESP32
          |
    +-----+------+
    |            |
    v            v
 MOTOR SERVO   LCD 16x2
 (PALANG)      (INFORMASI)
          |
          v
     KONEKSI WI-FI
          |
          v
 FIREBASE REALTIME
     DATABASE
          |
          v
    WEB DASHBOARD
          |
          v
 INFORMASI MONITORING
```

## 8. Instalasi dan Konfigurasi

### A. Persiapan Perangkat

1. Siapkan ESP32 DevKit V1 dan seluruh komponen.
2. Rangkai dua sensor HC-SR04, motor servo, dan LCD.
3. Pastikan sambungan pin dan sumber daya sesuai konfigurasi rangkaian.

### B. Konfigurasi ESP32

1. Buka Arduino IDE.
2. Buka file `Arduino/Smart-Parking.ino`.
3. Pastikan library yang diperlukan sudah terpasang.
4. Sesuaikan konfigurasi Wi-Fi.
5. Periksa alamat Firebase Realtime Database.
6. Pilih board ESP32 dan port yang sesuai.
7. Upload program ke ESP32.

### C. Konfigurasi Firebase

1. Buka Firebase Console.
2. Pilih project Firebase yang digunakan.
3. Buka Firebase Realtime Database.
4. Pastikan endpoint dan struktur data sesuai dengan program ESP32.
5. Periksa pengiriman data pada node `/parking.json`.

### D. Menjalankan Dashboard

1. Buka folder `public`.
2. Periksa konfigurasi koneksi Firebase pada website.
3. Jalankan website menggunakan Live Server atau Firebase Hosting.
4. Pastikan dashboard dapat membaca data dari Firebase.
5. Periksa perubahan informasi ketika kendaraan masuk dan keluar.

## 9. Manfaat Sistem

- Mempermudah pemantauan ketersediaan parkir.
- Mengotomatiskan proses buka dan tutup palang.
- Membantu menghitung jumlah kendaraan.
- Menampilkan informasi parkir melalui LCD dan website.
- Mengurangi kebutuhan pemantauan parkir secara manual.
- Menerapkan integrasi perangkat keras dengan teknologi cloud.

## 10. Pengembangan Selanjutnya

- Menambahkan sensor pada setiap slot parkir agar kondisi masing-masing slot dapat dipantau secara individual.
- Menambahkan riwayat kendaraan masuk dan keluar.
- Mengembangkan notifikasi ketika kapasitas parkir penuh.
- Meningkatkan keamanan akses Firebase dan dashboard.
- Mengembangkan tampilan dashboard untuk perangkat mobile.
- Meningkatkan kestabilan pembacaan sensor.

## 11. Repository GitHub

Source code dan dokumentasi proyek dapat diakses melalui repository berikut:

**Project-IoT-SmartParking**

https://github.com/rahim-dev1414/Project-IoT-SmartParking

Repository ini berisi program ESP32, dashboard website, konfigurasi Firebase, serta dokumentasi pengembangan sistem Smart Parking.

## 12. Penutup

IoT Smart Parking merupakan prototipe sistem monitoring ketersediaan slot parkir dan palang otomatis berbasis Internet of Things menggunakan ESP32.

Dengan mengintegrasikan sensor ultrasonik, motor servo, LCD, Firebase Realtime Database, dan dashboard website, sistem dapat melakukan pendeteksian kendaraan, penghitungan kapasitas parkir, pengendalian palang, serta pemantauan informasi parkir secara terintegrasi.
