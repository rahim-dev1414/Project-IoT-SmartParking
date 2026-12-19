SMARTPARKING - WEBSITE HOSTING

Isi:
- public/index.html : dashboard responsif untuk laptop dan HP
- firebase.json : konfigurasi Firebase Hosting
- .firebaserc : project alias
- README.txt : panduan deployment

Project ID: smartparking-39aaf
Database URL: https://smartparking-contoh-default-rtdb.firebaseio.com

PANDUAN DEPLOY (Windows / macOS / Linux)
1. Install Node.js versi LTS dari https://nodejs.org/
2. Buka Terminal / Command Prompt.
3. Jalankan:
   npm install -g firebase-tools
4. Login:
   firebase login
   Browser terbuka; login dengan akun Google yang punya akses ke project SmartParking.
5. Ekstrak ZIP ini ke folder, lalu di Terminal masuk ke folder hasil ekstrak (folder yang berisi firebase.json).
6. Jalankan:
   firebase use smartparking-39aaf
   firebase deploy --only hosting
7. Tunggu selesai. Terminal akan menampilkan Hosting URL, biasanya:
   https://smartparking-contoh.web.app
   atau https://smartparking-contoh.firebaseapp.com
8. Buka URL tersebut dari laptop dan HP. Simpan sebagai bookmark.

PENTING:
- Dashboard mengambil /parking.json dari Realtime Database dengan polling 1.5 detik.
- Database Rules publik read/write yang dipakai saat uji coba tidak aman untuk pemakaian umum.
  Sebelum dipublikasikan secara luas, aktifkan Firebase Authentication dan batasi Rules.
- URL website yang dipublikasikan bukan URL database.
- ESP32 sketch yang ada tetap mengirim data ke node /parking.
