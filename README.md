<p align="center"><img src="image/banner.jpeg" width="100%"></p>

## Ringkasan
 
Proyek ini adalah sistem kontrol kipas pendingin otomatis berbasis ESP32. Sensor DHT mengukur suhu dan kelembapan secara berkala, lalu ESP32 menyalakan kipas lewat modul relay saat suhu melewati batas atas dan mematikannya saat suhu turun ke batas bawah (histeresis). Jika suhu terlalu tinggi atau sensor gagal terbaca, sistem mengaktifkan alarm berupa LED berkedip dan buzzer. Data dan status ditampilkan pada layar OLED SSD1306, dan sistem dapat dikendalikan lewat Serial Monitor (mode otomatis, kipas manual ON/OFF, dan mute alarm). Firmware disusun dengan FreeRTOS: task sensor, kontrol, alarm, tampilan,

1. [Anggota Kelompok dan Peran](#anggota-kelompok-01)
2. [Struktur Repositori](#struktur-repositori)
3. [Cara Kerja Singkat](#cara-kerja-singkat)
4. [Kebutuhan Perangkat Keras](#kebutuhan-perangkat-keras)
5. [Rangkaian dan Pin](#rangkaian-dan-pin)
6. [Kebutuhan Perangkat Lunak](#kebutuhan-perangkat-lunak)
7. [Build dan Upload ke ESP32](#build-dan-upload-ke-esp32)
8. [Menjalankan di Wokwi (Tanpa Alat Fisik)](#menjalankan-di-wokwi-tanpa-alat-fisik)
9. [Cara Memakai dan Menguji](#cara-memakai-dan-menguji)
10. [Pemecahan Masalah](#pemecahan-masalah)
11. [Video Demo](#video-demo)
12. [Status Fitur](#status-fitur)

## Anggota Kelompok 01
 
| No | Nama | NIM | Peran |
|----|------|-----|-------|
| 1 | Dewo Dzaki | 2409076022 | Repo Github |
| 2 | Ahmad Irfani | 2409076012 | Firware & perangkat keras |
| 3 | Chelsi Kamera | 2409076009 | Laporan  |

## Struktur Repositori
```text
kelompok-01-SmartFan/
├── README.md
├── .gitignore
├── Code/
│   ├── platformio.ini
│   ├── src/main.cpp
│   ├── include/konfigurasi.h
│   ├── include/rahasia.contoh.h
│   ├── diagram.json
│   ├── libraries.txt
│   └── wokwi.toml
├── Document/
│   ├── proposal.pdf
│   ├── laporan-kemajuan.pdf
│   ├── laporan-akhir.pdf
│   └── slide-presentasi.pdf
├── Image/
└── video/TAUTAN-VIDEO.md
```
## Cara Kerja Singkat
 
1. **Task Sensor** membaca suhu dan kelembapan setiap 2 detik.
2. **Task Kontrol** memutuskan status kipas dan alarm berdasarkan suhu dan mode.
3. **Task Alarm** mengedipkan LED dan membunyikan buzzer setiap 250 ms saat alarm aktif.
4. **Task Display** memperbarui layar OLED setiap 500 ms.
5. **Task Serial** membaca perintah dari Serial Monitor.
 
Parameter kontrol (dapat diubah di bagian atas `src/main.cpp`):
 
| Parameter | Nilai | Keterangan |
|-----------|-------|------------|
| `SUHU_ON` | 28 °C | Kipas menyala saat suhu ≥ nilai ini (mode otomatis) |
| `SUHU_OFF` | 27 °C | Kipas mati saat suhu ≤ nilai ini (mode otomatis) |
| `ALARM_ON` | 30 °C | Alarm aktif saat suhu ≥ nilai ini atau sensor gagal |
| `ALARM_OFF` | 28 °C | Alarm mati saat suhu ≤ nilai ini |
 
Jika sensor tidak memberi data baru selama lebih dari 5 detik, data dianggap tidak valid: layar menampilkan `SENSOR ERROR!`, kipas menyala sebagai pengaman (mode otomatis), dan alarm aktif.
 
## Kebutuhan Perangkat Keras
 
| Komponen | Jumlah | Catatan |
|----------|--------|---------|
| Board ESP32 DevKit (ESP32 Dev Module, 30/38 pin) | 1 | Berbasis chip ESP32 |
| Sensor suhu dan kelembapan DHT (DHT22 atau DHT11) | 1 | Tipe harus sama dengan `DHTTYPE` di kode |
| Layar OLED SSD1306 128x64, antarmuka I2C | 1 | Alamat `0x3C` |
| Modul relay 1 kanal (5 V) | 1 | Untuk menyalakan kipas |
| Kipas pendingin | 1 | Disambung lewat terminal relay (lihat peringatan di bawah) |
| LED | 1 | Indikator alarm |
| Resistor 220 Ω | 1 | Seri dengan LED |
| Buzzer | 1 | Buzzer aktif untuk perangkat fisik |
| Kabel jumper dan breadboard | secukupnya | |
| Kabel USB data (sesuai port ESP32) | 1 | Harus kabel data, bukan kabel khusus pengisi daya |
 
> **Peringatan keselamatan:** gunakan kipas DC bertegangan rendah (misalnya 5 V atau 12 V) dengan catu daya yang sesuai. Jangan menyambungkan tegangan listrik PLN (220 V) tanpa pengetahuan dan perlindungan yang memadai.

## Komponen dan Pin
 
| Komponen | Pin ESP32 |
|----------|-----------|
| Sensor DHT (data) | GPIO16 |
| Modul relay (IN) | GPIO25 |
| LED indikator alarm | GPIO26 |
| Buzzer | GPIO27 |
| OLED SSD1306 SDA | GPIO21 |
| OLED SSD1306 SCL | GPIO22 |

## Parameter Kontrol
 
| Parameter | Nilai |
|-----------|-------|
| Kipas ON | suhu ≥ 28 °C |
| Kipas OFF | suhu ≤ 27 °C |
| Alarm ON | suhu ≥ 30 °C atau sensor gagal terbaca |
| Alarm OFF | suhu ≤ 28 °C |
| Interval baca sensor | 2 detik |

## Kebutuhan Perangkat Lunak
 
1. **Visual Studio Code** — [unduh di sini](https://code.visualstudio.com/).
2. **Ekstensi PlatformIO IDE** — di VS Code buka tab Extensions (`Ctrl+Shift+X`), cari `PlatformIO IDE`, lalu pasang. Tunggu sampai instalasi selesai dan VS Code dimuat ulang (proses pertama bisa beberapa menit).
3. **Git** (opsional, untuk clone) — [unduh di sini](https://git-scm.com/downloads). Tanpa Git, gunakan tombol **Code → Download ZIP** di GitHub lalu ekstrak.
4. **Driver USB-serial** (hanya untuk ESP32 fisik, jika board tidak terdeteksi):
   - Chip **CP210x**: driver dari Silicon Labs.
   - Chip **CH340/CH341**: driver dari WCH.
5. **Ekstensi Wokwi for VS Code** (hanya untuk simulasi).
 
### Pustaka yang digunakan
 
Pustaka diunduh otomatis oleh PlatformIO saat build pertama (butuh koneksi internet).
 
| Pustaka | Versi |
|---------|-------|
| adafruit/DHT sensor library | ^1.4.6 |
| adafruit/Adafruit Unified Sensor | ^1.1.14 |
| adafruit/Adafruit GFX Library | ^1.11.11 |
| adafruit/Adafruit SSD1306 | ^2.5.11 |
 
Tanda `^` berarti PlatformIO boleh memasang versi yang lebih baru selama masih satu versi mayor (contoh: `^1.4.6` berarti 1.4.6 sampai di bawah 2.0.0). Pustaka `Wire` (I2C) dan FreeRTOS sudah termasuk dalam framework Arduino-ESP32 sehingga tidak perlu dipasang terpisah.
 
Isi `platformio.ini`:
 
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
 
lib_deps =
  adafruit/DHT sensor library@^1.4.6
  adafruit/Adafruit Unified Sensor@^1.1.14
  adafruit/Adafruit GFX Library@^1.11.11
  adafruit/Adafruit SSD1306@^2.5.11
```
 
## Build dan Upload ke ESP32
 
1. **Unduh proyek.**
   ```bash
   git clone https://github.com/DFORCE0178/kelompok-01-Sistem-Kontrol-Kipas-Pendingin-Berbasis-ESP32-dan-DHT22.git
   ```
   Atau unduh ZIP dari GitHub dan ekstrak.
 
2. **Buka proyek.** Di VS Code pilih **File → Open Folder**, lalu pilih folder yang berisi `platformio.ini`. PlatformIO akan mengenali proyek dan mengunduh platform serta pustaka secara otomatis (tunggu sampai selesai, lihat progres di bagian bawah VS Code).
 
3. **Rakit rangkaian** sesuai tabel pada bagian [Rangkaian dan Pin](#rangkaian-dan-pin).
 
4. **Build.** Klik ikon centang (✓) **PlatformIO: Build** di bar bawah VS Code, atau jalankan:
   ```bash
   pio run
   ```
   Build berhasil jika muncul tulisan `SUCCESS`.
 
5. **Hubungkan ESP32** ke komputer dengan kabel USB data.
 
6. **Upload.** Klik ikon panah (→) **PlatformIO: Upload**, atau jalankan:
   ```bash
   pio run -t upload
   ```
   Jika muncul tulisan `Connecting........_____` dan gagal, tekan dan tahan tombol **BOOT** pada ESP32 saat tulisan tersebut muncul, lepaskan setelah proses upload dimulai.
 
7. **Buka Serial Monitor** (ikon colokan di bar bawah, atau):
   ```bash
   pio device monitor
   ```
   Kecepatan 115200 baud sudah diatur di `platformio.ini`.
 
Jika berhasil, Serial Monitor menampilkan:
 
```
SMART FAN FREERTOS AKTIF
Perintah: auto | on | off | mute
```
 
dan layar OLED menampilkan `SMART FAN`, mode, suhu, kelembapan, serta status kipas.
 
## Menjalankan di Wokwi (Tanpa Alat Fisik)
 
Simulasi memungkinkan proyek dicoba tanpa perangkat keras.
 
1. Pasang ekstensi **Wokwi Simulator** di VS Code.
2. Aktifkan lisensi: tekan `Ctrl+Shift+P`, jalankan **Wokwi: Request a New License**, lalu ikuti petunjuk di browser (akun Wokwi gratis sudah cukup).
3. **Build firmware terlebih dahulu** dengan `pio run`. Simulator membaca file `.pio/build/esp32dev/firmware.bin` dan `firmware.elf` seperti yang tertulis di `wokwi.toml`.
4. Tekan `Ctrl+Shift+P`, jalankan **Wokwi: Start Simulator**. Rangkaian dari `diagram.json` akan terbuka dan program berjalan.
5. Untuk mengubah suhu, klik sensor DHT di simulator lalu geser slider **Temperature**.
6. Untuk mengirim perintah, ketik di **Serial Monitor** Wokwi lalu tekan Enter.
 
Penyesuaian khusus simulasi:
- **Relay:** modul relay Wokwi aktif saat pin `IN` HIGH. Ubah `#define RELAY_ACTIVE_LOW true` menjadi `false` di `src/main.cpp` saat simulasi. Kembalikan ke `true` jika relay fisik Anda bersifat active-low (relay menyala saat `IN` LOW).
- **Tipe sensor:** tipe `DHTTYPE` di kode harus sesuai dengan part sensor di `diagram.json` (`DHT11` atau `DHT22`).
- **Buzzer:** part buzzer Wokwi butuh sinyal berfrekuensi audio. Jika LED berkedip tetapi tidak ada suara, lihat [Pemecahan Masalah](#pemecahan-masalah).
 
## Cara Memakai dan Menguji
 
### Perintah Serial
 
Kirim lewat Serial Monitor (akhiri dengan Enter). Huruf besar dan kecil tidak berpengaruh.
 
| Perintah | Fungsi |
|----------|--------|
| `auto` | Kipas dikendalikan otomatis oleh suhu |
| `on` | Kipas dipaksa menyala (mode manual) |
| `off` | Kipas dipaksa mati (mode manual) |
| `mute` | Mengaktifkan atau menonaktifkan suara buzzer (LED tetap berkedip) |
 
Perintah lain akan dibalas dengan petunjuk `Gunakan: auto/on/off/mute`.
 
### Skenario pengujian
 
| Langkah | Hasil yang diharapkan |
|---------|----------------------|
| Nyalakan sistem | OLED menampilkan `SMART FAN`, lalu mode `AUTO`, suhu, dan kelembapan |
| Suhu naik hingga ≥ 28 °C | Kipas menyala (`Kipas: ON`), relay aktif |
| Suhu turun hingga ≤ 27 °C | Kipas mati (`Kipas: OFF`) |
| Suhu naik hingga ≥ 30 °C | Alarm aktif: LED berkedip, buzzer berbunyi, OLED menampilkan `ALARM!` |
| Suhu turun hingga ≤ 28 °C | Alarm berhenti, OLED menampilkan `NORMAL` |
| Kirim `on` | Mode `MANUAL ON`, kipas menyala walau suhu rendah |
| Kirim `off` | Mode `MANUAL OFF`, kipas mati walau suhu tinggi |
| Kirim `auto` | Kembali ke mode otomatis |
| Kirim `mute` saat alarm | Buzzer diam, LED tetap berkedip |
| Cabut kabel data sensor | OLED menampilkan `SENSOR ERROR!`, alarm aktif |
 
## Pemecahan Masalah
 
| Gejala | Kemungkinan penyebab dan solusi |
|--------|---------------------------------|
| Serial Monitor menampilkan `OLED tidak terdeteksi!` | Periksa kabel SDA (GPIO21) dan SCL (GPIO22) serta suplai 3V3 dan GND. Beberapa OLED memakai alamat `0x3D`; ubah `0x3C` pada `oled.begin(...)` di `main.cpp`. |
| Port ESP32 tidak muncul / upload gagal | Gunakan kabel USB data, pasang driver CP210x atau CH340, coba port USB lain. Tahan tombol **BOOT** saat proses `Connecting...`. |
| OLED menampilkan `SENSOR ERROR!` | Periksa kabel data sensor ke GPIO16 dan suplai daya sensor. Pastikan `DHTTYPE` sesuai sensor (DHT11 atau DHT22). Sensor DHT hanya bisa dibaca sekali setiap sekitar 2 detik. |
| Kipas bekerja terbalik (menyala saat seharusnya mati) | Ubah nilai `RELAY_ACTIVE_LOW` di `main.cpp` (`true` untuk relay active-low, `false` untuk active-high). |
| Layar OLED kosong padahal tidak ada error | Periksa kabel I2C dan pastikan resolusi layar 128x64. |
| Build gagal karena pustaka tidak ditemukan | Pastikan komputer terhubung ke internet saat build pertama, lalu jalankan ulang `pio run`. |
| Di Wokwi: LED berkedip tapi buzzer tidak bersuara | Ganti pada `TaskAlarm` baris `digitalWrite(BUZZER, blink && !s.mute);` dengan `if (blink && !s.mute) tone(BUZZER, 2000); else noTone(BUZZER);`. Pada perangkat fisik dengan buzzer aktif, kode asli sudah benar. Pastikan juga tab browser tidak di-mute dan `volume` buzzer di `diagram.json` tidak terlalu kecil. |
| Di Wokwi: simulasi tidak mau mulai | Pastikan `pio run` sudah dijalankan sehingga file `.pio/build/esp32dev/firmware.bin` ada, dan lisensi Wokwi sudah aktif. |
| Buzzer tetap diam setelah alarm kedua | Kemungkinan mute masih aktif. Kirim `mute` sekali lagi. |
 
## Video Demo
 
[[Tonton video demo di sini]](https://drive.google.com/drive/u/3/folders/15e4dIY3slHbN1LmzzVSJe5YdDbQ8rzxO)

## Gambar Rangkaian

![Gambar rangkaian Smart Fan](https://github.com/DFORCE0178/kelompok-01-SmartFan/blob/56eb8983b49ac1ee5004a31954021096e768778c/image/Rangkaian%20Wokwi.jpeg)

## Cara Menjalankan

1. Buka [Wokwi](https://wokwi.com) dan buat proyek ESP32 baru.
2. Salin kode program [Code](https://github.com/DFORCE0178/kelompok-01-Sistem-Kontrol-Kipas-Pendingin-Berbasis-ESP32-dan-DHT22/tree/391b8dbc0d83f471628a26bd74eabf94b8c189dd/Code).
3. Tambahkan library **DHT sensor library** dan **LiquidCrystal I2C** lewat Library Manager.
4. Tambahkan komponen, lalu sambungkan sesuai tabel sambungan.
5. Tekan **Start Simulation** dan buka Serial Monitor (115200 baud).
6. Klik sensor DHT22, lalu geser suhu ke 30 °C atau lebih. Kipas menyala dan buzzer berbunyi sekali.
7. Turunkan suhu ke 29 °C (kipas tetap ON), lalu ke 28 °C atau kurang (kipas OFF).

## Status Fitur
 
| Fitur | Status |
|-------|--------|
| Pembacaan suhu dan kelembapan (task sensor) | ✅ Berjalan |
| Kontrol kipas otomatis dengan histeresis | ✅ Berjalan |
| Mode manual ON/OFF lewat Serial | ✅ Berjalan |
| Alarm LED berkedip dan buzzer | ✅ Berjalan |
| Mute alarm lewat Serial | ✅ Berjalan |
| Tampilan OLED (suhu, kelembapan, mode, status) | ✅ Berjalan |
| Arsitektur FreeRTOS (queue, mutex, multi-task) | ✅ Berjalan |
| Simulasi di Wokwi | ✅ Berjalan |
| Pengujian pada perangkat keras fisik | ⏳ sudah |
| Kontrol lewat jaringan (WiFi, web, atau MQTT) | ❌ Belum ada |
