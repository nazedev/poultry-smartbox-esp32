#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#include "dashboard.h"

// --- Mode Edge AI & Buzzer ---
// ML_MODE: 0 = Off, 1 = RandomForest (edge_model.h), 2 = Edge Impulse
#define ML_MODE        1
// BUZZER_MODE: 1 = Passive PWM (tone), 2 = Active DC HIGH
#define BUZZER_MODE    1
#define PIEZO_FREQ_HZ  4000

#if ML_MODE == 1
  #include "edge_model.h"
#elif ML_MODE == 2
  #include <ESp32_inferencing.h>
#endif

// --- Pin Hardware (ESP32 DevKit v1) ---
constexpr uint8_t PIN_DHT         = 4;
constexpr uint8_t PIN_I2C_SDA     = 21;
constexpr uint8_t PIN_I2C_SCL     = 22;
constexpr uint8_t ADDR_OLED       = 0x3C;
constexpr uint8_t ADDR_RTC        = 0x68;

constexpr uint8_t PIN_LIGHT_DO    = 32;
constexpr uint8_t PIN_IR_DOOR     = 27;
constexpr uint8_t PIN_MQ135_AO    = 33;

constexpr uint8_t PIN_BTN_ACK     = 18;
constexpr uint8_t PIN_BTN_CLEAR   = 19;
constexpr uint8_t PIN_LED_GREEN   = 13;
constexpr uint8_t PIN_LED_RED     = 14;
constexpr uint8_t PIN_PIEZO       = 26;

// --- Konfigurasi Wi-Fi & Parameter Sensor ---
constexpr char STA_SSID[]         = "YOUR_WIFI_SSID";
constexpr char STA_PASS[]         = "YOUR_WIFI_PASSWORD";
constexpr char AP_SSID[]          = "Poultry-Smartbox";
constexpr char AP_PASS[]          = "SmartboxTest24";

constexpr bool MQ_CALIBRATED_MODE = true;
constexpr float MQ_VC_VOLTS       = 5.0f;
constexpr float MQ_RL_EFF_OHMS    = 6666.67f;
constexpr float MQ_RO_OHMS        = 10597.0f;
constexpr float MQ_RATIO_10PPM    = 1.50f;
constexpr float MQ_RATIO_100PPM   = 0.75f;

constexpr uint32_t TELEMETRY_INTERVAL_MS = 2000;
constexpr uint32_t DEBOUNCE_BTN_MS       = 30;
constexpr uint32_t CLEAR_HOLD_MS         = 1000;
constexpr uint32_t ACK_AUTO_RESET_MS     = 2UL * 60UL * 60UL * 1000UL;
constexpr uint32_t IR_FILTER_MS          = 25;
constexpr uint32_t BEEP_SHORT_MS         = 200;
constexpr uint32_t BEEP_TEST_MS          = 400;
constexpr uint32_t ALARM_TOGGLE_MS       = 500;
constexpr long     RTC_WIB_OFFSET_SEC    = 7L * 3600L;

