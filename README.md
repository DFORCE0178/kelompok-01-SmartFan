<p align="center"><img src="image/banner.jpeg" width="100%"></p>

## Ringkasan
 
SmartFan adalah kipas angin pintar berbasis mikrokontroler yang mengatur kecepatan kipas secara otomatis sesuai suhu ruangan.
 
## Anggota Kelompok 01
 
| No | Nama | NIM | Peran |
|----|------|-----|-------|
| 1 | Dewo Dzaki | 2409076022 | Repo Github |
| 2 | Ahmad Irfani | 2409076012 | Firware & perangkat keras |
| 3 | Chelsi Kamera | 2409076009 | Laporan  |

## Gambar Rangkaian

![Gambar rangkaian Smart Fan](image/rangkaian.png)

## Cara Menjalankan

1. Buka [Wokwi](https://wokwi.com) dan buat proyek ESP32 baru.
2. Salin kode program [Code](https://github.com/DFORCE0178/kelompok-01-Sistem-Kontrol-Kipas-Pendingin-Berbasis-ESP32-dan-DHT22/tree/391b8dbc0d83f471628a26bd74eabf94b8c189dd/Code).
3. Tambahkan library **DHT sensor library** dan **LiquidCrystal I2C** lewat Library Manager.
4. Tambahkan komponen, lalu sambungkan sesuai tabel sambungan.
5. Tekan **Start Simulation** dan buka Serial Monitor (115200 baud).
6. Klik sensor DHT22, lalu geser suhu ke 30 °C atau lebih. Kipas menyala dan buzzer berbunyi sekali.
7. Turunkan suhu ke 29 °C (kipas tetap ON), lalu ke 28 °C atau kurang (kipas OFF).

