#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

const char* ssid = "403CLASS";
const char* password = "403CLASS";
#define DHTPIN 14
#define DHTTYPE DHT11
#define BUZZER 12
DHT dht(DHTPIN,DHTTYPE);
LiquidCrystal_I2C lcd27(0x27,16,2), lcd3F(0x3F,16,2);
LiquidCrystal_I2C* lcd=nullptr;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,"pool.ntp.org",32400,60000);
ESP8266WebServer server(80);
float temperature=NAN, humidity=NAN;
int alarmHour=7, alarmMinute=0;
bool alarmEnabled=false,buzzerOn=false,timeReady=false;
unsigned long lastAlarmMinute=0xFFFFFFFFUL,lastSensor=0,lastDisplay=0,buzzerStart=0;
String serialCommand="";
const char webpage[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="ko"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Digital Clock Dashboard</title>
<style>body{font-family:Arial,sans-serif;background:#eef2f7;text-align:center;margin:20px}.card{background:white;max-width:450px;margin:15px auto;padding:20px;border-radius:12px}button,input{padding:12px;margin:5px;border-radius:6px}button{background:#2563eb;color:white;border:none;cursor:pointer}#clock{font-size:42px}</style></head><body>
<h1>디지털 시계 대시보드</h1>
<div class="card"><h2>현재 시간</h2><div id="clock">--:--:--</div><p>온도: <span id="temp">--</span> ℃</p><p>습도: <span id="hum">--</span> %</p><p id="status">연결 확인 중</p></div>
<div class="card"><h2>알람 설정</h2><input type="time" id="alarm" value="07:00"><button onclick="setAlarm()">알람 설정</button><p id="alarmStatus"></p><button onclick="control('/enable')">알람 ON</button><button onclick="control('/disable')">알람 OFF</button></div>
<div class="card"><h2>부저 원격 제어</h2><button onclick="control('/buzzerOn')">부저 ON</button><button onclick="control('/buzzerOff')">부저 OFF</button></div>
<div class="card"><h2>사용 설명 및 도움말</h2><p>1. 현재 시간은 인터넷을 통해 자동 동기화됩니다.</p><p>2. 온도와 습도는 DHT11 센서로 측정합니다.</p><p>3. 원하는 시간을 선택하고 알람 설정을 누릅니다.</p><p>4. 알람 ON/OFF로 알람을 제어합니다.</p><p>5. 부저 ON/OFF로 부저를 원격 제어합니다.</p><p>6. 시계와 동일한 Wi-Fi에서 ESP8266의 IP 주소로 접속합니다.</p><p>7. 이 HTML 파일은 소스 제출용입니다. 실제 제어는 ESP8266이 제공하는 페이지에서 가능합니다.</p></div>
<script>
async function updateData(){try{const response=await fetch('/data',{cache:'no-store'});if(!response.ok)throw new Error();const data=await response.json();document.getElementById('clock').innerText=data.time;document.getElementById('temp').innerText=data.temperature??'--';document.getElementById('hum').innerText=data.humidity??'--';document.getElementById('status').innerText='Wi-Fi 연결 정상 / 부저: '+(data.buzzer?'ON':'OFF');document.getElementById('alarmStatus').innerText='설정 시간: '+data.alarmTime+' / 알람: '+(data.alarm?'ON':'OFF');}catch(e){document.getElementById('status').innerText='연결 끊김';}}
async function control(url){try{const response=await fetch(url,{method:'POST'});if(!response.ok)throw new Error();updateData();}catch(e){alert('제어에 실패했습니다.');}}
function setAlarm(){const time=document.getElementById('alarm').value;if(time)control('/setAlarm?time='+encodeURIComponent(time));}
setInterval(updateData,1000);updateData();
</script></body></html>
)HTML";

void setBuzzer(bool state){
  buzzerOn=state; digitalWrite(BUZZER,state?HIGH:LOW);
  if(state)buzzerStart=millis();
}
String alarmTimeString(){
  char buffer[6];snprintf(buffer,sizeof(buffer),"%02d:%02d",alarmHour,alarmMinute);
  return String(buffer);
}
bool changeAlarm(String value){
  if(value.length()!=5||value[2]!=':')return false;
  if(!isDigit(value[0])||!isDigit(value[1])||!isDigit(value[3])||!isDigit(value[4]))return false;
  int h=value.substring(0,2).toInt(),m=value.substring(3,5).toInt();
  if(h>23||m>59)return false;
  alarmHour=h;alarmMinute=m;alarmEnabled=true;lastAlarmMinute=0xFFFFFFFFUL;return true;
}
void initializeLCD(){
  Wire.begin(4,5);
  Wire.beginTransmission(0x27);
  if(Wire.endTransmission()==0)lcd=&lcd27;
  else{Wire.beginTransmission(0x3F);if(Wire.endTransmission()==0)lcd=&lcd3F;}
  if(lcd){lcd->init();lcd->backlight();lcd->clear();lcd->print("Digital Clock");}
  else Serial.println("LCD not found");
}
void sendData(){
  String json="{\"time\":\"";
  json+=timeReady?timeClient.getFormattedTime():"--:--:--";
  json+="\",\"temperature\":";
  json+=isnan(temperature)?String("null"):String(temperature,1);
  json+=",\"humidity\":";
  json+=isnan(humidity)?String("null"):String(humidity,1);
  json+=",\"alarm\":";json+=alarmEnabled?"true":"false";
  json+=",\"buzzer\":";json+=buzzerOn?"true":"false";
  json+=",\"alarmTime\":\"";json+=alarmTimeString();json+="\"}";
  server.send(200,"application/json",json);
}
void initializeServer(){
  server.on("/",HTTP_GET,[](){server.send_P(200,"text/html; charset=UTF-8",webpage);});
  server.on("/data",HTTP_GET,sendData);
  server.on("/setAlarm",HTTP_POST,[](){if(changeAlarm(server.arg("time")))server.send(200,"text/plain","OK");else server.send(400,"text/plain","Invalid time");});
  server.on("/enable",HTTP_POST,[](){alarmEnabled=true;server.send(200,"text/plain","OK");});
  server.on("/disable",HTTP_POST,[](){alarmEnabled=false;setBuzzer(false);server.send(200,"text/plain","OK");});
  server.on("/buzzerOn",HTTP_POST,[](){setBuzzer(true);server.send(200,"text/plain","OK");});
  server.on("/buzzerOff",HTTP_POST,[](){setBuzzer(false);server.send(200,"text/plain","OK");});
  server.begin();
}
void handleSerial(){
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'){
      serialCommand.trim();
      if(serialCommand.startsWith("ALARM ")){if(changeAlarm(serialCommand.substring(6)))Serial.println("Alarm: "+alarmTimeString());else Serial.println("Use ALARM HH:MM");}
      else if(serialCommand=="ON")alarmEnabled=true;
      else if(serialCommand=="OFF"){alarmEnabled=false;setBuzzer(false);}
      else if(serialCommand=="STOP")setBuzzer(false);
      serialCommand="";
    }else if(c!='\r'&&serialCommand.length()<40)serialCommand+=c;
  }
}
void setup(){
  Serial.begin(115200);pinMode(BUZZER,OUTPUT);digitalWrite(BUZZER,LOW);
  dht.begin();initializeLCD();
  WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);WiFi.begin(ssid,password);
  Serial.println("Connecting Wi-Fi...");
  unsigned long start=millis();
  while(WiFi.status()!=WL_CONNECTED&&millis()-start<20000){delay(500);Serial.print(".");}
  Serial.println();
  if(WiFi.status()==WL_CONNECTED){Serial.println("Wi-Fi Connected!");Serial.print("Dashboard: http://");Serial.println(WiFi.localIP());}
  else Serial.println("Wi-Fi connection failed");
  timeClient.begin();initializeServer();
  Serial.println("ALARM 07:30 / ON / OFF / STOP");
}
void loop(){
  server.handleClient();handleSerial();
  static bool wasConnected=false;
  static unsigned long lastNtpAttempt=0;
  bool connected=WiFi.status()==WL_CONNECTED;
  if(connected&&!wasConnected){Serial.print("Dashboard: http://");Serial.println(WiFi.localIP());}
  wasConnected=connected;
  if(connected&&millis()-lastNtpAttempt>=5000){lastNtpAttempt=millis();if(timeClient.update())timeReady=true;}
  if(millis()-lastSensor>=2000){lastSensor=millis();temperature=dht.readTemperature();humidity=dht.readHumidity();}
  if(millis()-lastDisplay>=1000){
    lastDisplay=millis();
    if(lcd){
      String line1=timeReady?"Time "+timeClient.getFormattedTime():"Waiting NTP...";
      String line2=(!isnan(temperature)&&!isnan(humidity))?"T:"+String(temperature,1)+"C H:"+String(humidity,0)+"%":"Sensor Error";
      while(line1.length()<16)line1+=" ";while(line2.length()<16)line2+=" ";
      lcd->setCursor(0,0);lcd->print(line1.substring(0,16));lcd->setCursor(0,1);lcd->print(line2.substring(0,16));
    }
  }
  if(timeReady&&alarmEnabled){
    unsigned long currentMinute=timeClient.getEpochTime()/60;
    if(timeClient.getHours()==alarmHour&&timeClient.getMinutes()==alarmMinute&&lastAlarmMinute!=currentMinute){lastAlarmMinute=currentMinute;setBuzzer(true);}
  }
  if(buzzerOn&&millis()-buzzerStart>=30000)setBuzzer(false);
  delay(10);
}
