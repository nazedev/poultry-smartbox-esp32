# POULTRY SMARTBOX — ESP32 Main Firmware

Firmware **ESP32 DevKit v1** untuk sistem monitoring lingkungan kandang ayam pintar (*POULTRY SMARTBOX*). Perangkat ini mengintegrasikan akuisisi multi-sensor secara real-time, inferensi **Edge AI** langsung di mikrokontroler, tampilan **OLED SSD1306**, pencatatan waktu **RTC DS3231** tersinkronisasi NTP (WIB / UTC+7), alarm buzzer, serta web server lokal dengan dashboard interaktif dan API telemetri JSON.

> [!NOTE]
> Repositori ini merupakan bagian dari ekosistem **POULTRY SMARTBOX**:
> - **ESP32 Utama (`poultry-smartbox-esp32`)** — Akuisisi sensor, Edge AI, OLED, alarm, dan Web Telemetry API.
> - **ESP32-CAM (`poultry-smartbox-esp32cam`)** — Live MJPEG stream, snapshot kamera, dan kontrol lampu flash.
> - **AI & Dashboard (`poultry-smartbox-ai-dashboard`)** — Dashboard Streamlit, pelatihan model ML, integrasi LLM, dan notifikasi Telegram.

---

## Fitur Utama

- **Akuisisi Multi-Sensor Real-Time:** Pembacaan suhu dan kelembapan (`DHT11`), estimasi konsentrasi gas amonia (`MQ-135` dengan *9-sample median filter*), intensitas cahaya (`LDR DO`), dan status pintu (`IR Flying Fish` dengan debounce filter 25 ms).
- **Edge AI On-Device:** Mendukung klasifikasi lokal (`NORMAL`, `WASPADA`, `KRITIS`) menggunakan model **RandomForest 40 pohon** pada [`edge_model.h`](platformio/src/edge_model.h) (`ML_MODE 1`) atau pustaka resmi **Edge Impulse** (`ML_MODE 2`).
- **OLED & RTC DS3231:** Menampilkan ringkasan jaringan, iklim mikro, status pengecekan alat, estimasi NH3, dan hasil prediksi ML pada layar OLED 128x64 dengan stempel waktu akurat dari RTC DS3231 (sinkronisasi otomatis NTP UTC+7).
- **Kontrol Fisik & Alarm:** Piezo buzzer 4 kHz untuk peringatan gas (`>= 10 ppm`), LED indikator status `ACK` (Hijau/Merah), tombol `ACK` (auto-reset 2 jam), dan tombol `CLEAR` (tahan 1 detik).
- **Dual-Mode Wi-Fi & Web Dashboard:** Berjalan dalam mode `WIFI_AP_STA` (terhubung ke router/hotspot sekaligus menyediakan Access Point cadangan `Poultry-Smartbox` di `192.168.8.1`) dengan mDNS `poultry-esp.local`, auto-discovery kamera `poultry-cam.local`, serta dashboard HTML bawaan ([`dashboard.h`](platformio/src/dashboard.h)).

---

## Struktur Repositori

```text
poultry-smartbox-esp32/
├── arduino_ide/
│   ├── dashboard.h
│   ├── edge_model.h
│   └── poultry_smartbox_stage3_arduino.ino
├── platformio/
│   ├── src/
│   │   ├── dashboard.h
│   │   ├── edge_model.h
│   │   └── main.cpp
│   └── platformio.ini
├── .gitignore
└── README.md
```

---

## Konfigurasi Pin Hardware

Seluruh pemetaan pin berikut disesuaikan dengan **ESP32 DevKit v1**:

| Komponen | Pin ESP32 | Tipe / Antarmuka | Keterangan |
| :--- | :--- | :--- | :--- |
| **DHT11** | `GPIO 4` | Digital Input | Sensor suhu & kelembapan (VCC 3.3V) |
| **OLED SSD1306** | `GPIO 21` (SDA), `GPIO 22` (SCL) | I2C (`0x3C`) | Layar 128x64 piksel |
| **RTC DS3231** | `GPIO 21` (SDA), `GPIO 22` (SCL) | I2C (`0x68`) | Real-Time Clock dengan baterai cadangan |
| **LDR Module** | `GPIO 32` | Digital Input (`DO`) | `LOW` = Terang, `HIGH` = Gelap |
| **IR Sensor (Pintu)** | `GPIO 27` | Digital Input | Sensor pintu dengan filter perubahan 25 ms |
| **MQ-135 (Gas NH3)** | `GPIO 33` | Analog Input (`ADC1`) | Melalui voltage divider 10k + 10k ohm |
| **Tombol ACK** | `GPIO 18` | `INPUT_PULLUP` | Tekan singkat untuk aktivasi status cek alat |
| **Tombol CLEAR** | `GPIO 19` | `INPUT_PULLUP` | Tahan >= 1000 ms untuk mereset status `ACK` |
| **LED Hijau** | `GPIO 13` | Digital Output | Menyala saat status `ACK` aktif |
| **LED Merah** | `GPIO 14` | Digital Output | Menyala saat status `ACK` tidak aktif |
| **Piezo / Buzzer** | `GPIO 26` | PWM / Digital Output | Driver alarm 4000 Hz (seri resistor 330 ohm) |

