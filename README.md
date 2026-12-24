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
Bagian,Jenis Sinyal,Pin / Kanal,Keterangan
PIR Motion Sensor,Digital Biner (0/1),GPIO 27,"0 = tenang, 1 = ada gerakan"
Sensor DHT22,Digital Numerik (float),GPIO 15,Mengukur suhu (°C) & kelembapan (%)
LED Merah,Digital (HIGH/LOW),GPIO 2,Menyala saat status BAHAYA
Buzzer,Frekuensi Audio (tone),GPIO 4,Berbunyi 1000 Hz saat BAHAYA
Uplink MQTT (sensor),JSON via TCP/IP,broker.hivemq.com:1883,"Periodik tiap 2 detik (0,5 Hz)"
Downlink MQTT (kontrol),String (ARM/DISARM),broker.hivemq.com:1883,Event-driven saat saklar dashboard diubah

⚙️ Logika & Cara Kerja Sistem
1. Setiap 2 detik, ESP32 membaca data suhu, kelembapan (DHT22), dan status gerak (PIR).

2. Jika mode alarm ARM dan terdeteksi gerakan (gerak == 1) atau suhu ≥ 35.0°C:

Status berubah menjadi BAHAYA.

LED merah menyala dan Buzzer berbunyi.

Node-RED menampilkan pop-up Peringatan di pojok kanan atas dashboard.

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
Buka link simulasi Wokwi (atau impor sketch.ino dan diagram.json ke proyek ESP32 baru di wokwi.com dengan library PubSubClient dan DHT sensor library).

Klik tombol Start Simulation (Play) hingga Serial Monitor menampilkan Terhubung! dan data JSON mulai terkirim.

2. Node-RED:
Jalankan Node-RED, lalu impor file flows.json melalui menu ☰ → Import.

Pastikan paket node-red-dashboard sudah terpasang di Manage palette.

Klik Deploy, lalu buka http://localhost:1880/ui di browser untuk melihat Dashboard Security Panel.
