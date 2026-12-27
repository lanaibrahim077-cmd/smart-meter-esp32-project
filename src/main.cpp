// =====================================================
// SMART METER X6 - ESP32 DEVKIT V1
// ACS712 5A + ZMPT101B (real RMS) + Telegram + Web UI
// =====================================================
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Preferences.h>
#include <math.h>

#include "secrets.h"     // STA_SSID, STA_PASS, WEB_TOKEN
#include "index_html.h"  // MAIN_page

// ---------------- PIN (ESP32 DevKit V1) --------------
const int PIN_ACS712    = 36;  // VP  (ADC1)
const int PIN_ZMPT      = 39;  // VN  (ADC1)
const int PIN_RELAY     = 25;
const int PIN_BUZZER    = 26;  // via BD139
const int PIN_LED_HIJAU = 27;
const int PIN_LED_MERAH = 33;
const int PIN_SDA       = 22;
const int PIN_SCL       = 21;
const int PIN_BUTTON    = 4;   // OPSIONAL (ke GND). Kalau tidak dipasang, aman dibiarkan.

const bool RELAY_ACTIVE_LOW = true;

// ---------------- TELEGRAM / LCD / WEB ---------------
WiFiClientSecure secured_client;
UniversalTelegramBot bot("", secured_client);  // token diisi dari NVS / web
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);
String webSession;
const char* LOGIN_EMAIL = "admin@meter.local";
Preferences prefs;

const char* ap_ssid  = "POWER MONITOR";
const char* ap_pass  = "12345678";
String staSsid, staPass;
unsigned long lastWiFiRetry = 0;

// ---------------- KONFIGURASI SENSOR -----------------
// Divider: (4k7+4k7) atas, (4k7+4k7) bawah -> rasio 0.5
const float DIVIDER_RATIO   = 0.5f;
const float ACS_V_PER_A     = 0.185f;          // ACS712 5A = 185 mV/A
const uint32_t WINDOW_US    = 100000;          // 100 ms = 5 siklus 50 Hz (kelipatan bulat)
const int   OVERSAMPLE      = 2;               // rata-rata N pembacaan per sampel
const float I_DEADZONE_A    = 0.11f;
const float V_DEADZONE_V    = 30.0f;
const bool  USE_REAL_POWER  = false;           // false: P = Vrms*Irms | true: P = mean(v*i)

// Faktor kalibrasi (disimpan di flash lewat perintah Serial)
float voltScale    = 0.6f;                                          // Volt AC per mV(ADC) RMS (tebakan awal, wajib kalibrasi: "cv")
float currentScale = 1.0f / (DIVIDER_RATIO * ACS_V_PER_A * 1000.0f); // Ampere per mV(ADC) RMS
float noiseI_mV    = 0.0f;                                          // noise floor ADC arus (perintah "zero")

// ---------------- ENERGI -----------------------------
float  energyLimitKWh = 0.500f;
const float TARIF_PLN = 1444.0f;

// ---------------- GLOBAL -----------------------------
float voltageV = 0, current = 0, powerW = 0, pf = 0;
double energy = 0.0;
bool relayTripped = false;
bool debugRaw = false;
String tgToken = "", tgChatId = "";   // diisi lewat web, disimpan di NVS

unsigned long previousMillisBlink = 0, previousMillisLcd = 0;
unsigned long lastEnergyCalc = 0, lastSensorUpdate = 0, lastButtonTime = 0;
unsigned long tripStart = 0, buzzerPulseUntil = 0;
const unsigned long intervalBlink = 350;
const unsigned long SENSOR_INTERVAL = 500;
const unsigned long debounceDelay = 50;
const unsigned long doubleClickWindow = 350;
const unsigned long ALARM_MAX_MS = 60000;

unsigned long firstClickTime = 0;
int  clickCount = 0;
bool lcdInfoActive = false;
unsigned long lcdInfoStart = 0;
const unsigned long lcdInfoDuration = 2000;
bool ledMerahState = LOW, buttonLastReading = HIGH, buttonStableState = HIGH;

