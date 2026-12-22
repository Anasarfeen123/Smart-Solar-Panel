#include <Arduino.h>
#include <Servo.h>
#include "settings.h"
#include "sun.h"

Servo servoMotor;
int angleNow = 90;

// One degree at a time, so the panel doesn't jerk
void moveToAngle(int angle) {
  while (angleNow != angle) {
    angleNow += angle > angleNow ? 1 : -1;
    servoMotor.write(angleNow);
    delay(20);
  }
}

#ifdef DEMO
//========================== DEMO: sweeps through seven angles ==========================

int rawAngles[] = { -40, -20, 0, 20, 40, 60, 80 };
const int totalAngles = 7;

void setup() {
  Serial.begin(9600);
  servoMotor.write(angleNow);
  servoMotor.attach(SERVO_PIN);
  Serial.println(F("FAST DEMO: Solar Tracker (Mapped Angles)"));
}

void loop() {
  for (int i = 0; i < totalAngles; i++) {
    int servoAngle = servoFor(rawAngles[i]);
    moveToAngle(servoAngle);
    Serial.print(F("Raw: "));
    Serial.print(rawAngles[i]);
    Serial.print(F(", servo: "));
    Serial.println(servoAngle);
    delay(800);
  }
  delay(500);
}

#else
//========================== REAL USE: follows the sun by the clock ==========================

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

void printTwo(int n) {
  if (n < 10) Serial.print('0');
  Serial.print(n);
}

void setup() {
  Serial.begin(9600);
  servoMotor.write(angleNow);
  servoMotor.attach(SERVO_PIN);

  while (!rtc.begin()) {
    Serial.println(F("Can't find the clock module. Check SDA is on A4 and SCL is on A5."));
    delay(5000);
  }
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    Serial.println(F("The clock had stopped, so it's now set to when this code was built."));
    Serial.println(F("If that wasn't just now, upload again with the clock's battery out."));
  }
  Serial.println(F("Solar tracker ready"));
}

void loop() {
  DateTime now = rtc.now();
  long day = daysSince2000(now.year(), now.month(), now.day());
  Sun sun = findSun(day, now.hour() * 60 + now.minute(), LATITUDE, LONGITUDE, UTC_OFFSET);
  int angle = servoAt(sun);
  moveToAngle(angle);

  printTwo(now.hour());
  Serial.print(':');
  printTwo(now.minute());
  if (sun.height > 0) {
    Serial.print(F(" sun "));
    Serial.print(sun.height, 0);
    Serial.print(F(" up, servo "));
    Serial.println(angle);
  } else {
    Serial.println(F(" night, servo 0"));
  }
  delay(MINUTES_BETWEEN_MOVES * 60000UL);
}
#endif
