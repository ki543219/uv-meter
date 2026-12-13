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

// 비상용: 아무 와이파이도 못 찾으면 XIAO가 직접 만드는 와이파이 (비밀번호는 secrets.h)
#define AP_SSID       "UV-Meter"

// ---------- 접속 이름 ----------
// 사파리에서 http://uv-meter.local 로 접속해요
#define HOST_NAME     "uv-meter"

// ---------- 센서 ----------
// 배선: GND-초록-GND(-) / 3V3-주황-VCC(+) / D10-노랑-SIGNAL(S)
#define UV_PIN        D10
#define ZERO_MAX_MV   400               // 영점으로 받아들이는 최대 전압 (이보다 크면 빛이 들어온 것)

// ---------- 타이밍 ----------
#define READ_INTERVAL_MS    1000        // 측정 간격 (1초)
#define WIFI_BOOT_WAIT_MS   20000       // 켜질 때 와이파이 찾는 최대 시간 (20초)
#define WIFI_RETRY_MS       15000       // 연결이 끊겼을 때 다시 찾는 간격 (15초)
