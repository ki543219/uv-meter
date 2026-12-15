// =============================================================
//  config.h - 설정 파일 (와이파이, 핀, 이름)
//  바꿀 일이 있으면 이 파일만 고치면 돼요.
// =============================================================
#pragma once

// ---------- 와이파이 (이름·비밀번호는 secrets.h에 따로 있어요) ----------
// secrets.h는 GitHub에 올라가지 않는 파일이에요.
// 처음이면 secrets.example.h를 복사해서 이름을 secrets.h로 바꾸고 값을 채우세요.
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #error "secrets.h가 없어요. secrets.example.h를 복사해서 secrets.h로 이름을 바꾸고 와이파이 정보를 채워 주세요."
#endif

// 동작 방식
//   집: 집 와이파이에 붙어요.
//   밖: 집 와이파이가 없으면 XIAO가 직접 "UV-Meter" 와이파이를 만들어요 (핫스팟 필요 없음).
//       폰은 이 와이파이에 붙고, 인터넷(날씨)은 폰의 LTE/5G로 받아요.
#define AP_SSID       "UV-Meter"        // 비밀번호는 secrets.h (AP_PASS)
#define AP_CHANNEL    6                 // UV-Meter 와이파이 채널 (1, 6, 11 중 하나)

// ---------- 접속 주소 ----------
// 집에서도 밖에서도 같은 주소 http://192.168.0.200 으로 들어가요.
//   - 주소가 같아야 폰에 저장된 기록·선크림·타이머가 하나로 이어져요.
//   - 이름(uv-meter.local)보다 숫자 주소가 훨씬 빨리 열려요.
// 집 공유기가 192.168.0.x 대역이 아니면 아래 숫자를 공유기에 맞게 바꾸세요.
#define FIXED_IP      192, 168, 0, 200
#define HOME_GATEWAY  192, 168, 0, 1
#define HOST_NAME     "uv-meter"        // http://uv-meter.local 도 그대로 돼요 (조금 느릴 수 있어요)

// 핫스팟도 쓰고 싶으면 1로 바꾸세요 (집 와이파이 다음 순서로 찾아요)
#define USE_HOTSPOT   0

// ---------- 센서 ----------
// 배선: GND-초록-GND(-) / 3V3-주황-VCC(+) / D10-노랑-SIGNAL(S)
#define UV_PIN        D10
#define ZERO_MAX_MV   400               // 영점으로 받아들이는 최대 전압 (이보다 크면 빛이 들어온 것)

// ---------- 타이밍 ----------
#define READ_INTERVAL_MS    1000        // 측정 간격 (1초)
#define WIFI_BOOT_WAIT_MS   8000        // 켜질 때 집 와이파이를 찾는 최대 시간 (8초, 없으면 바로 UV-Meter 와이파이)
#define WIFI_LOST_MS        5000        // 집 와이파이가 이만큼 끊기면 밖에 나간 걸로 보고 UV-Meter 켜기 (5초)
#define WIFI_RETRY_MS       120000      // 밖에 있을 때 집 와이파이가 다시 보이는지 살피는 간격 (2분)
