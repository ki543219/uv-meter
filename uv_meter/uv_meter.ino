// =============================================================
//  uv_meter.ino - 들고 다니는 UV 측정기 (XIAO ESP32S3 + GUVA-S12SD)
//
//  파일 구성:
//    uv_meter.ino  동작 코드 (센서 읽기, 와이파이, 웹서버)   ← 이 파일
//    config.h      설정 (와이파이 이름/비밀번호, 핀, 시간)
//    page.h        폰에 보여줄 웹페이지 (자동 생성 - web/index.html을 고친 뒤
//                  tools/build_page.ps1 실행)
//
//  역할 나누기:
//    XIAO   센서 전압(mV)을 재서 /data로 알려주고, 영점을 저장해요.
//    웹페이지 UV 지수 계산, 해 높이 보정, 날씨, 지도, 기록을 맡아요.
//
//  동작:
//    1) 켜지면 아이폰 핫스팟 또는 집 와이파이에 연결
//    2) 사파리에서 http://uv-meter.local 로 접속
//    3) 20초 안에 못 찾으면 비상용 "UV-Meter" 와이파이를 직접 만듦
//       (http://192.168.4.1) - 핫스팟 찾기는 뒤에서 계속함
// =============================================================

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>

#include "config.h"
#include "page.h"

WebServer   server(80);       // 웹서버 (80번 포트)
Preferences prefs;            // 전원이 꺼져도 남는 저장공간 (영점 저장)

float zeroMV = 0;             // 영점: 빛이 없을 때 나오는 전압 (빼 줌)
float lastRaw = 0;            // 마지막 측정 전압 - 센서가 준 그대로 (mV)
float lastMV = 0;             // 마지막 측정 전압 - 영점을 뺀 값 (mV)
int   lastUV = 0;             // 마지막 UV 지수 (시리얼 확인용, 원본 기준)
bool  apOn   = false;         // 비상용 AP 모드가 켜져 있는지


// ---------- 센서 ----------

// 전압(mV) → UV 지수(0~11), GUVA-S12SD 근사표
int toUVIndex(float mV) {
  const int table[] = {50, 227, 318, 408, 503, 606, 696, 795, 881, 976, 1079, 1170};
  for (int i = 0; i < 12; i++) if (mV < table[i]) return i;
  return 11;
}

// 32번 읽어서 평균 전압(mV) 구하기 - 노이즈 줄이기
float lastSpread = 0;         // 한 번 읽을 때 32번 값 중 최대-최소 (접촉 확인용, mV)

float readUV() {
  long sum = 0;
  int lo = 99999, hi = 0;
  for (int i = 0; i < 32; i++) {
    int v = analogReadMilliVolts(UV_PIN);
    sum += v;
    if (v < lo) lo = v;
    if (v > hi) hi = v;
    delay(2);
  }
  // 선이 헐거우면 0.06초 사이에도 값이 크게 튀어요
  lastSpread = hi - lo;
  return sum / 32.0;
}

// 선 접촉 확인: 최근 10번 중 3번 넘게 값이 튀면 '불안정'
//   튐 = 한 번 읽는 동안 흔들림이 150mV 넘음, 또는 1초 전보다 300mV 넘게 바뀜
uint16_t shakeBits = 0;       // 최근 10번의 튐 기록 (1 = 튐)
bool     loose     = false;   // 지금 접촉이 불안정한지

void checkContact(float raw, float prevRaw) {
  bool shake = lastSpread > 150 || fabs(raw - prevRaw) > 300;
  shakeBits = ((shakeBits << 1) | (shake ? 1 : 0)) & 0x3FF;
  loose = __builtin_popcount(shakeBits) >= 3;
}


// ---------- 상태 LED ----------
// 보드의 작은 주황색 LED로 상태를 알려줘요 (화면이 안 열릴 때 원인 찾기용)
//   꺼짐            전원 없음
//   계속 켜짐        와이파이 찾는 중 (켜진 직후 약 20초)
//   1초 간격 깜빡    비상용 와이파이 "UV-Meter" 모드
//   2초마다 한 번 반짝  정상 연결
//   2초마다 두 번 반짝  연결은 정상, 센서 선 접촉 불안정
const int LED = LED_BUILTIN;  // XIAO ESP32S3: 21번, LOW일 때 켜짐
void led(bool on) { digitalWrite(LED, on ? LOW : HIGH); }

