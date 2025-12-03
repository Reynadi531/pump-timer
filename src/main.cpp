#include <Arduino.h>
#include <RTClib.h>
#include <TimeAlarms.h>
#include <time.h>

RTC_DS3231 rtc;

struct RelayConfig
{
  int pin;
  String name;
  int onHour;
  int onMinute;
  int onDurationMinute;
};

RelayConfig relayConfigs[] = {
  {12, "Channel 1", 17, 45, 2},
  {11, "Channel 2", 12, 0, 45},
  {10, "Channel 3", 18, 0, 60},
  {9, "Channel 4", 21, 0, 15},
};

unsigned long syncProvider() {
  return rtc.now().unixtime();
}

void AlarmEvent1()
{
  struct RelayConfig config = relayConfigs[0];
  Serial.print("Turning ON ");
  Serial.println(config.name);
  digitalWrite(config.pin, HIGH);
  delay(config.onDurationMinute * 60000); 
  digitalWrite(config.pin, LOW);
  Serial.print("Turning OFF ");
  Serial.println(config.name);
}

void AlarmEvent2()
{
  struct RelayConfig config = relayConfigs[1];
  Serial.print("Turning ON ");
  Serial.println(config.name);
  digitalWrite(config.pin, HIGH);
  delay(config.onDurationMinute * 60000); 
  digitalWrite(config.pin, LOW);
  Serial.print("Turning OFF ");
  Serial.println(config.name);
}

void AlarmEvent3()
{
  struct RelayConfig config = relayConfigs[2];
  Serial.print("Turning ON ");
  Serial.println(config.name);
  digitalWrite(config.pin, HIGH);
  delay(config.onDurationMinute * 60000); 
  digitalWrite(config.pin, LOW);
  Serial.print("Turning OFF ");
  Serial.println(config.name);
}

void AlarmEvent4()
{
  struct RelayConfig config = relayConfigs[3];
  Serial.print("Turning ON ");
  Serial.println(config.name);
  digitalWrite(config.pin, HIGH);
  delay(config.onDurationMinute * 60000); 
  digitalWrite(config.pin, LOW);
  Serial.print("Turning OFF ");
  Serial.println(config.name);
}

void setup()
{
  Serial.begin(9600);

  if (!rtc.begin())
  {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1)
      delay(10);
  }
  Serial.println("RTC OK");

  if (rtc.lostPower())
  {
    Serial.println("RTC lost power, setting the time");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  setSyncProvider(syncProvider);

  for (int i = 0; i < 4; i++)
  {
    pinMode(relayConfigs[i].pin, OUTPUT);
  }

  Alarm.alarmRepeat(relayConfigs[0].onHour, relayConfigs[0].onMinute, 0, AlarmEvent1);
  Alarm.alarmRepeat(relayConfigs[1].onHour, relayConfigs[1].onMinute, 0, AlarmEvent2);
  Alarm.alarmRepeat(relayConfigs[2].onHour, relayConfigs[2].onMinute, 0, AlarmEvent3);
  Alarm.alarmRepeat(relayConfigs[3].onHour, relayConfigs[3].onMinute, 0, AlarmEvent4);
}



void loop()
{
  Alarm.delay(1000);
  Serial.print("Current time: ");
  Serial.println(rtc.now().timestamp());
}
