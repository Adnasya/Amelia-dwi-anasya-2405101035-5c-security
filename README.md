# Amelia-dwi-anasya-2405101035-5c-security
# 🛡️ Smart Home Security Panel (ESP32 × MQTT × Node-RED)

Proyek UAS Internet of Things (IoT) yang mensimulasikan sistem keamanan dan pemantauan suhu ruangan berbasis **ESP32** menggunakan simulator **Wokwi**, dengan komunikasi **2 arah** melalui protokol **MQTT (`broker.hivemq.com`)** dan visualisasi dashboard *real-time* di **Node-RED**.

---

## 👤 Identitas Mahasiswa
- **Nama:** Amelia
- **NIM:** 2405101035
- **Kelas:** 5C
- **Mata Kuliah:** Internet of Things (IoT) — Proyek UAS
- **Link Simulasi Wokwi:** https://wokwi.com/projects/484218516760604673

---

## ✨ Fitur Utama
- **Deteksi Gerak (*Motion Detection*):** Menggunakan sensor PIR untuk mendeteksi keberadaan gerakan di dalam ruangan.
- **Monitoring Suhu & Kelembapan:** Menggunakan sensor DHT22 secara *real-time*.
- **Peringatan Otomatis (Aktuator):** LED merah menyala dan Buzzer berbunyi otomatis ketika terdeteksi gerakan atau suhu ≥ 35°C.
- **Komunikasi MQTT 2 Arah:**
  - *Publish* data sensor (JSON) dari ESP32 ke Node-RED.
  - *Subscribe* perintah kontrol (`ARM` / `DISARM`) dari Node-RED ke ESP32.
- **Dashboard Node-RED Interaktif (`Security Panel`):**
  - *Gauge* (Speedometer) **Suhu Ruangan (°C)**
  - *Donut Gauge* **Kelembapan (%)**
  - *Chart* **Grafik Suhu *Real-Time***
  - *Text* **Deteksi Gerak** & **Status Keamanan**
  - *Notification* Pop-up peringatan otomatis saat status **`BAHAYA`**
  - *Switch* **Sistem Alarm** untuk mengaktifkan/menonaktifkan alarm dari dashboard

---

## 🔌 Komponen & Konfigurasi Pin (Wiring)

| Komponen | Pin Komponen | Pin ESP32 | Fungsi |
| :--- | :--- | :--- | :--- |
| **PIR Motion Sensor** | VCC / GND / OUT | `5V` / `GND.1` / `GPIO 27` | Mendeteksi gerakan |
| **DHT22** | VCC / GND / SDA | `3V3` / `GND.2` / `GPIO 15` | Membaca suhu & kelembapan |
| **LED Merah + Resistor 220 Ω** | Anode (`A`) / Cathode (`C`) | `GPIO 2` / `GND.3` | Indikator visual alarm |
| **Buzzer** | Positif (`2`) / Negatif (`1`) | `GPIO 4` / `GND.2` | Alarm suara peringatan |

---

## 📚 Library yang Digunakan (Wokwi)
1. **`PubSubClient`** *(by Nick O'Leary)* — Komunikasi protokol MQTT.
2. **`DHT sensor library`** *(by Adafruit)* — Membaca data sensor DHT22.

---

## 📡 Konfigurasi MQTT

| Parameter | Nilai |
| :--- | :--- |
| **Broker** | `broker.hivemq.com` |
| **Port** | `1883` |
| **Topik Sensor (ESP32 → Node-RED)** | `smarthome/2405101035/sensor` |
| **Topik Kontrol (Node-RED → ESP32)** | `smarthome/2405101035/kontrol` |

### Contoh Format Data JSON (`sensor`)
```json
{
  "suhu": 28.5,
  "kelembapan": 55.0,
  "gerak": 1,
  "status": "BAHAYA"
}
```

Perintah Kontrol (kontrol)
ARM → Mengaktifkan sistem alarm otomatis.

DISARM → Menonaktifkan sistem alarm (LED mati & Buzzer diam).

📊 Analisis Data & Sinyal

Sistem Smart Home Security Panel menggunakan kombinasi sinyal input, sinyal output, dan sinyal komunikasi dua arah berbasis MQTT. Pada sisi input, sensor PIR Motion (GPIO 27) menghasilkan sinyal digital biner bernilai 0 saat ruangan tenang dan bernilai 1 saat terdeteksi gerakan, sedangkan sensor DHT22 (GPIO 15) menghasilkan sinyal digital numerik (float) berupa data suhu (°C) dan kelembapan (%). Pada sisi output, LED merah (GPIO 2) dikendalikan dengan sinyal digital HIGH/LOW sebagai indikator visual bahaya, sementara Buzzer (GPIO 4) dikendalikan dengan sinyal frekuensi audio 1000 Hz (tone) sebagai alarm suara saat status BAHAYA dan dihentikan (noTone) saat kondisi AMAN atau NONAKTIF. Untuk komunikasi data, ESP32 mengirimkan payload JSON (suhu, kelembapan, gerak, status) secara periodik setiap 2 detik (0,5 Hz) ke broker publik broker.hivemq.com port 1883 pada topik smarthome/2405101035/sensor yang kemudian divisualisasikan di Node-RED dalam bentuk Gauge, Donut, Chart, Text, dan pop-up Notification. Sebaliknya, komunikasi dari Node-RED ke ESP32 bersifat berbasis kejadian (event-driven) melalui topik smarthome/2405101035/kontrol yang mengirimkan perintah string ARM untuk mengaktifkan alarm atau DISARM untuk menonaktifkan alarm dari jarak jauh.

⚙️ Logika & Cara Kerja Sistem
1. Setiap 2 detik, ESP32 membaca data suhu, kelembapan (DHT22), dan status gerak (PIR).

2. Jika mode alarm ARM dan terdeteksi gerakan (gerak == 1) atau suhu ≥ 35.0°C:

• Status berubah menjadi BAHAYA.

• LED merah menyala dan Buzzer berbunyi.

• Node-RED menampilkan pop-up Peringatan di pojok kanan atas dashboard.

3. Jika kondisi aman (tidak ada gerakan dan suhu < 35.0°C): status AMAN, LED & Buzzer mati.

4. Jika saklar Sistem Alarm di dashboard dimatikan (DISARM): ESP32 menerima perintah via MQTT dan langsung menonaktifkan alarm (NONAKTIF).

📁 Struktur File Repositori
1. sketch.ino — Kode program utama ESP32 (WiFi, sensor, logika alarm, MQTT 2 arah).

2. diagram.json — File rangkaian dan tata letak komponen Wokwi.

3. flows.json — Ekspor alur (flow) Node-RED SmartHome Security.

4. README.md — Dokumentasi proyek.

5. Screenshot dokumentasi rangkaian Wokwi, flow Node-RED, dan Dashboard UI.

🚀 Cara Menjalankan Proyek
1. Wokwi:
• Buka link simulasi Wokwi (atau impor sketch.ino dan diagram.json ke proyek ESP32 baru di wokwi.com dengan library PubSubClient dan DHT sensor library).

• Klik tombol Start Simulation (Play) hingga Serial Monitor menampilkan Terhubung! dan data JSON mulai terkirim.

2. Node-RED:
• Jalankan Node-RED, lalu impor file flows.json melalui menu ☰ → Import.

• Pastikan paket node-red-dashboard sudah terpasang di Manage palette.

• Klik Deploy, lalu buka http://localhost:1880/ui di browser untuk melihat Dashboard Security Panel.