// =====================================================
void setRelay(bool active) {
  if (RELAY_ACTIVE_LOW) digitalWrite(PIN_RELAY, active ? LOW : HIGH);
  else                  digitalWrite(PIN_RELAY, active ? HIGH : LOW);
}

void beep(unsigned long ms) { buzzerPulseUntil = millis() + ms; }

void updateBuzzer(unsigned long now) {
  bool on = now < buzzerPulseUntil;
  if (relayTripped && now - tripStart < ALARM_MAX_MS) on = on || ((now - tripStart) % 1000 < 120);
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
}

// =====================================================
// PENGUKURAN RMS
// =====================================================
struct Meas {
  float vMv = 0, iMv = 0;      // RMS mentah di pin ADC (mV), DC sudah dibuang
  float vRms = 0, iRms = 0;    // sudah dikalibrasi
  float pReal = 0, pApp = 0, pf = 0;
};

float readMv(int pin) {
  uint32_t s = 0;
  for (int i = 0; i < OVERSAMPLE; i++) s += analogReadMilliVolts(pin);
  return (float)s / OVERSAMPLE;
}

Meas measureWindow() {
  static float midI = 1250.0f, midV = 1250.0f;  // estimasi titik tengah, di-update tiap window
  double sI = 0, sV = 0, sII = 0, sVV = 0, sIV = 0;
  uint32_t n = 0;

  uint32_t t0 = micros();
  while (micros() - t0 < WINDOW_US) {
    float di = readMv(PIN_ACS712) - midI;
    float dv = readMv(PIN_ZMPT) - midV;
    sI += di; sV += dv;
    sII += (double)di * di; sVV += (double)dv * dv; sIV += (double)di * dv;
    n++;
  }

  Meas m;
  if (n == 0) return m;

  double mI = sI / n, mV = sV / n;
  double varI = sII / n - mI * mI;
  double varV = sVV / n - mV * mV;
  double cov  = sIV / n - mI * mV;
  midI += (float)mI;
  midV += (float)mV;

  m.iMv = sqrtf(varI > 0 ? (float)varI : 0);
  m.vMv = sqrtf(varV > 0 ? (float)varV : 0);

  float iClean = sqrtf(fmaxf(m.iMv * m.iMv - noiseI_mV * noiseI_mV, 0.0f));
  m.iRms = iClean * currentScale;
  m.vRms = m.vMv * voltScale;
  if (m.iRms < I_DEADZONE_A) m.iRms = 0;
  if (m.vRms < V_DEADZONE_V) m.vRms = 0;

  m.pApp  = m.vRms * m.iRms;
  m.pReal = fabsf((float)cov) * voltScale * currentScale;
  if (m.pReal > m.pApp) m.pReal = m.pApp;
  if (m.iRms == 0) m.pReal = 0;
  m.pf = (m.pApp > 1.0f) ? m.pReal / m.pApp : 0;
  return m;
}

// rata-rata beberapa window untuk kalibrasi (nilai mentah)
Meas avgMeasure(int windows = 5) {
  Meas a;
  for (int i = 0; i < windows; i++) {
    Meas m = measureWindow();
    a.vMv += m.vMv; a.iMv += m.iMv;
  }
  a.vMv /= windows; a.iMv /= windows;
  return a;
}

void loadCalibration() {
  prefs.begin("meter", false);
  voltScale    = prefs.getFloat("vs", voltScale);
  currentScale = prefs.getFloat("is", currentScale);
  noiseI_mV    = prefs.getFloat("nz", noiseI_mV);
  tgToken      = prefs.getString("tgt", "");
  tgChatId     = prefs.getString("tgc", "");
  staSsid = prefs.getString("wifiSsid", STA_SSID);
  staPass = prefs.getString("wifiPass", STA_PASS);
}

void printCal() {
  Serial.printf("voltScale=%.5f  currentScale=%.6f  noiseI=%.2f mV\n", voltScale, currentScale, noiseI_mV);
}

