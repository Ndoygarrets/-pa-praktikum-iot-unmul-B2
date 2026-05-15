# 🌱 Sistem Monitoring Penyiraman Otomatis Berbasis IoT

## 📌 Identitas Kelompok

| Nama Anggota | NIM | Tugas |
|---|---|---|
| Muhammad Ariando | 086 | Programmer ESP32 & MQTT |
| AHMADYANI | 055 | Wiring & Hardware |
| Muhammad Asadin Nur| 061 | Kodular & Dashboard |


---

# 📖 Judul Projek Akhir

Sistem Penyiraman Otomatis Tanaman Berbasis Internet of Things (IoT) Menggunakan ESP32, MQTT, Telegram, dan Kodular

---

# 📄 Deskripsi Projek

Projek ini merupakan sistem penyiraman tanaman otomatis berbasis Internet of Things (IoT) yang dirancang menggunakan mikrokontroler ESP32. Sistem bekerja dengan membaca kondisi kelembapan tanah menggunakan sensor soil moisture serta memonitor level air tandon menggunakan sensor ultrasonik HC-SR04.

Data sensor dikirim menggunakan protokol MQTT menuju aplikasi Kodular sebagai monitoring real-time. Sistem juga terintegrasi dengan Telegram Bot untuk memberikan notifikasi otomatis dan kontrol jarak jauh.

Fitur utama sistem:
- Monitoring kelembapan tanah
- Monitoring level air tandon
- Penyiraman otomatis
- Kontrol pompa manual dari Kodular
- Monitoring real-time MQTT
- Notifikasi Telegram
- Penyimpanan log menggunakan LittleFS

---

# 👨‍💻 Pembagian Tugas Individu

## 1. Muhammad Ariando
- Membuat program ESP32
- Integrasi MQTT
- Integrasi Telegram Bot
- Pembuatan logika otomatis pompa

## 2. AHMADYANI
- Perancangan wiring hardware
- Pemasangan sensor
- Pengujian relay dan pompa

## 3. Muhammad Ariando Ferdiam
- Membuat aplikasi Kodular
- Membuat dashboard monitoring
- Pengujian komunikasi MQTT



---

# 🔧 Komponen yang Digunakan

| No | Komponen | Jumlah |
|---|---|---|
| 1 | ESP32 Devkit V1 | 1 |
| 2 | Sensor Soil Moisture | 1 |
| 3 | Sensor Ultrasonik HC-SR04 | 1 |
| 4 | Relay 1 Channel | 1 |
| 5 | Mini Water Pump | 1 |
| 6 | LED Merah | 1 |
| 7 | LED Kuning | 1 |
| 8 | LED Hijau | 1 |
| 9 | Resistor 220Ω | 3 |
| 10 | Breadboard | 1 |
| 11 | Kabel Jumper | Secukupnya |
| 12 | Adaptor Power Supply | 1 |

---

# 🔌 Konsep yang Digunakan

- Internet of Things (IoT)
- MQTT Protocol
- ESP32 Microcontroller
- Telegram Bot
- Kodular Android App
- Monitoring Real-Time
- Sensor Automation
- LittleFS Data Logging

---

# 📡 Topik MQTT

| Topic | Fungsi |
|---|---|
| kelompok2/iot/jarak | Mengirim data jarak ultrasonik |
| kelompok2/iot/water_percent | Persentase level air |
| kelompok2/iot/soil_percent | Persentase kelembapan tanah |
| kelompok2/iot/tanah | Status tanah |
| kelompok2/iot/air | Status air |
| kelompok2/iot/status_pump | Status pompa |
| kelompok2/iot/pump | Kontrol pompa dari Kodular |
| kelompok2/iot/mode | Status mode otomatis/manual |

---

# ⚙️ Cara Kerja Sistem

1. Sensor soil moisture membaca kelembapan tanah.
2. Sensor HC-SR04 membaca level air tandon.
3. ESP32 memproses data sensor.
4. Jika tanah kering dan air tersedia:
   - Pompa otomatis menyala.
5. Data dikirim ke MQTT Broker.
6. Kodular menampilkan monitoring real-time.
7. Telegram mengirim notifikasi kondisi sistem.
8. Semua aktivitas disimpan ke LittleFS.

---

# 🖥️ Board Schematic

<img width="677" height="412" alt="image" src="https://github.com/user-attachments/assets/1ddb7044-ab30-478a-ad34-dd0cdc20abdb" />

