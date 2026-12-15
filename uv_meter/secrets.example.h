// =============================================================
//  secrets.example.h - secrets.h를 만들 때 쓰는 견본
//  이 파일을 복사해서 이름을 secrets.h로 바꾸고 값을 채우세요. 이 견본은 GitHub에 올려도 돼요.
// =============================================================
#pragma once

// 1순위: 아이폰 개인용 핫스팟
//  - 아이폰 설정 > 개인용 핫스팟 > "호환성 최대화"를 켜야 해요 (XIAO는 2.4GHz만 연결)
//  - 핫스팟 이름은 설정 > 일반 > 정보 > 이름 (영어 이름 추천)
#define HOTSPOT_SSID  "아이폰핫스팟이름"
#define HOTSPOT_PASS  "핫스팟비밀번호"

// 2순위: 집 와이파이 (없으면 그대로 둬도 돼요)
#define HOME_SSID     "집와이파이이름"
#define HOME_PASS     "집와이파이비밀번호"

// 비상용 와이파이(UV-Meter) 비밀번호 - 8자 이상, 나만 아는 값으로 바꾸세요
#define AP_PASS       "12345678"

// MFDS functional-cosmetics API key (data.go.kr, URL-encoded form)
#define MFDS_KEY "your-data-go-kr-key"
