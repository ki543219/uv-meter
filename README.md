# 휴대용 UV 측정기 (XIAO ESP32S3 + GUVA-S12SD)

자외선 센서 값을 아이폰 사파리로 보는 휴대용 측정기예요.
보조배터리에 꽂아 들고 다니면, 집에서는 집 와이파이로, 밖에서는 측정기가 직접 만든 와이파이로 연결돼요.

- 화면 미리보기 (예시 값): https://ki543219.github.io/uv-meter/web/
- GPS 위치 페이지: https://ki543219.github.io/uv-meter/loc/

## 주요 기능
| 기능 | 내용 |
|---|---|
| 실시간 측정 | 1초마다 측정, 최근 1분 그래프 (값 범위에 맞춰 자동 확대) |
| UV 지수 / UVA 포함 | UV 지수(해 높이 보정) 기준과, 센서 원본(UVA 포함) 기준을 골라서 오늘 받은 양을 봐요 |
| 상황 안내 | 실내·창가로 보일 때, UV 지수는 낮아도 UVA가 있을 때 알려줘요 |
| 예보 | 시간별 UV 예보, 날씨, 미세먼지·초미세먼지, 옷차림 |
| 선크림 | 바른 뒤 외출 타이머, 2시간 덧바르기 알림, 내 선크림 종류(무기·유기·혼합) 판별, SPF·PA 표시 |
| 연결 상태 | 선 접촉 불량, 신호 세기, 끊김 원인(와이파이 / 전원) 구분, 보드 LED 보는 법 |

## 준비물
| 부품 | 비고 |
|---|---|
| Seeed Studio XIAO ESP32S3 | 외장 안테나를 꽂아 쓰는 것을 권장 |
| GUVA-S12SD UV 센서 모듈 | 240~370nm, 아날로그 출력 |
| 보조배터리 + C타입 케이블 | 일반 휴대폰 보조배터리 (5V) |

## 배선
| XIAO | 선 색 | 센서 |
|---|---|---|
| GND | 초록 | GND (-) |
| 3V3 | 주황 | VCC (+) |
| D10 | 노랑 | SIGNAL (S) |

## 연결 방식
| 장소 | 측정기 | 폰 |
|---|---|---|
| 집 | 집 와이파이에 연결 | 집 와이파이에서 `http://192.168.0.200` 접속 |
| 밖 | 집 와이파이가 5초 넘게 없으면 `UV-Meter` 와이파이를 직접 만들어요 | `UV-Meter` 와이파이에 연결한 뒤 `http://192.168.0.200` 접속 |

- 집과 밖에서 주소가 같아서, 폰에 저장된 기록·선크림·타이머가 이어져요.
- 집 공유기는 이름이 아니라 고유 주소(BSSID)로 알아봐요. 이름이 같은 이웃 공유기와 헷갈리지 않아요.
- 밖에서는 2분마다 집 공유기가 보이는지 확인해서, 집에 오면 알아서 집 와이파이로 돌아가요. 폰이 붙어 있는 동안은 확인하지 않아요.
- 설정 카드의 "밖 모드 시험" 버튼으로 집에서도 5분 동안 밖 모드를 시험해 볼 수 있어요.

## 데이터 흐름
```
[UV 센서] ─전압─▶ [XIAO ESP32S3] ──와이파이──▶ [아이폰 사파리]
                   측정·영점 저장               화면 표시·기록 저장
                   화면 파일 보관                     │
                                                      │ 폰의 인터넷(와이파이 또는 LTE·5G)
                                                      ▼
                                       Open-Meteo (날씨·UV 예보·미세먼지)
```
1. **측정기가 하는 일:** 센서 전압을 1초마다 읽고, 폰이 요청하면 값을 보내줘요. 화면 파일(`page.h`)도 측정기 안에 들어 있어요.
2. **폰이 하는 일:** 측정기에서 화면을 받아 열고, 날씨·예보·미세먼지는 폰이 직접 인터넷으로 가져와요. 측정기는 인터넷이 필요 없어요.
3. **어디에 저장되나요:**
   - 측정기: 영점, 집 공유기 주소, 와이파이 연결 시간 기록 (전원이 꺼져도 남아요)
   - 폰(사파리): 오늘 기록, 선크림 정보·기록, 타이머, 위치, 마지막 날씨
4. **화면을 고치면:** `web/index.html`을 고친 뒤 `tools/build_page.ps1`로 `page.h`를 만들고 측정기에 다시 업로드해야 바뀌어요.

## 파일 구성
| 파일 | 내용 |
|---|---|
| `uv_meter/uv_meter.ino` | 메인 코드: 센서 측정, 웹서버, 와이파이 관리, 영점 저장 |
| `uv_meter/config.h` | 핀, 와이파이 동작 시간, 고정 주소, 채널 |
| `uv_meter/secrets.example.h` | 와이파이 설정 견본 |
| `uv_meter/page.h` | 폰에 보여줄 화면 (자동 생성, gzip 압축) |
| `web/index.html` | 화면 원본 (파일로 열면 미리보기 모드) |
| `loc/index.html` | GPS 위치를 받아 측정기 화면으로 넘겨주는 페이지 |
| `tools/build_page.ps1` | `web/index.html` → `uv_meter/page.h` 변환 |