> [!WARNING]
> Pin ADC ESP32 bekerja pada batas tegangan **3.3V**. Pastikan output analog (`AO`) sensor MQ-135 yang disuplai 5V telah melewati rangkaian pembagi tegangan (*voltage divider* 10k + 10k ohm) sebelum masuk ke `GPIO 33`.

---

## Konfigurasi Firmware

### 1. Mode Edge AI & Buzzer

Ubah konstanta makro pada bagian atas [`main.cpp`](platformio/src/main.cpp) atau [`poultry_smartbox_stage3_arduino.ino`](arduino_ide/poultry_smartbox_stage3_arduino.ino) sebelum kompilasi:

| Konstanta | Nilai | Deskripsi |
| :--- | :--- | :--- |
| `ML_MODE` | `0` | Nonaktif (`prediction: null`) — untuk isolasi pengujian sensor |
| `ML_MODE` | `1` | **Default.** RandomForest 40 pohon offline via `edge_model.h` |
| `ML_MODE` | `2` | Edge Impulse SDK (`ESp32_inferencing.h`, membutuhkan library eksternal) |
| `BUZZER_MODE` | `1` | **Default.** Passive piezo PWM via `tone()` pada `PIEZO_FREQ_HZ` (4000 Hz) |
| `BUZZER_MODE` | `2` | Active buzzer / modul driver DC `HIGH` |

Model `edge_model.h` mengevaluasi 6 fitur berurutan: `temp_c`, `humidity_pct`, `mq_filtered`, `light_raw`, `ir_level`, dan `thi` (*Temperature-Humidity Index*).

### 2. Kredensial Wi-Fi

> [!IMPORTANT]
> Sebelum mengunggah firmware ke ESP32, sesuaikan kredensial Wi-Fi Station (`STA`) pada `main.cpp` / `.ino`:
> ```cpp
> constexpr char STA_SSID[] = "YOUR_WIFI_SSID";
> constexpr char STA_PASS[] = "YOUR_WIFI_PASSWORD";
> ```
> Jika router utama tidak tersedia, perangkat tetap dapat diakses melalui Access Point cadangan **`Poultry-Smartbox`** pada alamat IP **`192.168.8.1`**.

---

## Cara Build & Upload

### Opsi A: PlatformIO (Direkomendasikan)

1. Buka folder [`platformio/`](platformio/) di **VS Code** dengan ekstensi PlatformIO IDE, atau gunakan CLI:
   ```bash
   cd platformio
   pio run --target upload
   pio device monitor -b 115200
   ```
2. Seluruh dependensi pustaka telah didefinisikan pada [`platformio.ini`](platformio/platformio.ini):
   - `adafruit/DHT sensor library@1.4.7`
   - `adafruit/Adafruit Unified Sensor@1.1.15`
   - `adafruit/Adafruit SSD1306@2.5.18`
   - `adafruit/Adafruit GFX Library@2.0.0`
   - `adafruit/Adafruit BusIO@1.17.4`
   - `adafruit/RTClib@2.1.4`

### Opsi B: Arduino IDE

1. Buka [`arduino_ide/poultry_smartbox_stage3_arduino.ino`](arduino_ide/poultry_smartbox_stage3_arduino.ino). Pastikan `dashboard.h` dan `edge_model.h` berada di folder yang sama.
2. Pasang board **ESP32 by Espressif Systems** dan seluruh pustaka Adafruit di atas melalui Library Manager.
3. Pilih board **DOIT ESP32 DEVKIT V1**, atur Baud Rate Serial Monitor ke `115200`, lalu klik **Upload**.

---

## Referensi API & Komunikasi

Web server berjalan pada port `80` dan dapat diakses melalui IP lokal ESP32, `http://poultry-esp.local`, atau `http://192.168.8.1` (mode AP).