void updateLED() {
  unsigned long t = millis();
  if (WiFi.status() == WL_CONNECTED) {
    unsigned long p = t % 2000;                     // 2초 주기
    bool on = p < 80 || (loose && p >= 250 && p < 330);
    led(on);
  } else if (apOn) {
    led((t / 1000) % 2 == 0);
  } else {
    led(true);
  }
}


// ---------- 웹서버 ----------

// "/" 접속 → 디자인 페이지 (page.h, 압축된 채로 보내면 폰이 풀어요)
void handleRoot() {
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", (const char*)PAGE_GZ, PAGE_GZ_LEN);
}

// "/data" 접속 → 측정값만 JSON으로 (페이지가 1초마다 가져감)
//   mv: 영점을 뺀 전압, raw: 센서가 준 그대로, zero: 저장된 영점, uv: 원본 UV 지수
//   sp: 값 흔들림(mV), loose: 접촉 불안정(1/0)
//   up: 켜진 뒤 지난 시간(초) - 끊겼다 돌아왔을 때 '전원이 꺼졌었는지' 구분용
//   net: 연결된 곳(hotspot/home/ap), rssi: 와이파이 신호 세기(dBm)
void handleData() {
  const char* net = "ap";
  int rssi = 0;
  if (WiFi.status() == WL_CONNECTED) {
    net  = WiFi.SSID() == HOTSPOT_SSID ? "hotspot" : "home";
    rssi = WiFi.RSSI();
  }
  char buf[200];
  snprintf(buf, sizeof(buf),
           "{\"uv\":%d,\"mv\":%.0f,\"raw\":%.0f,\"zero\":%.0f,\"sp\":%.0f,\"loose\":%d,"
           "\"up\":%lu,\"net\":\"%s\",\"rssi\":%d}",
           lastUV, lastMV, lastRaw, zeroMV, lastSpread, loose ? 1 : 0,
           millis() / 1000, net, rssi);
  server.send(200, "application/json", buf);
}

// "/zero" 접속 (POST) → 지금 값을 영점으로 저장, "?reset=1"이면 영점 지우기
//   센서를 손가락으로 가린 상태에서 눌러야 해요.
void handleZero() {
  if (server.hasArg("reset")) {
    zeroMV = 0;
  } else {
    float sum = 0;
    for (int i = 0; i < 5; i++) sum += readUV();   // 약 0.3초 동안 평균
    float z = sum / 5;
    if (z > ZERO_MAX_MV) {                          // 빛을 받고 있으면 거절
      server.send(400, "application/json",
                  "{\"ok\":false,\"msg\":\"센서에 빛이 들어오고 있어요. 손가락으로 꼭 가리고 다시 눌러 주세요.\"}");
      return;
    }
    zeroMV = z;
  }
  prefs.putFloat("zero", zeroMV);
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"ok\":true,\"msg\":\"영점을 %.0f mV로 맞췄어요.\"}", zeroMV);
  server.send(200, "application/json", buf);
}


// ---------- 와이파이 ----------

const IPAddress fixedIP(FIXED_IP), homeGW(HOME_GATEWAY), mask(255, 255, 255, 0);

// 집 와이파이 연결 시도 (주소는 항상 192.168.0.200으로 고정)
// 집 공유기의 고유 주소(BSSID): 집 와이파이 이름은 흔한 기본 이름이라 이웃 공유기와 헷갈려요.
//   한 번 붙으면 기억해 두고(전원이 꺼져도 남아요), 밖에서는 이 주소가 보일 때만 "집에 왔다"고 판단해요.
uint8_t homeBSSID[6]; bool haveBSSID = false;