## 사용 방법
1. `uv_meter/secrets.example.h`를 복사해서 `secrets.h`로 이름을 바꾸고 와이파이 정보를 채워요.
   (`secrets.h`는 `.gitignore`에 있어서 GitHub에 올라가지 않아요.)
2. 집 공유기가 `192.168.0.x` 대역이 아니면 `config.h`의 `FIXED_IP`, `HOME_GATEWAY`를 공유기에 맞게 바꿔요.
3. 화면을 고쳤다면 `powershell -ExecutionPolicy Bypass -File tools\build_page.ps1` 실행
4. Arduino IDE에서 보드 **XIAO_ESP32S3**로 업로드
5. 사파리에서 `http://192.168.0.200` 접속 → 공유 버튼 → "홈 화면에 추가"

## 보드 LED
| LED | 뜻 |
|---|---|
| 계속 켜짐 | 와이파이를 찾는 중 |
| 1초마다 깜빡 | 밖 모드 (`UV-Meter` 와이파이) |
| 2초마다 한 번 반짝 | 집 와이파이에 연결됨 |
| 2초마다 두 번 반짝 | 연결은 됐지만 센서 선 접촉이 불안정 |
| 꺼짐 | 전원 없음 |

## 측정값에 대해
- GUVA-S12SD는 UVA~UVB를 가중치 없이 함께 재요. 공식 UV 지수는 피부를 붉게 만드는 UVB에 큰 가중치를 둬요.
- 그래서 화면에서 **UV 지수**(해 높이에 따라 UVB 비율을 반영한 값)와 **UVA 포함**(센서 그대로)을 골라 볼 수 있어요.
- 공장 보정이 안 된 센서라 참고용으로만 써 주세요.

## 사용한 외부 자료와 라이선스
이 저장소에는 외부 자료(데이터, 이미지, 라이브러리 파일)가 포함되어 있지 않습니다.
아래 자료는 폰에서 화면을 열 때 인터넷으로 불러옵니다.

| 자료 | 제공 | 라이선스 / 이용 규칙 | 지키는 방법 |
|---|---|---|---|
| 날씨·UV 예보·일출/일몰 | [Open-Meteo.com](https://open-meteo.com/) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), 무료 API는 [비상업적 이용](https://open-meteo.com/en/terms)만 | 날씨가 보이는 곳마다 출처 링크 표시, 값을 반올림·요약했다고 표시, 10분에 1번만 요청 |
| 미세먼지·초미세먼지 | [Open-Meteo.com](https://open-meteo.com/) 대기질 API, 원자료 [Copernicus Atmosphere Monitoring Service(CAMS)](https://atmosphere.copernicus.eu/) | Open-Meteo: CC BY 4.0, CAMS: [Copernicus 라이선스](https://atmosphere.copernicus.eu/sites/default/files/repository/20170117_Copernicus_License_V1.0.pdf) | 날씨 카드에 두 출처 모두 표시, 측정소 실측이 아닌 예측 모델 값이라고 안내, 날씨와 함께 요청 |
| 지도 그림 | © [OpenStreetMap](https://www.openstreetmap.org/copyright) contributors | [ODbL](https://opendatacommons.org/licenses/odbl/), [타일 이용 규칙](https://operations.osmfoundation.org/policies/tiles/) | 지도 오른쪽 아래에 출처 항상 표시, https 주소 사용, 미리 받아두기 없음 |
| 동네 이름 찾기 | OpenStreetMap [Nominatim](https://nominatim.org/) | [Nominatim 이용 규칙](https://operations.osmfoundation.org/policies/nominatim/) | 사용자가 위치를 정할 때만 1번 요청, 1초에 1번 이하, 결과를 폰에 저장해서 재사용, 자동완성 없음 |
| 지도 프로그램 | [Leaflet](https://leafletjs.com/) 1.9.4 (unpkg.com) | BSD-2-Clause | 파일을 복사해 넣지 않고 실행할 때 불러옴, 지도에 "Leaflet" 표시 유지 |

- 화면의 아이콘은 이미지 파일이 아니라 폰에 내장된 이모지 글자입니다.
- UV 단계 구분(낮음~위험)은 WHO 국제 기준이며, 안내 문구는 직접 작성한 문장입니다.
- 미세먼지 등급(좋음~매우 나쁨)은 환경부 기준 구간을 따릅니다.
- 옷차림 기온표는 널리 쓰이는 기온 구간을 참고해 직접 만든 것이며, 외부 이미지를 사용하지 않았습니다.
- 선크림 판별은 공개된 자외선 차단 성분 이름 목록과 대조하는 방식입니다. "구글에서 전성분 찾기" 버튼은 검색 결과를 새 창으로 열기만 하며, 다른 사이트의 내용을 자동으로 가져오지 않습니다.
- 해 높이는 공개된 천문 계산식으로 직접 계산합니다.
- 이 프로젝트는 개인·비상업적 용도입니다. 광고나 유료 판매에 사용하려면 Open-Meteo 유료 요금제가 필요합니다.

## 펌웨어 라이브러리
펌웨어는 [Arduino ESP32 코어](https://github.com/espressif/arduino-esp32)(LGPL-2.1 등)의 WiFi, WebServer, ESPmDNS, Preferences를 사용합니다.
이 저장소에는 직접 작성한 소스 코드만 있으며, 라이브러리 파일이나 컴파일된 바이너리(.bin)는 포함하지 않았습니다.