void handleSerial() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (!line.length()) return;

  String cmd = line, arg = "";
  int sp = line.indexOf(' ');
  if (sp > 0) { cmd = line.substring(0, sp); arg = line.substring(sp + 1); }
  cmd.toLowerCase();

  if (cmd == "zero") {
    Serial.println("Ukur noise floor arus... PASTIKAN TIDAK ADA BEBAN.");
    Meas a = avgMeasure(8);
    noiseI_mV = a.iMv;
    prefs.putFloat("nz", noiseI_mV);
    Serial.printf("OK noiseI = %.2f mV\n", noiseI_mV);
  } else if (cmd == "cv") {
    float real = arg.toFloat();
    Meas a = avgMeasure(5);
    if (real < 50 || a.vMv < 5) { Serial.println("GAGAL: isi tegangan multimeter (cth: cv 221.5) & pastikan ZMPT terhubung."); return; }
    voltScale = real / a.vMv;
    prefs.putFloat("vs", voltScale);
    Serial.printf("OK voltScale = %.5f (raw %.1f mV -> %.1f V)\n", voltScale, a.vMv, real);
  } else if (cmd == "ci") {
    float real = arg.toFloat();
    Meas a = avgMeasure(5);
    float clean = sqrtf(fmaxf(a.iMv * a.iMv - noiseI_mV * noiseI_mV, 0.0f));
    if (real <= 0 || clean < 5) { Serial.println("GAGAL: pasang beban, isi arus pembanding (cth: ci 0.45). Jalankan 'zero' dulu tanpa beban."); return; }
    currentScale = real / clean;
    prefs.putFloat("is", currentScale);
    Serial.printf("OK currentScale = %.6f (raw %.1f mV -> %.3f A)\n", currentScale, clean, real);
  } else if (cmd == "raw") {
    debugRaw = !debugRaw;
    Serial.println(debugRaw ? "Debug ON" : "Debug OFF");
  } else if (cmd == "show") {
    printCal();
  } else if (cmd == "factory") {
    prefs.remove("vs"); prefs.remove("is"); prefs.remove("nz");
    Serial.println("Kalibrasi dihapus. Restart ESP32.");
  } else {
    Serial.println("Perintah: zero | cv <V> | ci <A> | raw | show | factory");
  }
}

// =====================================================
// WIFI
// =====================================================
void startWiFiDual() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP_STA);

  WiFi.softAPConfig(
    IPAddress(192, 168, 4, 1),
    IPAddress(192, 168, 4, 1),
    IPAddress(255, 255, 255, 0)
  );

  bool ok = WiFi.softAP(ap_ssid, ap_pass);

  Serial.println("\n=== SMART METER X6 (ESP32) ===");

  if (ok) {
    Serial.print("AP: ");
    Serial.print(ap_ssid);
    Serial.print(" IP: ");
    Serial.println(WiFi.softAPIP());
  }

  WiFi.begin(staSsid.c_str(), staPass.c_str());

  Serial.printf(
    "Menghubungkan ke hotspot (%s)...\n",
    staSsid.c_str()
  );
}

// =====================================================
// LCD
// =====================================================
void showStartup() {
  lcd.clear(); lcd.setCursor(1, 0); lcd.print("POWER MONITOR"); delay(2000);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print("AP: SmartMeterX6");
  lcd.setCursor(0, 1); lcd.print("PW: 12345678    "); delay(3000);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print(" > WEB SERVER < ");
  lcd.setCursor(0, 1); lcd.print("  192.168.4.1   "); delay(2500);

  lcd.clear(); lcd.setCursor(2, 0); lcd.print("INITIALIZING");
  for (int i = 0; i < 16; i++) { lcd.setCursor(i, 1); lcd.print((char)255); delay(60); }
  delay(500);

  lcd.clear(); lcd.setCursor(2, 0); lcd.print("SYSTEM READY");
  lcd.setCursor(5, 1); lcd.print("ENJOY !     "); delay(1500);
  lcd.clear();
}