// --- Objek & State Global ---
WebServer server(80);
DHT dht(PIN_DHT, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
RTC_DS3231 rtc;

char telemetryJson[1536] = "";
bool wifiAPOK       = false;
bool mdnsStarted    = false;
bool displayOK      = false;
bool rtcReady       = false;
bool rtcNtpSynced   = false;
const char* rtcSyncSource = "not_detected";

bool ackActive           = false;
uint32_t ackActivatedMs  = 0;
char registeredCamUrl[56] = "";

static char serialCmdBuf[160];
static size_t serialCmdLen = 0;

// State penyaring IR (25 ms) dan pelacakan perubahan kondisi pintu
int irRawSample             = -1;
int irFilteredLevel         = -1;
uint32_t irLastChangeMs     = 0;
bool irSawLow               = false;
bool irSawHigh              = false;
bool irDetectedInWindow     = false;
uint32_t irTransitions      = 0;

// State buzzer non-blocking (bisa diuji lewat /buzzer_test)
uint8_t activeBuzzerMode    = BUZZER_MODE;
uint16_t activeBuzzerHz     = PIEZO_FREQ_HZ;
uint32_t shortBeepUntilMs   = 0;
bool gasAlarmActive         = false;

struct DebouncedButton {
  uint8_t pin;
  bool rawPressed    = false;
  bool stablePressed = false;
  bool fired         = false;
  uint32_t changedMs = 0;
  uint32_t pressedMs = 0;

  explicit DebouncedButton(uint8_t p) : pin(p) {}

  bool checkHold(uint32_t now, uint32_t holdMs) {
    const bool down = (digitalRead(pin) == LOW);
    if (down != rawPressed) {
      rawPressed = down;
      changedMs = now;
    }
    if (rawPressed != stablePressed && (now - changedMs >= DEBOUNCE_BTN_MS)) {
      stablePressed = rawPressed;
      pressedMs = now;
      fired = false;
    }
    if (stablePressed && rawPressed && !fired && (now - pressedMs >= holdMs)) {
      fired = true;
      return true;
    }
    return false;
  }
};

DebouncedButton btnAck(PIN_BTN_ACK);
DebouncedButton btnClear(PIN_BTN_CLEAR);

#if ML_MODE == 2
static float eiFeatures[4] = {0.0f, 0.0f, 0.0f, 0.0f};

static int eiGetFeatureData(size_t offset, size_t length, float* out_ptr) {
  if (offset + length > 4) return -1;
  memcpy(out_ptr, eiFeatures + offset, length * sizeof(float));
  return 0;
}
#endif

// --- Utilitas I2C, Median MQ-135, & Buzzer ---
static bool i2cPresent(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

static void sortIntArray(int* arr, size_t n) {
  for (size_t i = 1; i < n; i++) {
    int key = arr[i];
    size_t j = i;
    while (j > 0 && arr[j - 1] > key) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = key;
  }
}

static uint32_t sortAndMedianU32(uint32_t* arr, size_t n) {
  for (size_t i = 1; i < n; i++) {
    uint32_t key = arr[i];
    size_t j = i;
    while (j > 0 && arr[j - 1] > key) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = key;
  }
  return arr[n / 2];
}

static void readMqMedian9(int& outAdc, uint32_t& outMv) {
  constexpr size_t N = 9;
  int rawBuf[N];
  uint32_t mvBuf[N];
  for (size_t i = 0; i < N; i++) {
    rawBuf[i] = analogRead(PIN_MQ135_AO);
    mvBuf[i]  = analogReadMilliVolts(PIN_MQ135_AO);
    delayMicroseconds(250);
  }
  sortIntArray(rawBuf, N);
  outAdc = rawBuf[N / 2];
  outMv  = sortAndMedianU32(mvBuf, N);
}

static void setPiezo(bool on, uint8_t mode, uint16_t freqHz) {
  static bool prevOn = false;
  static uint8_t prevMode = 0;
  static uint16_t prevHz = 0;
  if (on == prevOn && (!on || (mode == prevMode && freqHz == prevHz))) return;
  prevOn = on;
  prevMode = mode;
  prevHz = freqHz;

  if (!on) {
    noTone(PIN_PIEZO);
    pinMode(PIN_PIEZO, OUTPUT);
    digitalWrite(PIN_PIEZO, LOW);
    return;
  }
  if (mode == 2) {
    noTone(PIN_PIEZO);
    pinMode(PIN_PIEZO, OUTPUT);
    digitalWrite(PIN_PIEZO, HIGH);
  } else {
    tone(PIN_PIEZO, freqHz);
  }
}

static const char* buzzerModeLabel() {
  return (activeBuzzerMode == 2) ? "active_dc_high" : "passive_tone";
}

static void updateIndicatorsAndPiezo(uint32_t now) {
  digitalWrite(PIN_LED_GREEN, ackActive ? HIGH : LOW);
  digitalWrite(PIN_LED_RED,   ackActive ? LOW : HIGH);

  const bool alarmPulse = gasAlarmActive && (((now / ALARM_TOGGLE_MS) % 2) == 0);
  const bool shortBeep  = (now < shortBeepUntilMs);
  setPiezo(alarmPulse || shortBeep, activeBuzzerMode, activeBuzzerHz);
}

static bool adjustRtcChecked(int yr, int mo, int dy, int hr, int mn, int sc, const char* src) {
  if (!rtcReady || !i2cPresent(ADDR_RTC)) return false;
  if (yr < 2025 || yr > 2099 || mo < 1 || mo > 12 || dy < 1 || dy > 31 ||
      hr < 0 || hr > 23 || mn < 0 || mn > 59 || sc < 0 || sc > 59) {
    return false;
  }
  rtc.adjust(DateTime(yr, mo, dy, hr, mn, sc));
  rtcSyncSource = src;
  return true;
}

static void pollSerialCommands() {
  while (Serial.available() > 0) {
    const char ch = (char)Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (serialCmdLen > 0) {
        serialCmdBuf[serialCmdLen] = '\0';
        String cmd(serialCmdBuf);
        cmd.trim();
        serialCmdLen = 0;
        if (cmd.startsWith("SET_TIME:")) {
          int yr = 0, mo = 0, dy = 0, hr = 0, mn = 0, sc = 0;
          if (sscanf(cmd.c_str() + 9, "%d-%d-%dT%d:%d:%d", &yr, &mo, &dy, &hr, &mn, &sc) == 6 &&
              adjustRtcChecked(yr, mo, dy, hr, mn, sc, "serial_sync")) {
            Serial.printf("{\"cmd\":\"SET_TIME\",\"status\":\"ok\",\"time\":\"%04d-%02d-%02dT%02d:%02d:%02d\"}\n",
                          yr, mo, dy, hr, mn, sc);
          } else {
            Serial.println("{\"cmd\":\"SET_TIME\",\"status\":\"error\"}");
          }
        }
      }
    } else if (serialCmdLen < sizeof(serialCmdBuf) - 1) {
      serialCmdBuf[serialCmdLen++] = ch;
    }
  }
}

// --- Setup & Loop ---
void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  dht.begin();

  pinMode(PIN_BTN_ACK,   INPUT_PULLUP);
  pinMode(PIN_BTN_CLEAR, INPUT_PULLUP);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED,   OUTPUT);
  pinMode(PIN_LIGHT_DO,  INPUT);
  pinMode(PIN_IR_DOOR,   INPUT);
  pinMode(PIN_PIEZO,     OUTPUT);
  digitalWrite(PIN_PIEZO, LOW);

  shortBeepUntilMs = millis() + BEEP_SHORT_MS;
  updateIndicatorsAndPiezo(millis());

  // Wi-Fi AP+STA
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.setAutoReconnect(true);

  const IPAddress apIp(192, 168, 8, 1);
  wifiAPOK = WiFi.softAPConfig(apIp, apIp, IPAddress(255, 255, 255, 0)) &&
             WiFi.softAP(AP_SSID, AP_PASS);
  WiFi.begin(STA_SSID, STA_PASS);
  configTime(RTC_WIB_OFFSET_SEC, 0, "id.pool.ntp.org", "pool.ntp.org", "time.google.com");

  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", dashboard);
  });

  server.on("/telemetry", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.sendHeader("Access-Control-Allow-Origin", "*");
    if (telemetryJson[0] == '\0') {
      server.send(503, "application/json", "{\"error\":\"waiting_for_first_sample\"}");
      return;
    }
    server.send(200, "application/json", telemetryJson);
  });

  server.on("/buzzer_test", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.sendHeader("Access-Control-Allow-Origin", "*");
    const String m = server.arg("mode");
    if (m == "dc") {
      activeBuzzerMode = 2;
      activeBuzzerHz   = 0;
    } else if (m == "tone4000") {
      activeBuzzerMode = 1;
      activeBuzzerHz   = 4000;
    } else {
      activeBuzzerMode = 1;
      activeBuzzerHz   = PIEZO_FREQ_HZ;
    }
    shortBeepUntilMs = millis() + BEEP_TEST_MS;
    updateIndicatorsAndPiezo(millis());

    char resp[128];
    snprintf(resp, sizeof(resp), "{\"status\":\"ok\",\"buzzer_mode\":\"%s\",\"buzzer_hz\":%u}",
             buzzerModeLabel(), (unsigned)activeBuzzerHz);
    server.send(200, "application/json", resp);
  });

  server.on("/prediction", HTTP_POST, []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"status\":\"ok\",\"note\":\"on_device_ml_active\"}");
  });

  server.on("/cam_register", HTTP_ANY, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.sendHeader("Access-Control-Allow-Origin", "*");
    String ip = server.arg("ip");
    ip.trim();
    IPAddress parsed;
    if (ip.length() >= 7 && ip.length() <= 15 && parsed.fromString(ip)) {
      snprintf(registeredCamUrl, sizeof(registeredCamUrl), "http://%s", parsed.toString().c_str());
      Serial.printf("{\"cam_registered\":\"%s\"}\n", registeredCamUrl);
      server.send(200, "application/json", "{\"status\":\"ok\"}");
    } else {
      server.send(400, "application/json", "{\"status\":\"error\",\"reason\":\"invalid_ip\"}");
    }
  });

  server.on("/set_time", HTTP_ANY, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.sendHeader("Access-Control-Allow-Origin", "*");
    const int yr = server.arg("y").toInt();
    const int mo = server.arg("mo").toInt();
    const int dy = server.arg("d").toInt();
    const int hr = server.arg("h").toInt();
    const int mn = server.arg("mi").toInt();
    const int sc = server.arg("s").toInt();
    if (adjustRtcChecked(yr, mo, dy, hr, mn, sc, "browser_sync")) {
      char resp[128];
      snprintf(resp, sizeof(resp),
               "{\"status\":\"ok\",\"rtc_sync_source\":\"browser_sync\",\"timestamp\":\"%04d-%02d-%02dT%02d:%02d:%02d\"}",
               yr, mo, dy, hr, mn, sc);
      server.send(200, "application/json", resp);
    } else {
      server.send(400, "application/json", "{\"status\":\"error\",\"reason\":\"invalid_args_or_rtc_not_ready\"}");
    }
  });

  server.begin();

  rtcReady  = i2cPresent(ADDR_RTC) && rtc.begin();
  if (rtcReady) {
    const DateTime bootDt = rtc.now();
    if (rtc.lostPower() || !bootDt.isValid() || bootDt.year() < 2025 || bootDt.year() > 2099) {
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      rtcSyncSource = "compile_fallback";
    } else {
      rtcSyncSource = "rtc_existing";
    }
  }
  displayOK = i2cPresent(ADDR_OLED) && oled.begin(SSD1306_SWITCHCAPVCC, ADDR_OLED, false, false);

  Serial.print("{\"boot\":\"ok\",\"sta_target\":\"");
  Serial.print(STA_SSID);
  Serial.print("\",\"ap_ip\":\"");
  Serial.print(wifiAPOK ? WiFi.softAPIP().toString() : "0.0.0.0");
  Serial.print("\",\"ml_mode\":");
  Serial.print(ML_MODE);
  Serial.print(",\"buzzer_mode\":\"");
  Serial.print(buzzerModeLabel());
  Serial.println("\"}");
}

