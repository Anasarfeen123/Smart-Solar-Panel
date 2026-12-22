// Works out where the sun is from the date and time, so no light sensors are needed.
// Plain C++ with no Arduino parts, so it can also be tested on a computer.
// An Uno only has 32-bit floats. Whole days and minutes are kept apart so nothing gets rounded away.
#pragma once
#include <math.h>

struct Sun {
  float height;  // degrees above the horizon
  float turn;    // how far the panel turns to face it: -90 east, 0 flat, 90 west
};

const float RAD = 0.01745329252f;

// Whole days since 1 January 2000
inline long daysSince2000(int year, int month, int day) {
  if (month < 3) { year--; month += 12; }
  return 365L * year + year / 4 - year / 100 + year / 400 + (153L * (month - 3) + 2) / 5 + day - 730426L;
}

// minutes: local time, counted from midnight
inline Sun findSun(long day, float minutes, float latitude, float longitude, int utcOffset) {
  float n = day - 0.5f + (minutes - utcOffset) / 1440.0f;
  float mean = fmod(280.460f + 0.9856474f * n, 360.0f);
  float g = fmod(357.528f + 0.9856003f * n, 360.0f) * RAD;
  float along = (mean + 1.915f * sin(g) + 0.020f * sin(2 * g)) * RAD;
  float tilt = 23.439f * RAD;
  float declination = asin(sin(tilt) * sin(along));
  float ascension = atan2(cos(tilt) * sin(along), cos(along)) / RAD;
  float early = mean - ascension;  // how far the sun runs ahead of the clock, in degrees
  while (early > 180) early -= 360;
  while (early < -180) early += 360;

  float hour = ((minutes - utcOffset - 720) / 4.0f + longitude + early) * RAD;
  float lat = latitude * RAD;
  float up = sin(lat) * sin(declination) + cos(lat) * cos(declination) * cos(hour);
  float west = cos(declination) * sin(hour);
  return { (float)(asin(up) / RAD), (float)(atan2(west, up) / RAD) };
}

// The servo's middle, 90, is the panel lying flat
inline int servoFor(float turn) {
  int angle = (int)floor(90.5f + turn);
  return angle < 0 ? 0 : angle > 180 ? 180 : angle;
}

// At night the panel waits at 0, facing east, ready for sunrise
inline int servoAt(Sun sun) { return sun.height > 0 ? servoFor(sun.turn) : 0; }
