// Prints what the Arduino would work out, for sun.test.mjs to compare
#include <cstdio>
#include "../include/sun.h"
int main() {
  float places[][3] = { { 13.08f, 80.27f, 330 }, { 34.08f, 74.8f, 330 }, { -33.87f, 151.21f, 600 }, { 40.71f, -74.01f, -300 } };
  for (int p = 0; p < 4; p++) for (int y = 2024; y <= 2040; y += 8) for (int m = 1; m <= 12; m++) for (int d = 1; d <= 28; d += 9) for (int t = 0; t < 1440; t += 50) {
    long n = daysSince2000(y, m, d); Sun s = findSun(n, t, places[p][0], places[p][1], (int)places[p][2]);
    printf("%d %d %d %d %d %ld %.4f %.4f %d\n", p, y, m, d, t, n, s.height, s.turn, servoAt(s));
  }
}