void showLCDInfo() {
  lcdInfoActive = true;
  lcdInfoStart = millis();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Limit:"); lcd.print(energyLimitKWh, 3); lcd.print("kWh");

  float biaya = energyLimitKWh * TARIF_PLN;
  lcd.setCursor(0, 1);
  lcd.print("Biaya:Rp");
  if (biaya >= 1000000)    { lcd.print(biaya / 1000000.0, 2); lcd.print("jt"); }
  else if (biaya >= 1000)  { lcd.print(biaya / 1000.0, 1);    lcd.print("rb"); }
  else                     { lcd.print((int)biaya); }
}

void updateLCDInfo() {
  if (lcdInfoActive && millis() - lcdInfoStart >= lcdInfoDuration) {
    lcdInfoActive = false;
    lcd.clear();
    previousMillisLcd = 0;
  }
}

// =====================================================
// RESET / WEB
// =====================================================
bool resetSystemIfAllowed() {
  if (!relayTripped) { Serial.println("RESET DITOLAK: SISTEM BELUM TRIP"); return false; }
  if (energy >= energyLimitKWh) { Serial.println("RESET DITOLAK: LIMIT BELUM DITAMBAH"); return false; }

  relayTripped = false;
  setRelay(true);
  digitalWrite(PIN_LED_HIJAU, HIGH);
  digitalWrite(PIN_LED_MERAH, LOW);
  ledMerahState = LOW;
  previousMillisLcd = 0;
  beep(200);
  Serial.println("RESET TRIP BERHASIL");
  return true;
}

bool isLoggedIn() {
  String cookie = server.header("Cookie");
  String key = "PMSESSION=";
  int pos = cookie.indexOf(key);
  if (pos < 0 || !webSession.length()) return false;
  int start = pos + key.length(), end = cookie.indexOf(';', start);
  String value = end < 0 ? cookie.substring(start) : cookie.substring(start, end);
  value.trim();
  return value == webSession;
}
bool requireLogin() {
  if (isLoggedIn()) return true;
  server.send(401, "text/plain", "Silakan login kembali.");
  return false;
}
void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html", isLoggedIn() ? MAIN_page : LOGIN_page);
}
void handleLogin() {
  if (server.arg("email") != LOGIN_EMAIL || server.arg("pass") != WEB_TOKEN) {
    server.send(401, "text/plain", "Email atau password salah."); return;
  }
  server.sendHeader("Set-Cookie", "PMSESSION=" + webSession + "; Path=/; HttpOnly; SameSite=Strict");
  server.send(200, "text/plain", "Login berhasil.");
}
void handleLogout() {
  server.sendHeader("Set-Cookie", "PMSESSION=; Path=/; Max-Age=0; HttpOnly; SameSite=Strict");
  server.send(200, "text/plain", "Logout berhasil.");
}

void handleData() {
  if (!requireLogin()) return;
  String json = "{";
  json += "\"current\":" + String(current, 2) + ",";
  json += "\"voltage\":" + String(voltageV, 1) + ",";
  json += "\"power\":"   + String(powerW, 1) + ",";
  json += "\"pf\":"      + String(pf, 2) + ",";
  json += "\"energy\":"  + String((float)energy, 4) + ",";
  json += "\"limit\":"   + String(energyLimitKWh, 3) + ",";
  json += "\"tripped\":" + String(relayTripped ? "true" : "false");
  json += "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void handleAddLimit() {
  if (!requireLogin()) return;
  if (!server.hasArg("add")) { server.send(400, "text/plain", "Parameter tidak valid"); return; }

  float tambahan = server.arg("add").toFloat();
  if (tambahan <= 0) { server.send(400, "text/plain", "Parameter tidak valid"); return; }

  energyLimitKWh += tambahan;
  server.send(200, "text/plain", "Limit ditambah " + String(tambahan, 3) + " kWh. Total: " + String(energyLimitKWh, 3) + " kWh");
  Serial.println("Limit energi ditambah via Web: " + String(tambahan, 3) + " kWh");
}

