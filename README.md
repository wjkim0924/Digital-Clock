# Digital-Clock

ESP8266 디지털 시계 제작 프로젝트

## 📄 디지털 시계 제작 보고서 (MS Word)

### [⬇️ 보고서 바로 다운로드 (.docx)](https://github.com/wjkim0924/Digital-Clock/raw/refs/heads/main/202108043_%EA%B9%80%EC%9B%90%EC%A4%80_%EB%94%94%EC%A7%80%ED%84%B8%EC%8B%9C%EA%B3%84_%EC%A0%9C%EC%9E%91%EB%B3%B4%EA%B3%A0%EC%84%9C.docx)

[파일 상세 페이지에서 확인하기](202108043_%EA%B9%80%EC%9B%90%EC%A4%80_%EB%94%94%EC%A7%80%ED%84%B8%EC%8B%9C%EA%B3%84_%EC%A0%9C%EC%9E%91%EB%B3%B4%EA%B3%A0%EC%84%9C.docx)

## 과제 제출 자료

| 제출물 | 바로가기 |
|---|---|
| MS Word 보고서 | [다운로드 (.docx)](https://github.com/wjkim0924/Digital-Clock/raw/refs/heads/main/202108043_%EA%B9%80%EC%9B%90%EC%A4%80_%EB%94%94%EC%A7%80%ED%84%B8%EC%8B%9C%EA%B3%84_%EC%A0%9C%EC%9E%91%EB%B3%B4%EA%B3%A0%EC%84%9C.docx) |
| ESP8266 제어 소스 | [DigitalClock.ino](DigitalClock/DigitalClock.ino) |
| 웹 대시보드 소스 | [index.html](dashboard/index.html) |
| 기능 설명 동영상 | [유튜브 영상 보기](https://youtube.com/shorts/zomoEf6NQH4) |

---

## 주요 기능
- NTP를 이용한 한국 표준시간(UTC+9) 표시
- LCD 16×2 화면에 현재 시간, 온도, 습도 표시
- DHT11 온습도 센서
- 웹 대시보드를 통한 알람 시간 설정, 알람 및 부저 ON/OFF
- 부저 30초 후 자동 정지
- 시리얼 모니터 제어

## 제출 소스
- [ESP8266 제어 소스](DigitalClock/DigitalClock.ino)
- [웹 대시보드 HTML 소스](dashboard/index.html)

## 사용 부품 및 연결
| 부품 | NodeMCU 핀 | GPIO |
|---|---|---|
| I2C LCD SDA | D2 | 4 |
| I2C LCD SCL | D1 | 5 |
| DHT11 DATA | D5 | 14 |
| 능동형 부저 제어 | D6 | 12 |

공통 GND를 연결한다. 센서와 LCD 모듈의 전원 및 신호 전압은 실제 모듈 사양에 맞춰 확인한다. ESP8266 GPIO에 5V 신호를 직접 입력하지 않는다.

## Arduino IDE 설정
1. 환경설정의 추가 보드 매니저 URL에 https://arduino.esp8266.com/stable/package_esp8266com_index.json 추가
2. 보드 매니저에서 esp8266 (ESP8266 Community) 설치
3. NodeMCU 1.0 (ESP-12E Module) 및 실제 COM 포트 선택
4. 라이브러리 매니저에서 LiquidCrystal I2C, DHT sensor library (Adafruit), Adafruit Unified Sensor, NTPClient 설치
5. DigitalClock/DigitalClock.ino 열기 및 업로드

## 제출용 Wi-Fi 설정
- SSID: 403CLASS
- Password: 403CLASS
- ESP8266은 2.4GHz Wi-Fi를 사용한다.

## 웹 대시보드 사용 설명
1. 시계와 제어 기기를 동일한 Wi-Fi에 연결한다.
2. Arduino IDE의 시리얼 모니터를 115200 baud로 설정한다.
3. ESP8266이 출력한 Dashboard IP 주소(http://...)를 브라우저에서 연다.
4. 현재 시간과 온습도를 확인하고 알람 시간 및 알람 ON/OFF, 부저 ON/OFF를 제어한다.
5. 웹페이지 내 사용 설명 및 도움말을 참고한다.

HTML 파일은 소스 제출용이며 실제 제어 페이지는 ESP8266의 내장 HTTP 서버에서 제공한다. GitHub에서 HTML 파일을 보는 것만으로 실제 부저를 제어할 수는 없다. 신뢰할 수 있는 로컬 네트워크에서 사용하고 인터넷에 포트를 공개하지 않는다.

## 시리얼 명령
- ALARM 07:30 : 알람 설정
- ON : 알람 활성화
- OFF : 알람 비활성화 및 부저 정지
- STOP : 부저 정지

명령 입력 시 줄바꿈을 포함하여 전송한다.

## 문제 해결
- Waiting NTP... : Wi-Fi와 인터넷 시간 서버 연결 확인
- Sensor Error : DHT11 배선 확인
- no upload port provided : USB 데이터 케이블, 드라이버 및 COM 포트 확인

## 제출 현황
- ESP8266 및 웹 대시보드 소스: 등록
- MS Word 보고서: [다운로드](202108043_%EA%B9%80%EC%9B%90%EC%A4%80_%EB%94%94%EC%A7%80%ED%84%B8%EC%8B%9C%EA%B3%84_%EC%A0%9C%EC%9E%91%EB%B3%B4%EA%B3%A0%EC%84%9C.docx)
- 기능 설명 유튜브 영상: [영상 시청하기](https://youtube.com/shorts/zomoEf6NQH4)

소스는 기존 구현을 바탕으로 정리한 제출용 버전이다. 실제 장치에서 최종 동작 검증이 필요하다.
