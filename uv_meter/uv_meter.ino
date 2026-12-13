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
#include <WiFiMulti.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>

#include "config.h"
#include "page.h"

WiFiMulti   wifiMulti;        // 여러 와이파이 중 잡히는 곳에 연결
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
float readUV() {
  long sum = 0;
  for (int i = 0; i < 32; i++) {
    sum += analogReadMilliVolts(UV_PIN);
    delay(2);
  }
  return sum / 32.0;
}


// ---------- 웹서버 ----------

// "/" 접속 → 디자인 페이지 (page.h)
void handleRoot() {
  server.send(200, "text/html", PAGE);
}

// "/data" 접속 → 측정값만 JSON으로 (페이지가 1초마다 가져감)
//   mv: 영점을 뺀 전압, raw: 센서가 준 그대로, zero: 저장된 영점, uv: 원본 UV 지수
void handleData() {
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"uv\":%d,\"mv\":%.0f,\"raw\":%.0f,\"zero\":%.0f}",
           lastUV, lastMV, lastRaw, zeroMV);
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

// 비상용 AP 모드 켜기 (핫스팟 찾기는 계속함)
void startAP() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
  apOn = true;
  Serial.println("와이파이를 못 찾아서 비상용 AP 모드를 켰어요.");
  Serial.printf("폰에서 '%s'에 연결 → http://%s\n",
                AP_SSID, WiFi.softAPIP().toString().c_str());
}

// 핫스팟/집 와이파이에 연결되면 AP 모드 끄기
void stopAP() {
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  apOn = false;
}

// 연결 성공 시 접속 주소 안내
void printAddress() {
  Serial.printf("연결됨: %s\n", WiFi.SSID().c_str());
  Serial.printf("접속 주소: http://%s.local  (또는 http://%s)\n",
                HOST_NAME, WiFi.localIP().toString().c_str());
}


// ---------- 시작 ----------

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);              // 0~3.1V까지 읽도록 설정

  prefs.begin("uvmeter", false);               // 저장공간 열기
  zeroMV = prefs.getFloat("zero", 0);          // 저장해 둔 영점 불러오기
  Serial.printf("영점: %.0f mV\n", zeroMV);

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOST_NAME);
  wifiMulti.addAP(HOTSPOT_SSID, HOTSPOT_PASS); // 1순위: 아이폰 핫스팟
  wifiMulti.addAP(HOME_SSID, HOME_PASS);       // 2순위: 집 와이파이

  // 켜질 때 최대 WIFI_BOOT_WAIT_MS 동안 와이파이 찾기
  Serial.print("와이파이 찾는 중");
  unsigned long start = millis();
  while (wifiMulti.run(3000) != WL_CONNECTED && millis() - start < WIFI_BOOT_WAIT_MS) {
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) printAddress();
  else startAP();

  MDNS.begin(HOST_NAME);                       // uv-meter.local 이름 등록
  MDNS.addService("http", "tcp", 80);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/zero", HTTP_POST, handleZero);
  server.begin();
}


// ---------- 반복 ----------

void loop() {
  server.handleClient();                       // 폰의 요청 처리

  // 측정
  static unsigned long lastRead = 0;
  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    lastRaw = readUV();
    lastMV  = max(0.0f, lastRaw - zeroMV);     // 영점 빼기 (0 아래로는 안 내려감)
    lastUV  = toUVIndex(lastMV);
    Serial.printf("%.0f mV (센서 %.0f, 영점 %.0f), UV 지수(원본) %d\n",
                  lastMV, lastRaw, zeroMV, lastUV);
  }

  // 연결이 끊겼으면 주기적으로 다시 찾기
  static unsigned long lastTry = 0;
  if (WiFi.status() != WL_CONNECTED && millis() - lastTry >= WIFI_RETRY_MS) {
    lastTry = millis();
    if (wifiMulti.run(3000) == WL_CONNECTED) {
      if (apOn) stopAP();                      // 핫스팟 찾으면 AP 모드 끄기
      printAddress();
    }
  }
}
