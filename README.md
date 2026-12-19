# 🚗 Project IoT Smart Parking

**Sistem Parkir Pintar Berbasis Internet of Things (IoT), ESP32, Firebase Realtime Database, dan Web Dashboard.**

## 1. Deskripsi Proyek

IoT Smart Parking merupakan sistem parkir pintar berbasis Internet of Things (IoT) yang dikembangkan untuk membantu proses pemantauan dan pengelolaan area parkir secara otomatis, praktis, dan efisien.

Proyek ini menggunakan ESP32 sebagai mikrokontroler utama yang berfungsi untuk membaca data dari sensor pendeteksi kendaraan pada area parkir. Sensor digunakan untuk mengetahui kondisi setiap slot parkir, apakah sedang kosong atau ditempati kendaraan.

Data hasil pembacaan sensor diproses oleh ESP32 dan dikirimkan melalui jaringan internet ke Firebase Realtime Database. Firebase berfungsi sebagai media penyimpanan dan sinkronisasi data sehingga informasi kondisi parkir dapat diterima dan ditampilkan pada dashboard website.

Dashboard IoT Smart Parking dikembangkan menggunakan HTML, CSS, dan JavaScript dengan tampilan modern bernuansa biru langit dan putih. Website ini dirancang untuk menampilkan informasi kondisi slot parkir secara visual sehingga pengguna dapat mengetahui ketersediaan tempat parkir dengan lebih mudah.

Sistem ini mengintegrasikan perangkat keras, pemrograman mikrokontroler, database berbasis cloud, dan website monitoring dalam satu platform.

## 2. Tujuan Pengembangan

Tujuan pengembangan IoT Smart Parking adalah:

1. Membangun sistem pemantauan area parkir berbasis Internet of Things.
2. Mendeteksi keberadaan kendaraan pada slot parkir menggunakan sensor.
3. Mengintegrasikan ESP32 dengan Firebase Realtime Database.
4. Menampilkan informasi ketersediaan slot parkir melalui dashboard website.
5. Mempermudah pemantauan kondisi parkir secara real-time.
6. Mengurangi kebutuhan pemeriksaan slot parkir secara manual.
7. Menerapkan integrasi perangkat keras dan perangkat lunak dalam sistem IoT.

## 3. Teknologi yang Digunakan

### A. Perangkat Keras (Hardware)

- **ESP32:** Mikrokontroler utama yang memproses data sensor dan mengirimkan informasi ke Firebase.
- **Sensor:** Digunakan untuk mendeteksi keberadaan kendaraan pada slot parkir.
- **Kabel Jumper:** Menghubungkan ESP32 dengan komponen elektronik.
- **Komponen Pendukung:** Perangkat tambahan yang diperlukan untuk menjalankan sistem parkir pintar.

### B. Perangkat Lunak (Software)

- **Arduino IDE:** Digunakan untuk menulis, mengedit, dan mengunggah program ke ESP32.
- **HTML:** Digunakan untuk membangun struktur halaman dashboard.
- **CSS:** Digunakan untuk mengatur desain, warna, tata letak, dan tampilan website.
- **JavaScript:** Digunakan untuk mengatur interaksi dashboard dan pengolahan data.
- **Firebase Realtime Database:** Digunakan untuk menyimpan dan menyinkronkan data kondisi parkir.
- **Firebase Hosting:** Digunakan untuk menyediakan layanan hosting dashboard website.
- **GitHub:** Digunakan untuk menyimpan source code dan dokumentasi proyek.

## 4. Fitur Utama Sistem

### 1. Monitoring Slot Parkir
Menampilkan informasi kondisi slot parkir berdasarkan data yang diterima dari perangkat ESP32.

### 2. Deteksi Kendaraan
Menggunakan sensor untuk mengetahui keberadaan kendaraan pada area parkir.

### 3. Status Ketersediaan Parkir
Menampilkan informasi kondisi slot parkir dengan status:
- **Available:** Slot parkir kosong.
- **Occupied:** Slot parkir sedang digunakan kendaraan.

### 4. Integrasi Firebase Realtime Database
Menghubungkan perangkat ESP32 dengan database Firebase untuk mengirimkan dan menyinkronkan informasi kondisi parkir.

### 5. Dashboard Monitoring
Menyediakan halaman website sebagai pusat informasi untuk memantau kondisi slot parkir.

### 6. Tampilan Responsif
Menggunakan desain antarmuka modern dengan kombinasi warna biru langit dan putih yang dapat menyesuaikan ukuran layar perangkat.

## 5. Struktur Folder dan File Repository

Berikut merupakan struktur utama repository Project-IoT-SmartParking:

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

Folder ini berisi program utama untuk perangkat keras IoT Smart Parking.

- `Smart-Parking.ino`

  File program Arduino yang digunakan untuk mengatur mikrokontroler ESP32, membaca data sensor, memproses kondisi slot parkir, serta menjalankan komunikasi dengan Firebase sesuai konfigurasi program.