void handleReset() {
  if (!requireLogin()) return;
  if (!relayTripped) { server.send(409, "text/plain", "SISTEM BELUM TRIP"); return; }
  if (energy >= energyLimitKWh) { server.send(403, "text/plain", "RESET DITOLAK! TAMBAH LIMIT ENERGI TERLEBIH DAHULU."); return; }
  if (resetSystemIfAllowed()) server.send(200, "text/plain", "RESET OK - SISTEM NORMAL");
  else                        server.send(403, "text/plain", "RESET DITOLAK");
}

// =====================================================
// TELEGRAM CONFIG VIA WEB
// =====================================================
String maskToken(const String& t) {
  if (t.length() == 0) return "";
  if (t.length() < 8) return "****";
  return "****" + t.substring(t.length() - 4);
}

bool checkAdmin() { return requireLogin(); }

// WiFi STA configuration (AP tetap aktif)
// WiFi STA configuration (AP tetap aktif)
void handleWiFiInfo() {
  if (!checkAdmin()) return;

  bool connected = WiFi.status() == WL_CONNECTED;
  String name = staSsid;
  String escaped;

  for (unsigned int i = 0; i < name.length(); ++i) {
    char c = name[i];

    if (c == '"' || c == '\\') {
      escaped += '\\';
      escaped += c;
    } else if ((unsigned char)c >= 32) {
      escaped += c;
    }
  }

  String j = "{\"connected\":";
  j += connected ? "true" : "false";
  j += ",\"ssid\":\"";
  j += escaped;
  j += "\",\"ip\":\"";

  if (connected) {
    j += WiFi.localIP().toString();
  }

  j += "\"}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

void handleWiFiSave() {
  if (!checkAdmin()) return;
  if (!server.hasArg("ssid") || !server.hasArg("pass")) {
    server.send(400, "text/plain", "SSID dan password wajib dikirim."); return;
  }
  String ssid = server.arg("ssid"), pass = server.arg("pass");
  if (!ssid.length() || ssid.length() > 32 || pass.length() > 64) {
    server.send(400, "text/plain", "Panjang SSID/password tidak valid."); return;
  }
  staSsid = ssid; staPass = pass;
  prefs.putString("wifiSsid", staSsid);
  prefs.putString("wifiPass", staPass);
  server.send(200, "text/plain", "WiFi tersimpan. Mencoba koneksi.");
  WiFi.disconnect(false, false);
  WiFi.begin(staSsid.c_str(), staPass.c_str());
  lastWiFiRetry = millis();
}

void handleTelegramInfo() {
  if (!requireLogin()) return;
  String j = "{\"configured\":";
  j += (tgToken.length() && tgChatId.length()) ? "true" : "false";
  j += ",\"tokenHint\":\"" + maskToken(tgToken) + "\"}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

void handleTelegramSave() {
  if (!checkAdmin()) return;
  String nt = server.arg("bot");  nt.trim();
  String nc = server.arg("chat"); nc.trim();

  if (nt.length()) {
    if (nt.length() < 30 || nt.indexOf(':') < 0) { server.send(400, "text/plain", "Format token bot tidak valid."); return; }
    tgToken = nt;
    prefs.putString("tgt", tgToken);
    bot.updateToken(tgToken);
  }
  if (nc.length()) {
    tgChatId = nc;
    prefs.putString("tgc", tgChatId);
  }
  server.send(200, "text/plain", "Tersimpan. Klik KIRIM TES untuk verifikasi.");
}

void handleTelegramTest() {
  if (!checkAdmin()) return;
  if (!tgToken.length() || !tgChatId.length()) { server.send(409, "text/plain", "Token bot / Chat ID belum diisi."); return; }
  if (WiFi.status() != WL_CONNECTED) { server.send(503, "text/plain", "ESP32 belum terhubung ke internet (WiFi STA)."); return; }
  bool ok = bot.sendMessage(tgChatId, "[POWER MONITOR] Tes notifikasi Telegram berhasil.", "");
  server.send(ok ? 200 : 502, "text/plain", ok ? "Pesan tes terkirim." : "Gagal kirim. Cek token bot & chat ID.");
}

void handleTelegramDetect() {
  if (!checkAdmin()) return;
  if (!tgToken.length()) { server.send(400, "text/plain", "Simpan token bot dulu."); return; }
  if (WiFi.status() != WL_CONNECTED) { server.send(503, "text/plain", "ESP32 belum terhubung ke internet (WiFi STA)."); return; }
  int n = bot.getUpdates(bot.last_message_received + 1);
  if (n <= 0) { server.send(404, "text/plain", "Belum ada pesan. Kirim /start ke bot kamu, lalu coba lagi."); return; }
  tgChatId = bot.messages[n - 1].chat_id;
  prefs.putString("tgc", tgChatId);
  server.send(200, "text/plain", "Chat ID terdeteksi & disimpan: " + tgChatId);
}

// =====================================================
// SETUP
// =====================================================
void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  digitalWrite(PIN_BUZZER, LOW);
  setRelay(true);
  digitalWrite(PIN_LED_HIJAU, HIGH);
  digitalWrite(PIN_LED_MERAH, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(PIN_ACS712, ADC_11db);
  analogSetPinAttenuation(PIN_ZMPT, ADC_11db);

  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();

  loadCalibration();
  bot.updateToken(tgToken);
  printCal();
  Serial.println("Perintah kalibrasi: zero | cv <V> | ci <A> | raw | show | factory");

  secured_client.setInsecure();
  startWiFiDual();
  webSession = String((uint32_t)esp_random(), HEX) + String((uint32_t)esp_random(), HEX);
  const char* headers[] = {"Cookie"};
  server.collectHeaders(headers, 1);
  server.on("/login", HTTP_POST, handleLogin);
  server.on("/logout", HTTP_POST, handleLogout);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.on("/addlimit", HTTP_POST, handleAddLimit);
  server.on("/reset", HTTP_POST, handleReset);
  server.on("/wifi", HTTP_GET, handleWiFiInfo);
  server.on("/wifi", HTTP_POST, handleWiFiSave);
  server.on("/telegram", HTTP_GET, handleTelegramInfo);
  server.on("/telegram", HTTP_POST, handleTelegramSave);
  server.on("/telegramtest", HTTP_POST, handleTelegramTest);
  server.on("/telegramdetect", HTTP_POST, handleTelegramDetect);
  server.begin();

  showStartup();

  unsigned long now = millis();
  lastEnergyCalc = lastSensorUpdate = previousMillisBlink = lastButtonTime = now;
  previousMillisLcd = 0;
  beep(100);
}

// =====================================================
// LOOP
// =====================================================
void loop() {
  server.handleClient();
  if (staSsid.length() && WiFi.status() != WL_CONNECTED &&
      millis() - lastWiFiRetry >= 30000UL) {
    lastWiFiRetry = millis();
    WiFi.reconnect();
  }
  handleSerial();
  unsigned long now = millis();

  // ---------- PEMBACAAN RMS (V, I, P) ----------
  if (now - lastSensorUpdate >= SENSOR_INTERVAL) {
    lastSensorUpdate = now;
    Meas m = measureWindow();

    voltageV = m.vRms;
    if (relayTripped) {
      current = 0; powerW = 0; pf = 0;
    } else {
      current = m.iRms;
      powerW  = USE_REAL_POWER ? m.pReal : m.pApp;
      pf      = m.pf;
    }

    if (debugRaw) {
      Serial.printf("rawV=%.1fmV rawI=%.1fmV | V=%.1f I=%.3f Papp=%.1f Preal=%.1f PF=%.2f\n",
                    m.vMv, m.iMv, m.vRms, m.iRms, m.pApp, m.pReal, m.pf);
    }
  }

  // ---------- ENERGI (kWh) ----------
  unsigned long elapsed = now - lastEnergyCalc;
  if (elapsed >= 1000) {
    if (!relayTripped) energy += (double)powerW * (double)elapsed / 3600000000.0;
    lastEnergyCalc = now;
  }

  // ---------- INSTANT TRIP ----------
  if (!relayTripped && energy >= energyLimitKWh) {
    relayTripped = true;
    tripStart = now;
    setRelay(false);
    current = 0; powerW = 0; pf = 0;

    digitalWrite(PIN_LED_HIJAU, LOW);
    digitalWrite(PIN_LED_MERAH, LOW);
    previousMillisBlink = now;
    previousMillisLcd = 0;
    Serial.println("ENERGY LIMIT! RELAY TRIPPED INSTANT.");

    if (WiFi.status() == WL_CONNECTED && tgToken.length() && tgChatId.length()) {
      float biayaTrip = energy * TARIF_PLN;

      String pesan = "[POWER MONITOR] ENERGY LIMIT TRIP\n\n";
      pesan += "Batas kuota energi telah tercapai!\n\n";
      pesan += "DETAIL PENGGUNAAN:\n";
      pesan += "- Total Energi : " + String((float)energy, 3) + " kWh\n";
      pesan += "- Estimasi Biaya : Rp " + String((int)biayaTrip) + "\n";
      pesan += "- Status Relay : TRIPPED (OFF)\n\n";
      pesan += "TINDAKAN DIPERLUKAN:\n";
      pesan += "1. Periksa perangkat beban yang aktif.\n";
      pesan += "2. Tambah limit energi sebelum reset.\n";

      bot.sendMessage(tgChatId, pesan, "");
    }
  }

  // ---------- LED ----------
  if (relayTripped) {
    if (now - previousMillisBlink >= intervalBlink) {
      previousMillisBlink = now;
      ledMerahState = !ledMerahState;
      digitalWrite(PIN_LED_MERAH, ledMerahState);
    }
  } else {
    digitalWrite(PIN_LED_HIJAU, HIGH);
    digitalWrite(PIN_LED_MERAH, LOW);
    ledMerahState = LOW;
  }

  updateBuzzer(now);

  // ---------- TOMBOL FISIK (opsional) ----------
  bool buttonReading = digitalRead(PIN_BUTTON);
  if (buttonReading != buttonLastReading) {
    lastButtonTime = now;
    buttonLastReading = buttonReading;
  }
  if (now - lastButtonTime >= debounceDelay && buttonReading != buttonStableState) {
    buttonStableState = buttonReading;
    if (buttonStableState == LOW) {
      if (clickCount == 0) {
        clickCount = 1;
        firstClickTime = now;
      } else if (clickCount == 1 && now - firstClickTime <= doubleClickWindow) {
        clickCount = 0;
        showLCDInfo();
        Serial.println("DOUBLE CLICK: LCD INFO");
      }
    }
  }
  if (clickCount == 1 && now - firstClickTime > doubleClickWindow) {
    clickCount = 0;
    if (relayTripped) {
      if (resetSystemIfAllowed()) Serial.println("RESET MELALUI TOMBOL FISIK BERHASIL");
      else                        Serial.println("RESET FISIK DITOLAK: TAMBAH LIMIT DULU");
    }
  }

  // ---------- LCD ----------
  updateLCDInfo();
  if (!lcdInfoActive && now - previousMillisLcd >= 1000) {
    previousMillisLcd = now;
    if (relayTripped) {
      lcd.setCursor(0, 0); lcd.print("!! ENERGY LIMIT ");
      lcd.setCursor(0, 1); lcd.print("E:"); lcd.print((float)energy, 3); lcd.print(" TRIPPED   ");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("V:"); lcd.print(voltageV, 1); lcd.print("  I:"); lcd.print(current, 2); lcd.print("  ");
      lcd.setCursor(0, 1); lcd.print("P:"); lcd.print((int)powerW); lcd.print("      ");
      lcd.setCursor(9, 1); lcd.print("E:"); lcd.print((float)energy, 3);
    }
  }

  yield();
}