void loop() {
  const uint32_t now = millis();
  server.handleClient();
  pollSerialCommands();

  // Wi-Fi STA Monitor
  static bool staWasConnected = false;
  const bool staConnected = (WiFi.status() == WL_CONNECTED);
  if (staConnected && !staWasConnected) {
    staWasConnected = true;
    Serial.print("{\"wifi_sta\":\"connected\",\"ssid\":\"");
    Serial.print(STA_SSID);
    Serial.print("\",\"ip\":\"");
    Serial.print(WiFi.localIP());
    Serial.println("\"}");
    if (!mdnsStarted && MDNS.begin("poultry-esp")) {
      MDNS.addService("http", "tcp", 80);
      mdnsStarted = true;
    }
  } else if (!staConnected && staWasConnected) {
    staWasConnected = false;
  }

  if (staConnected && registeredCamUrl[0] == '\0') {
    static uint32_t lastCamMdnsMs = 0;
    if (now - lastCamMdnsMs >= 15000) {
      lastCamMdnsMs = now;
      const IPAddress camIp = MDNS.queryHost("poultry-cam", 250);
      if (camIp != IPAddress(0, 0, 0, 0)) {
        snprintf(registeredCamUrl, sizeof(registeredCamUrl), "http://%s", camIp.toString().c_str());
        Serial.printf("{\"cam_mdns_found\":\"%s\"}\n", registeredCamUrl);
      }
    }
  }

  // IR Door Filter
  const int irNow = digitalRead(PIN_IR_DOOR);
  if (irNow != irRawSample) {
    irRawSample = irNow;
    irLastChangeMs = now;
  }
  if (irFilteredLevel == -1 || (irRawSample != irFilteredLevel && (now - irLastChangeMs >= IR_FILTER_MS))) {
    if (irFilteredLevel != -1 && irRawSample != irFilteredLevel) {
      irTransitions++;
    }
    irFilteredLevel = irRawSample;
    if (irFilteredLevel == LOW)  irSawLow  = true;
    if (irFilteredLevel == HIGH) irSawHigh = true;
  }
  if (irFilteredLevel == LOW) {
    irDetectedInWindow = true;
  }

  // ACK & CLEAR Buttons
  if (btnAck.checkHold(now, 0)) {
    ackActive = true;
    ackActivatedMs = now;
    shortBeepUntilMs = now + BEEP_SHORT_MS;
  }
  if (btnClear.checkHold(now, CLEAR_HOLD_MS)) {
    ackActive = false;
  }
  if (ackActive && (now - ackActivatedMs >= ACK_AUTO_RESET_MS)) {
    ackActive = false;
  }

  updateIndicatorsAndPiezo(now);

  // Telemetry Sampling
  static uint32_t lastSampleMs = 0;
  if (now - lastSampleMs < TELEMETRY_INTERVAL_MS) return;
  lastSampleMs = now;

  // NTP Sync (WIB)
  if (staConnected && !rtcNtpSynced && rtcReady) {
    struct tm tmNow;
    if (getLocalTime(&tmNow, 0)) {
      const int yr = tmNow.tm_year + 1900;
      if (yr >= 2025 && yr <= 2099) {
        const DateTime ntpLocal(yr, tmNow.tm_mon + 1, tmNow.tm_mday, tmNow.tm_hour, tmNow.tm_min, tmNow.tm_sec);
        const DateTime curRtc = rtc.now();
        const long diff = curRtc.isValid() ? labs((long)ntpLocal.unixtime() - (long)curRtc.unixtime()) : 99999L;
        if (rtc.lostPower() || !curRtc.isValid() || diff >= 5L) {
          rtc.adjust(ntpLocal);
          rtcSyncSource = "ntp_wib";
          Serial.printf("{\"rtc_sync\":\"ntp_wib\",\"time\":\"%04d-%02d-%02dT%02d:%02d:%02d\"}\n",
                        yr, tmNow.tm_mon + 1, tmNow.tm_mday, tmNow.tm_hour, tmNow.tm_min, tmNow.tm_sec);
        } else {
          rtcSyncSource = "ntp_verified";
        }
        rtcNtpSynced = true;
      }
    }
  }

  // DHT11
  const float tempC = dht.readTemperature();
  const float humPct = dht.readHumidity();
  const bool dhtValid = isfinite(tempC) && isfinite(humPct);

  // RTC DS3231
  char rtcStamp[24] = "";
  const char* rtcStatus = "not_detected";
  if (rtcReady && i2cPresent(ADDR_RTC)) {
    if (rtc.lostPower()) {
      rtcStatus = "lost_power";
    } else {
      DateTime dt = rtc.now();
      if (dt.isValid() && dt.year() >= 2024 && dt.year() <= 2099) {
        snprintf(rtcStamp, sizeof(rtcStamp), "%04u-%02u-%02uT%02u:%02u:%02u",
                 dt.year(), dt.month(), dt.day(), dt.hour(), dt.minute(), dt.second());
        rtcStatus = "read_ok";
      } else {
        rtcStatus = "invalid";
      }
    }
  }

  // LDR Digital DO
  const int lightRaw = digitalRead(PIN_LIGHT_DO);
  const char* lightCategory = (lightRaw == LOW) ? "Terang" : "Gelap";

  // IR Door
  const bool doorValidated = (irSawLow && irSawHigh);
  const char* doorStatus = !doorValidated
      ? "Belum tervalidasi"
      : (irFilteredLevel == LOW ? "Tertutup" : "Terbuka");

  // MQ-135 (Median 9x + NH3 Estimate)
  int mqRaw = 0;
  uint32_t mqMv = 0;
  readMqMedian9(mqRaw, mqMv);

  const bool adcInRange = (mqRaw > 0 && mqRaw < 4095);
  bool voltageValid = false;
  bool rsValid = false;
  float vPin = 0.0f;
  float vOut = 0.0f;
  float rsOhms = 0.0f;
  float rsRoRatio = 0.0f;

  if (adcInRange) {
    vPin = (float)mqMv / 1000.0f;
    vOut = 2.0f * vPin;
    if (vOut > 0.0f && vOut < MQ_VC_VOLTS) {
      voltageValid = true;
      rsOhms = MQ_RL_EFF_OHMS * ((MQ_VC_VOLTS / vOut) - 1.0f);
      if (isfinite(rsOhms) && rsOhms > 0.0f) {
        rsRoRatio = rsOhms / MQ_RO_OHMS;
        if (isfinite(rsRoRatio) && rsRoRatio > 0.0f) {
          rsValid = true;
        }
      }
    }
  }

  bool ppmValid = false;
  float ppmEstimate = 0.0f;
  char nh3Display[56] = "Estimasi NH3 belum tersedia";
  const char* nh3Status = "BELUM_TERSEDIA";

  if (MQ_CALIBRATED_MODE && adcInRange && rsValid) {
    const float slope = log10f(MQ_RATIO_100PPM / MQ_RATIO_10PPM);
    ppmEstimate = 10.0f * powf(10.0f, log10f(rsRoRatio / MQ_RATIO_10PPM) / slope);
    if (isfinite(ppmEstimate) && ppmEstimate >= 0.0f) {
      ppmValid = true;
      snprintf(nh3Display, sizeof(nh3Display), "%.2f ppm", ppmEstimate);
      if (ppmEstimate < 10.0f)       nh3Status = "NORMAL";
      else if (ppmEstimate <= 25.0f) nh3Status = "WASPADA";
      else if (ppmEstimate <= 50.0f) nh3Status = "BAHAYA";
      else                           nh3Status = "KRITIS";
    }
  }

  if (!adcInRange || (MQ_CALIBRATED_MODE && !rsValid) || (MQ_CALIBRATED_MODE && !ppmValid)) {
    strlcpy(nh3Display, "Data gas tidak tersedia", sizeof(nh3Display));
    nh3Status = "TIDAK_TERSEDIA";
  }

  const char* gasStatus = !adcInRange
      ? "adc_invalid"
      : (!MQ_CALIBRATED_MODE
          ? "raw_uncalibrated"
          : (ppmValid ? "formula_reference_uncalibrated" : "rs_invalid"));

  gasAlarmActive = (ppmValid && ppmEstimate >= 10.0f);
  updateIndicatorsAndPiezo(now);

  // Edge AI Inference
  const char* predLabel  = nullptr;
  const char* predSource = nullptr;
  float predConf         = 0.0f;
  bool predValid         = false;

#if ML_MODE == 1
  if (dhtValid) {
    predLabel = edgePredictClass(
        tempC,
        humPct,
        adcInRange ? (float)mqRaw : 0.0f,
        lightRaw,
        irFilteredLevel,
        &predConf);
    if (predLabel != nullptr) {
      predValid  = true;
      predSource = "edge_model_rf";
    }
  }
#elif ML_MODE == 2
  if (dhtValid && adcInRange &&
      (sizeof(eiFeatures) / sizeof(eiFeatures[0]) == EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE)) {
    eiFeatures[0] = tempC;
    eiFeatures[1] = humPct;
    eiFeatures[2] = (float)mqRaw;
    eiFeatures[3] = (float)irFilteredLevel;

    signal_t featuresSignal;
    featuresSignal.total_length = sizeof(eiFeatures) / sizeof(eiFeatures[0]);
    featuresSignal.get_data = &eiGetFeatureData;

    ei_impulse_result_t eiResult = { 0 };
    if (run_classifier(&featuresSignal, &eiResult, false) == EI_IMPULSE_OK) {
      size_t bestIdx = 0;
      for (size_t i = 1; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        if (eiResult.classification[i].value > eiResult.classification[bestIdx].value) {
          bestIdx = i;
        }
      }
      predLabel = (eiResult.classification[bestIdx].label != nullptr)
          ? eiResult.classification[bestIdx].label
          : ei_classifier_inferencing_categories[bestIdx];
      predConf   = eiResult.classification[bestIdx].value;
      predValid  = (predLabel != nullptr);
      predSource = "edge_impulse_1188022";
    }
  }
#endif

  // JSON Telemetry
  char tsJson[28]       = "null";
  char tempJson[16]     = "null";
  char humJson[16]      = "null";
  char mqJson[12]       = "null";
  char vPinJson[16]     = "null";
  char vOutJson[16]     = "null";
  char rsJson[16]       = "null";
  char ratioJson[16]    = "null";
  char ppmJson[16]      = "null";
  char almJson[8]       = "null";
  char predJson[32]     = "null";
  char predConfJson[16] = "null";
  char predSrcJson[32]  = "null";

  if (rtcStamp[0] != '\0') snprintf(tsJson, sizeof(tsJson), "\"%s\"", rtcStamp);
  if (dhtValid) {
    snprintf(tempJson, sizeof(tempJson), "%.1f", tempC);
    snprintf(humJson,  sizeof(humJson),  "%.1f", humPct);
  }
  if (adcInRange) {
    snprintf(mqJson,   sizeof(mqJson),   "%d", mqRaw);
    snprintf(vPinJson, sizeof(vPinJson), "%.3f", vPin);
    snprintf(vOutJson, sizeof(vOutJson), "%.3f", vOut);
  }
  if (voltageValid && rsValid) {
    snprintf(rsJson,    sizeof(rsJson),    "%.1f", rsOhms);
    snprintf(ratioJson, sizeof(ratioJson), "%.3f", rsRoRatio);
  }
  if (ppmValid) {
    snprintf(ppmJson, sizeof(ppmJson), "%.2f", ppmEstimate);
    strlcpy(almJson, gasAlarmActive ? "true" : "false", sizeof(almJson));
  }
  if (predValid) {
    snprintf(predJson,     sizeof(predJson),     "\"%s\"", predLabel);
    snprintf(predConfJson, sizeof(predConfJson), "%.2f",   predConf);
    snprintf(predSrcJson,  sizeof(predSrcJson),  "\"%s\"", predSource);
  }

  const String apIpStr  = wifiAPOK ? WiFi.softAPIP().toString() : String("0.0.0.0");
  const String staIpStr = staConnected ? WiFi.localIP().toString() : String("");
  char camUrlJson[72] = "null";
  if (registeredCamUrl[0] != '\0') {
    snprintf(camUrlJson, sizeof(camUrlJson), "\"%s\"", registeredCamUrl);
  }
  const uint32_t ackRemSec = (ackActive && (now - ackActivatedMs < ACK_AUTO_RESET_MS))
      ? ((ACK_AUTO_RESET_MS - (now - ackActivatedMs)) / 1000UL)
      : 0UL;

  snprintf(
      telemetryJson, sizeof(telemetryJson),
      "{\"schema_version\":2,\"device\":\"poultry-devkit\",\"uptime_ms\":%lu,"
      "\"sta_ssid\":\"%s\",\"sta_connected\":%s,\"sta_ip\":\"%s\",\"ap_ip\":\"%s\",\"cam_url\":%s,"
      "\"buzzer_mode\":\"%s\",\"buzzer_hz\":%u,"
      "\"rtc_status\":\"%s\",\"rtc_sync_source\":\"%s\",\"timestamp\":%s,\"dht_valid\":%s,\"temp_c\":%s,\"humidity_pct\":%s,"
      "\"light_mode\":\"DO\",\"light_raw\":%d,\"light_category\":\"%s\",\"light_calibrated\":false,"
      "\"mq_raw\":%s,\"mq_filtered\":%s,\"mq_mv\":%lu,\"mq_vpin_v\":%s,\"mq_vout_v\":%s,\"mq_rs_ohm\":%s,\"mq_ratio\":%s,\"gas_status\":\"%s\","
      "\"door_status\":\"%s\",\"ir_level\":%d,\"ir_transitions\":%lu,\"ir_detected_in_window\":%s,"
      "\"ack\":%s,\"ack_remaining_s\":%lu,\"nh3_ppm_estimate\":%s,\"nh3_display\":\"%s\",\"nh3_status\":\"%s\","
      "\"alarm\":%s,\"prediction\":%s,\"confidence\":%s,\"prediction_confidence\":%s,\"prediction_source\":%s,"
      "\"gas_adc_band\":null,\"gas_adc_index\":null}",
      (unsigned long)now,
      STA_SSID, staConnected ? "true" : "false", staIpStr.c_str(), apIpStr.c_str(), camUrlJson,
      buzzerModeLabel(), (unsigned)activeBuzzerHz,
      rtcStatus, rtcSyncSource, tsJson,
      dhtValid ? "true" : "false", tempJson, humJson,
      lightRaw, lightCategory,
      mqJson, mqJson, (unsigned long)mqMv, vPinJson, vOutJson, rsJson, ratioJson, gasStatus,
      doorStatus, irFilteredLevel, (unsigned long)irTransitions, irDetectedInWindow ? "true" : "false",
      ackActive ? "true" : "false", (unsigned long)ackRemSec,
      ppmJson, nh3Display, nh3Status,
      almJson, predJson, predConfJson, predConfJson, predSrcJson);

  Serial.println(telemetryJson);
  irDetectedInWindow = false;

  // OLED Display
  char oledText[180];
  static char prevOled[180] = "";
  char climateLine[28];
  char netLine[24];
  char cekLine[24];
  char envLine[28];
  char gasLine[28];
  char mlLine[28];

  const char* rtcShort = (strcmp(rtcStatus, "read_ok") == 0)
      ? (rtcStamp + 11)
      : (strcmp(rtcStatus, "lost_power") == 0 ? "RTC_LOST" : "NO_RTC");
  if (dhtValid) snprintf(climateLine, sizeof(climateLine), "%.1fC/%.0f%% %s", tempC, humPct, rtcShort);
  else          snprintf(climateLine, sizeof(climateLine), "DHT:- %s", rtcShort);

  if (staConnected) snprintf(netLine, sizeof(netLine), "IP:%s", staIpStr.c_str());
  else              snprintf(netLine, sizeof(netLine), "WiFi:%s ...", STA_SSID);

  if (ackActive) {
    const uint32_t remMin = (ackRemSec + 59UL) / 60UL;
    snprintf(cekLine, sizeof(cekLine), "CEK ALAT:YA (%lum)", (unsigned long)remMin);
  } else {
    strlcpy(cekLine, "CEK ALAT:BELUM", sizeof(cekLine));
  }

  snprintf(envLine, sizeof(envLine), "L:%s IR:%s", lightCategory, doorValidated ? doorStatus : "Unval");

  if (ppmValid)        snprintf(gasLine, sizeof(gasLine), "NH3:%.1fppm %.6s", ppmEstimate, nh3Status);
  else if (adcInRange) snprintf(gasLine, sizeof(gasLine), "MQ:%d Rs invalid", mqRaw);
  else                 strlcpy(gasLine, "Gas: invalid", sizeof(gasLine));

  if (predValid)         snprintf(mlLine, sizeof(mlLine), "ML:%s %.0f%%", predLabel, predConf * 100.0f);
  else if (ML_MODE == 0) strlcpy(mlLine, "ML:BELUM ADA", sizeof(mlLine));
  else                   strlcpy(mlLine, "ML:TUNGGU SENSOR", sizeof(mlLine));

  snprintf(oledText, sizeof(oledText),
           "POULTRY SMARTBOX\n%s\n%s\n%s\n%s\n%s\n%s",
           netLine,
           climateLine,
           cekLine,
           envLine,
           gasLine,
           mlLine);

  if (displayOK && strcmp(oledText, prevOled) != 0) {
    strlcpy(prevOled, oledText, sizeof(prevOled));
    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    oled.print(oledText);
    oled.display();
  }
}