// 집 와이파이에 붙는 데 걸린 시간 기록 (최근 20번, 전원이 꺼져도 남아요)
//   → 며칠 써 본 뒤 WIFI_BOOT_WAIT_MS(지금 8초)를 줄일지 판단하는 데 써요
#define CT_N 20
uint16_t ctimes[CT_N]; uint8_t ctCount = 0, ctNext = 0;   // 단위: 10ms
void recordConnect(unsigned long ms) {
  ctimes[ctNext] = (uint16_t)min(ms / 10, 65535UL);
  ctNext = (ctNext + 1) % CT_N; if (ctCount < CT_N) ctCount++;
  prefs.putBytes("ct", ctimes, sizeof(ctimes));
  prefs.putUChar("ctn", ctCount); prefs.putUChar("ctx", ctNext);
  Serial.printf("집 와이파이 연결: %.1f초\n", ms / 1000.0);
}
void loadConnectLog() {
  if (prefs.getBytes("ct", ctimes, sizeof(ctimes)) != sizeof(ctimes)) return;
  ctCount = prefs.getUChar("ctn", 0); ctNext = prefs.getUChar("ctx", 0);
}
// /stats: {"ct":[최근 것부터, 초], "wait":켤 때 기다리는 최대 초}
void handleStats() {
  String s = "{\"ct\":[";
  for (int i = 0; i < ctCount; i++) {
    int k = (ctNext - 1 - i + CT_N) % CT_N;
    if (i) s += ',';
    s += String(ctimes[k] / 100.0, 2);
  }
  s += "],\"wait\":" + String(WIFI_BOOT_WAIT_MS / 1000.0, 1) + "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", s);
}
bool connectHome(unsigned long waitMs) {
  WiFi.config(fixedIP, homeGW, mask, homeGW, IPAddress(8, 8, 8, 8));
  if (haveBSSID) WiFi.begin(HOME_SSID, HOME_PASS, 0, homeBSSID);   // 우리 집 공유기에만 붙기
  else           WiFi.begin(HOME_SSID, HOME_PASS);
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < waitMs) { delay(100); updateLED(); }
  if (WiFi.status() != WL_CONNECTED) return false;
  recordConnect(millis() - t);
  if (!haveBSSID || memcmp(homeBSSID, WiFi.BSSID(), 6)) {          // 처음 붙었으면 기억하기
    memcpy(homeBSSID, WiFi.BSSID(), 6); haveBSSID = true;
    prefs.putBytes("bssid", homeBSSID, 6);
  }
  return true;
}

#if USE_HOTSPOT
// 핫스팟 연결 시도 (핫스팟은 주소를 자동으로 받아요)
bool connectHotspot(unsigned long waitMs) {
  WiFi.config(IPAddress(0, 0, 0, 0), IPAddress(0, 0, 0, 0), IPAddress(0, 0, 0, 0));
  WiFi.begin(HOTSPOT_SSID, HOTSPOT_PASS);
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < waitMs) { delay(100); updateLED(); }
  return WiFi.status() == WL_CONNECTED;
}
#endif

// 밖에서: XIAO가 직접 "UV-Meter" 와이파이를 만들어요.
//   주소를 집과 똑같이 192.168.0.200으로 맞춰서, 폰에 저장된 기록이 그대로 이어져요.
//   - 보드가 혼자 집 와이파이에 다시 붙으려 하면 채널이 흔들려서 폰이 끊겨요 → 자동 재접속 끄기
//   - 채널 고정(AP_CHANNEL), 신호 세기 최대
unsigned long apStartedAt = 0, lastClientAt = 0, testUntil = 0;
void startAP() {
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(false, false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAPConfig(fixedIP, fixedIP, mask);
  WiFi.softAP(AP_SSID, AP_PASS, AP_CHANNEL);
  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  WiFi.setSleep(false);
  apOn = true; apStartedAt = millis(); lastClientAt = 0;
  Serial.printf("집 와이파이가 없어서 '%s' 와이파이를 만들었어요 → http://%s\n",
                AP_SSID, WiFi.softAPIP().toString().c_str());
}

// 집 와이파이에 다시 붙으면 UV-Meter 와이파이 끄기
void stopAP() {
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  apOn = false; testUntil = 0;
}

// 화면의 "밖 모드 시험" 버튼: 집에서도 5분 동안 UV-Meter 와이파이로 바꿔요
void handleApTest() {
  server.send(200, "text/plain", "ok");
  delay(300);                                   // 답장이 폰에 도착할 시간
  testUntil = millis() + 5UL * 60 * 1000;
  startAP();
}

// 연결 성공 시 접속 주소 안내
void printAddress() {
  Serial.printf("연결됨: %s\n", WiFi.SSID().c_str());
  Serial.printf("접속 주소: http://%s  (또는 http://%s.local)\n",
                WiFi.localIP().toString().c_str(), HOST_NAME);
}


// ---------- 시작 ----------

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  led(true);                                   // 켜짐 = 와이파이 찾는 중
  analogSetAttenuation(ADC_11db);              // 0~3.1V까지 읽도록 설정

  prefs.begin("uvmeter", false);               // 저장공간 열기
  zeroMV = prefs.getFloat("zero", 0);          // 저장해 둔 영점 불러오기
  Serial.printf("영점: %.0f mV\n", zeroMV);
  haveBSSID = prefs.getBytes("bssid", homeBSSID, 6) == 6;   // 기억해 둔 집 공유기 주소
  loadConnectLog();                                          // 연결 시간 기록 불러오기

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);                        // 절전 끄기: 폰 요청에 바로 답해요
  WiFi.setHostname(HOST_NAME);

  // 1순위 집 와이파이 → (설정했으면) 핫스팟 → 둘 다 없으면 UV-Meter 와이파이 만들기
  Serial.println("집 와이파이 찾는 중...");
  // 우리 집 공유기 주소를 이미 기억하고 있으면 그 공유기에만 붙어요 (이름이 같은 이웃 공유기는 무시).
  // 아직 기억이 없을 때(맨 처음 한 번)만 이름으로 찾아요.
  bool ok = connectHome(WIFI_BOOT_WAIT_MS);
