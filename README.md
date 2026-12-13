# 휴대용 UV 측정기 (XIAO ESP32S3 + GUVA-S12SD)

자외선 센서 값을 아이폰 사파리로 보는 휴대용 측정기예요.
날씨, 옷차림, 시간별 UV 예보, 선크림 타이머도 함께 보여줘요.

- 화면 미리보기 (예시 값): https://ki543219.github.io/uv-meter/web/
- GPS 위치 페이지: https://ki543219.github.io/uv-meter/loc/

## 준비물
| 부품 | 비고 |
|---|---|
| Seeed Studio XIAO ESP32S3 | |
| GUVA-S12SD UV 센서 모듈 | 240~370nm, 아날로그 출력 |
| 보조배터리 + C타입 케이블 | |

## 배선
| XIAO | 선 색 | 센서 |
|---|---|---|
| GND | 초록 | GND (-) |
| 3V3 | 주황 | VCC (+) |
| D10 | 노랑 | SIGNAL (S) |

## 파일 구성
| 파일 | 내용 |
|---|---|
| `uv_meter/uv_meter.ino` | 메인 코드: 센서 측정, 웹서버, 영점 저장 |
| `uv_meter/config.h` | 핀, 접속 이름, 측정 간격 |
| `uv_meter/secrets.example.h` | 와이파이 설정 견본 |
| `uv_meter/page.h` | 폰에 보여줄 화면 (자동 생성) |
| `web/index.html` | 화면 원본 (파일로 열면 미리보기 모드) |
| `loc/index.html` | GPS 위치를 받아 측정기로 넘겨주는 페이지 |
| `tools/build_page.ps1` | `web/index.html` → `uv_meter/page.h` 변환 |

## 사용 방법
1. `uv_meter/secrets.example.h`를 복사해서 `secrets.h`로 이름을 바꾸고 와이파이 정보를 채워요.
   (`secrets.h`는 `.gitignore`에 있어서 GitHub에 올라가지 않아요.)
2. 화면을 고쳤다면 `powershell -ExecutionPolicy Bypass -File tools\build_page.ps1` 실행
3. Arduino IDE에서 보드 **XIAO_ESP32S3**로 업로드
4. 아이폰 개인용 핫스팟을 켜고 ("호환성 최대화" 켜기) 사파리에서 `http://uv-meter.local` 접속

## 측정값에 대해
- GUVA-S12SD는 UVA~UVB를 가중치 없이 함께 재요. 공식 UV 지수는 피부에 해로운 UVB에 큰 가중치를 둬요.
- 그래서 화면에서 **보정값**(해 높이에 따라 UVB 비율을 반영한 값)과 **원본**(센서 그대로)을 골라 볼 수 있어요.
- 공장 보정이 안 된 센서라 참고용으로만 써 주세요.

## 사용한 외부 자료와 라이선스
이 저장소에는 외부 자료(데이터, 이미지, 라이브러리 파일)가 들어 있지 않아요.
아래 자료는 폰에서 화면을 열 때 인터넷으로 불러와요.

| 자료 | 제공 | 라이선스 / 이용 규칙 | 지키는 방법 |
|---|---|---|---|
| 날씨·UV 예보·일출/일몰 | [Open-Meteo.com](https://open-meteo.com/) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), 무료 API는 [비상업적 이용](https://open-meteo.com/en/terms)만 | 날씨가 보이는 곳마다 출처 링크 표시, 값을 반올림·요약했다고 표시, 10분에 1번만 요청 |
| 지도 그림 | © [OpenStreetMap](https://www.openstreetmap.org/copyright) contributors | [ODbL](https://opendatacommons.org/licenses/odbl/), [타일 이용 규칙](https://operations.osmfoundation.org/policies/tiles/) | 지도 오른쪽 아래에 출처 항상 표시, https 주소 사용, 미리 받아두기 없음 |
| 동네 이름 찾기 | OpenStreetMap [Nominatim](https://nominatim.org/) | [Nominatim 이용 규칙](https://operations.osmfoundation.org/policies/nominatim/) | 사용자가 위치를 정할 때만 1번 요청, 1초에 1번 이하, 결과를 폰에 저장해서 재사용, 자동완성 없음 |
| 지도 프로그램 | [Leaflet](https://leafletjs.com/) 1.9.4 (unpkg.com) | BSD-2-Clause | 파일을 복사해 넣지 않고 실행할 때 불러옴, 지도에 "Leaflet" 표시 유지 |

- 화면의 아이콘은 이미지 파일이 아니라 폰에 내장된 이모지 글자예요.
- UV 단계 구분(낮음~위험)은 WHO 국제 기준이고, 안내 문구는 직접 쓴 문장이에요.
- 해 높이는 공개된 천문 계산식으로 직접 계산해요.
- 이 프로젝트는 개인·비상업적 용도예요. 광고나 유료 판매에 쓰려면 Open-Meteo 유료 요금제가 필요해요.

## 펌웨어 라이브러리
펌웨어는 [Arduino ESP32 코어](https://github.com/espressif/arduino-esp32)(LGPL-2.1 등)의 WiFi, WebServer, ESPmDNS, Preferences를 사용해요.
이 저장소에는 우리 소스 코드만 있고, 라이브러리 파일이나 컴파일된 바이너리(.bin)는 넣지 않았어요.