| Method | Endpoint | Parameter | Deskripsi |
| :--- | :--- | :--- | :--- |
| `GET` | `/` | - | Halaman utama Dashboard Web lokal |
| `GET` | `/telemetry` | - | Mengambil data sensor, gas, RTC, & prediksi Edge AI (JSON) |
| `GET` | `/buzzer_test` | `mode` (`tone2500`, `tone4000`, `dc`) | Menguji suara dan mode buzzer selama 400 ms |
| `POST` | `/prediction` | - | Konfirmasi status modul inferensi on-device |
| `GET` / `POST` | `/cam_register` | `ip` (IPv4 string) | Mendaftarkan IP modul ESP32-CAM ke telemetry |
| `GET` / `POST` | `/set_time` | `y`, `mo`, `d`, `h`, `mi`, `s` | Menyelaraskan waktu RTC DS3231 dari browser |

### Contoh Request & Response

#### 1. `GET /telemetry`

```bash
curl -s http://poultry-esp.local/telemetry
```

```json
{
  "schema_version": 2,
  "device": "poultry-devkit",
  "uptime_ms": 142500,
  "sta_ssid": "YOUR_WIFI_SSID",
  "sta_connected": true,
  "sta_ip": "192.168.1.45",
  "ap_ip": "192.168.8.1",
  "cam_url": "http://192.168.1.50",
  "buzzer_mode": "passive_tone",
  "buzzer_hz": 4000,
  "rtc_status": "read_ok",
  "rtc_sync_source": "ntp_wib",
  "timestamp": "2026-12-11T20:10:00",
  "dht_valid": true,
  "temp_c": 29.4,
  "humidity_pct": 68.0,
  "light_mode": "DO",
  "light_raw": 0,
  "light_category": "Terang",
  "light_calibrated": false,
  "mq_raw": 1420,
  "mq_filtered": 1420,
  "mq_mv": 1145,
  "mq_vpin_v": 1.145,
  "mq_vout_v": 2.290,
  "mq_rs_ohm": 7889.4,
  "mq_ratio": 0.744,
  "gas_status": "formula_reference_uncalibrated",
  "door_status": "Tertutup",
  "ir_level": 0,
  "ir_transitions": 2,
  "ir_detected_in_window": false,
  "ack": false,
  "ack_remaining_s": 0,
  "nh3_ppm_estimate": 10.27,
  "nh3_display": "10.27 ppm",
  "nh3_status": "WASPADA",
  "alarm": true,
  "prediction": "NORMAL",
  "confidence": 0.85,
  "prediction_confidence": 0.85,
  "prediction_source": "edge_model_rf",
  "gas_adc_band": null,
  "gas_adc_index": null
}
```

#### 2. `GET /buzzer_test`

```bash
curl -s "http://poultry-esp.local/buzzer_test?mode=tone4000"
```

```json
{
  "status": "ok",
  "buzzer_mode": "passive_tone",
  "buzzer_hz": 4000
}
```

#### 3. `GET /cam_register` & `GET /set_time`

```bash
curl -s "http://poultry-esp.local/cam_register?ip=192.168.1.50"
```

```json
{
  "status": "ok"
}
```

```bash
curl -s "http://poultry-esp.local/set_time?y=2026&mo=12&d=11&h=20&mi=15&s=0"
```

```json
{
  "status": "ok",
  "rtc_sync_source": "browser_sync",
  "timestamp": "2026-12-11T20:15:00"
}
```

#### 4. Perintah Serial (115200 baud)

Sinkronisasi waktu RTC juga dapat dikirim melalui Serial Monitor dengan format ISO-8601 lokal:

```text
SET_TIME:2026-12-11T20:15:00
```

Respons perangkat:

```json
{"cmd":"SET_TIME","status":"ok","time":"2026-12-11T20:15:00"}
```

---

## Ambang Batas Gas NH3 & Perilaku Alarm

| Rentang Estimasi NH3 | Status (`nh3_status`) | Status Alarm (`alarm`) | Perilaku Buzzer |
| :--- | :--- | :--- | :--- |
| `< 10.0 ppm` | `NORMAL` | `false` | Mati |
| `10.0 – 25.0 ppm` | `WASPADA` | `true` | Berbunyi periodik (500 ms on/off) |
| `25.1 – 50.0 ppm` | `BAHAYA` | `true` | Berbunyi periodik (500 ms on/off) |
| `> 50.0 ppm` | `KRITIS` | `true` | Berbunyi periodik (500 ms on/off) |

> [!CAUTION]
> Nilai `MQ_RO_OHMS` (`10597.0`) dan kurva rasio `Rs/Ro` pada firmware adalah konstanta acuan perangkat lunak (`formula_reference_uncalibrated`), bukan hasil kalibrasi gas amonia murni di laboratorium. Lakukan kalibrasi ulang di udara bersih sebelum penggunaan produksi.

> [!TIP]
> Tombol `ACK` hanya menandai status inspeksi petugas (LED Hijau menyala dan mereset otomatis setelah 2 jam). Status `ACK` **tidak** membisukan alarm buzzer apabila kadar gas terdeteksi `>= 10.0 ppm`.