#if USE_HOTSPOT
  if (!ok) ok = connectHotspot(WIFI_BOOT_WAIT_MS);
#endif
  if (ok) printAddress();
  else startAP();

  MDNS.begin(HOST_NAME);                       // uv-meter.local 이름 등록
  MDNS.addService("http", "tcp", 80);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/zero", HTTP_POST, handleZero);
  server.on("/aptest", HTTP_POST, handleApTest);
  server.on("/stats", handleStats);
  server.begin();
}


// ---------- 반복 ----------

void loop() {
  server.handleClient();                       // 폰의 요청 처리

  // 측정
  static unsigned long lastRead = 0;
  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    float prev = lastRaw;
    lastRaw = readUV();
    checkContact(lastRaw, prev);
    lastMV  = max(0.0f, lastRaw - zeroMV);     // 영점 빼기 (0 아래로는 안 내려감)
    lastUV  = toUVIndex(lastMV);
    Serial.printf("%.0f mV (센서 %.0f, 영점 %.0f, 흔들림 %.0f%s), UV 지수(원본) %d\n",
                  lastMV, lastRaw, zeroMV, lastSpread, loose ? ", 접촉 불안정" : "", lastUV);
  }
  updateLED();

  manageWiFi();
}

// 와이파이 관리 (멈추지 않고 뒤에서 처리해서 화면이 느려지지 않아요)
//   집 와이파이가 끊긴 채 5초(WIFI_LOST_MS)가 지나면 → 밖으로 나간 것으로 보고 UV-Meter 와이파이 만들기
//   UV-Meter 모드에서는 집 와이파이 찾기를 아주 조심해서 해요 (찾는 동안 폰 연결이 흔들려서):
//     - 폰이 붙어 있거나, 떨어진 지 3분이 안 됐으면 찾지 않아요
//     - 켠 뒤 처음 2분도 찾지 않아요 (폰이 붙을 시간)
//     - 그 밖에는 2분마다 한 번만 찾아요
void manageWiFi() {
  static unsigned long lostAt = 0, lastScan = 0;
  if (!apOn) {
    if (WiFi.status() == WL_CONNECTED) { lostAt = 0; return; }
    if (!lostAt) lostAt = millis();
    if (millis() - lostAt > WIFI_LOST_MS) { lostAt = 0; startAP(); }
    return;
  }
  // UV-Meter 모드
  unsigned long now = millis();
  if (WiFi.softAPgetStationNum() > 0) { lastClientAt = now; return; }   // 폰이 붙어 있으면 그대로
  if (testUntil && (long)(now - testUntil) < 0) return;                 // "밖 모드 시험" 5분 동안은 그대로
  if (now - apStartedAt < 120000UL) return;
  if (lastClientAt && now - lastClientAt < 180000UL) return;
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_FAILED && now - lastScan >= WIFI_RETRY_MS) {
    lastScan = now;
    WiFi.scanNetworks(true);                            // 뒤에서 검색 시작
  } else if (n >= 0) {
    bool homeSeen = false;
    for (int i = 0; i < n; i++)                         // 이름이 같아도 우리 집 공유기 주소일 때만
      if (WiFi.SSID(i) == HOME_SSID && (!haveBSSID || !memcmp(WiFi.BSSID(i), homeBSSID, 6))) homeSeen = true;
    WiFi.scanDelete();
    if (homeSeen) {
      if (connectHome(8000)) { stopAP(); printAddress(); }
      else WiFi.disconnect(false, false);               // 실패하면 다시 시도하지 않게 멈추기
    }
  }
}
