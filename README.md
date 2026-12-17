<p align="center"><img src="image/banner.jpeg" width="100%"></p>

## Ringkasan
 
Proyek ini adalah sistem kontrol kipas pendingin otomatis berbasis ESP32. Sensor DHT mengukur suhu dan kelembapan secara berkala, lalu ESP32 menyalakan kipas lewat modul relay saat suhu melewati batas atas dan mematikannya saat suhu turun ke batas bawah (histeresis). Jika suhu terlalu tinggi atau sensor gagal terbaca, sistem mengaktifkan alarm berupa LED berkedip dan buzzer. Data dan status ditampilkan pada layar OLED SSD1306, dan sistem dapat dikendalikan lewat Serial Monitor (mode otomatis, kipas manual ON/OFF, dan mute alarm). Firmware disusun dengan FreeRTOS: task sensor, kontrol, alarm, tampilan,
 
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

## Gambar Rangkaian

![[Gambar rangkaian Smart Fan]](https://github.com/DFORCE0178/kelompok-01-SmartFan/blob/56eb8983b49ac1ee5004a31954021096e768778c/image/Rangkaian%20Wokwi.jpeg)

## Cara Menjalankan

1. Buka [Wokwi](https://wokwi.com) dan buat proyek ESP32 baru.
2. Salin kode program [Code](https://github.com/DFORCE0178/kelompok-01-Sistem-Kontrol-Kipas-Pendingin-Berbasis-ESP32-dan-DHT22/tree/391b8dbc0d83f471628a26bd74eabf94b8c189dd/Code).
3. Tambahkan library **DHT sensor library** dan **LiquidCrystal I2C** lewat Library Manager.
4. Tambahkan komponen, lalu sambungkan sesuai tabel sambungan.
5. Tekan **Start Simulation** dan buka Serial Monitor (115200 baud).
6. Klik sensor DHT22, lalu geser suhu ke 30 °C atau lebih. Kipas menyala dan buzzer berbunyi sekali.
7. Turunkan suhu ke 29 °C (kipas tetap ON), lalu ke 28 °C atau kurang (kipas OFF).