**B. public/**

Folder ini merupakan direktori utama untuk file dashboard website yang digunakan oleh Firebase Hosting.

- `index.html`

  File utama yang berisi struktur halaman dashboard IoT Smart Parking.

- `404.html`

  Halaman yang ditampilkan ketika pengguna mengakses alamat website atau halaman yang tidak ditemukan.

- `style.css`

  File stylesheet yang mengatur tampilan dashboard, termasuk warna, ukuran teks, tata letak, desain komponen, dan responsivitas halaman.

### Penjelasan File Konfigurasi

**C. .firebaserc**

File konfigurasi yang digunakan untuk menyimpan informasi alias project Firebase yang terhubung dengan direktori lokal.

**D. .gitignore**

File yang berfungsi menentukan file atau folder yang tidak perlu dimasukkan ke dalam pengelolaan Git.

**E. firebase.json**

File konfigurasi Firebase yang mengatur pengaturan deployment dan direktori publik yang digunakan oleh Firebase Hosting.

### Penjelasan File Dokumentasi

**F. Code Smart Parking.txt**

File dokumentasi yang digunakan untuk menyimpan informasi atau referensi kode program Smart Parking.

**G. Deploy Firebase.txt**

File dokumentasi yang berisi panduan atau catatan proses deployment project ke Firebase.

**H. README.md**

Dokumentasi utama repository GitHub yang menjelaskan deskripsi proyek, teknologi, fitur, struktur folder, dan cara penggunaan sistem.

**I. README.txt**

File dokumentasi tambahan dalam format teks.

## 6. Cara Kerja Sistem

Proses kerja IoT Smart Parking terdiri dari beberapa tahapan:

1. ESP32 diaktifkan dan menjalankan program yang telah diunggah melalui Arduino IDE.
2. Sensor melakukan pendeteksian keberadaan kendaraan pada slot parkir.
3. ESP32 membaca dan memproses hasil pendeteksian sensor.
4. Data kondisi slot parkir dikirimkan melalui koneksi internet menuju Firebase Realtime Database.
5. Firebase menyimpan dan menyinkronkan data yang diterima dari ESP32.
6. Dashboard website mengambil informasi kondisi parkir dari Firebase.
7. Dashboard menampilkan status slot parkir sehingga pengguna dapat memantau ketersediaan tempat parkir.

## 7. Alur Integrasi Sistem

```text
SENSOR PENDETEKSI
       |
       v
      ESP32
       |
       v
 KONEKSI INTERNET
       |
       v
FIREBASE REALTIME
    DATABASE
       |
       v
 WEB DASHBOARD
       |
       v
INFORMASI SLOT PARKIR
 KOSONG / TERISI
```

## 8. Instalasi dan Konfigurasi

### A. Persiapan Perangkat

1. Siapkan ESP32 dan sensor yang digunakan.
2. Siapkan kabel USB dan komponen pendukung.
3. Instal Arduino IDE.
4. Pastikan perangkat ESP32 dapat terhubung dengan komputer.

### B. Konfigurasi Program Arduino

1. Buka Arduino IDE.
2. Buka folder `Arduino`.
3. Jalankan file `Smart-Parking.ino`.
4. Pastikan library yang dibutuhkan sudah tersedia.
5. Sesuaikan konfigurasi jaringan Wi-Fi.
6. Sesuaikan konfigurasi Firebase dengan project yang digunakan.
7. Pilih board ESP32 dan port yang sesuai.
8. Upload program ke perangkat ESP32.

### C. Konfigurasi Firebase

1. Buka Firebase Console.
2. Pilih project Firebase yang digunakan.
3. Buka Realtime Database.
4. Periksa struktur database yang digunakan oleh program ESP32.
5. Pastikan konfigurasi koneksi ESP32 dan dashboard sesuai.
6. Periksa proses pengiriman dan penerimaan data.

### D. Menjalankan Dashboard

1. Buka folder `public`.
2. Pastikan file HTML, CSS, JavaScript, dan aset pendukung tersedia.
3. Periksa konfigurasi Firebase pada file dashboard.
4. Jalankan website menggunakan Live Server atau Firebase Hosting.
5. Pastikan koneksi Firebase berjalan dengan baik.
6. Periksa apakah informasi kondisi slot parkir dapat ditampilkan.

## 9. Manfaat Sistem

Pengembangan IoT Smart Parking diharapkan dapat memberikan beberapa manfaat, antara lain:

- Mempermudah pemantauan kondisi area parkir.
- Membantu mengetahui ketersediaan slot parkir.
- Mengurangi pemeriksaan tempat parkir secara manual.
- Memanfaatkan teknologi IoT dalam pengelolaan fasilitas parkir.
- Mengintegrasikan perangkat elektronik dengan layanan database berbasis cloud.
- Memberikan informasi parkir melalui dashboard website.

## 10. Pengembangan Selanjutnya

Sistem ini masih dapat dikembangkan dengan menambahkan beberapa fitur, seperti:

- Penyimpanan riwayat penggunaan slot parkir.
- Sistem notifikasi ketika slot parkir berubah kondisi.
- Integrasi kamera untuk dokumentasi kendaraan.
- Pengiriman gambar sebagai bukti pendukung.
- Pengembangan sistem monitoring melalui perangkat mobile.
- Peningkatan keamanan komunikasi antara ESP32 dan Firebase.

## 11. Repository GitHub

Source code dan dokumentasi proyek dapat diakses melalui repository berikut:

**Project-IoT-SmartParking**

https://github.com/rahim-dev1414/Project-IoT-SmartParking

Repository ini digunakan sebagai tempat penyimpanan program ESP32, file dashboard website, konfigurasi Firebase, dan dokumentasi pengembangan sistem.

## 12. Penutup

IoT Smart Parking merupakan implementasi teknologi Internet of Things yang menggabungkan ESP32, sensor, Firebase Realtime Database, dan dashboard website untuk mendukung pemantauan ketersediaan tempat parkir.

Melalui sistem ini, proses pendeteksian dan penyampaian informasi kondisi parkir dapat dilakukan secara terintegrasi. Pengembangan proyek ini diharapkan menjadi salah satu solusi penerapan teknologi IoT dalam meningkatkan efisiensi pengelolaan area parkir serta menjadi dasar pengembangan sistem parkir pintar yang lebih modern.
