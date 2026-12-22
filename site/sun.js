// The same sums as include/sun.h on the Arduino. A test checks that the two agree.
const RAD = Math.PI / 180, { sin, cos, asin, atan2, max } = Math;
export const daysSince2000 = (y, m, d) => Math.round((Date.UTC(y, m - 1, d) - Date.UTC(2000, 0, 1)) / 864e5);
export function findSun(day, minutes, { lat, lon, offset }) {
  const n = day - 0.5 + (minutes - offset) / 1440, mean = (280.46 + 0.9856474 * n) % 360, g = (357.528 + 0.9856003 * n) * RAD, along = (mean + 1.915 * sin(g) + 0.02 * sin(2 * g)) * RAD, tilt = 23.439 * RAD, dec = asin(sin(tilt) * sin(along));
  const early = ((mean - atan2(cos(tilt) * sin(along), cos(along)) / RAD + 540) % 360 + 360) % 360 - 180, hour = ((minutes - offset - 720) / 4 + lon + early) * RAD, la = lat * RAD;
  const up = sin(la) * sin(dec) + cos(la) * cos(dec) * cos(hour), west = cos(dec) * sin(hour), south = sin(la) * cos(dec) * cos(hour) - cos(la) * sin(dec);
  return { height: asin(up) / RAD, turn: atan2(west, up) / RAD, up, west, south };
}
export const servoFor = (turn) => max(0, Math.min(180, Math.floor(90.5 + turn)));
export const servoAt = (sun) => (sun.height > 0 ? servoFor(sun.turn) : 0);
/** The first version: 0 at 6:00 to 180 at 18:00, every day of the year. */
export const servoByClock = (minutes) => { const h = Math.floor(minutes / 60); return h >= 6 && h <= 18 ? Math.min(180, Math.trunc((Math.floor(minutes) - 360) * 180 / 720)) : 0; };
/** Sunrise and sunset in minutes, counting the edge of the sun and the bending of light, as almanacs do. */
export function daylight(day, place) {
  const lit = (m) => findSun(day, m, place).height > -0.833; let rise = null, set = null;
  for (let m = 1; m <= 1440; m++) { if (lit(m) && !lit(m - 1)) rise = m; if (!lit(m) && lit(m - 1)) set = m; }
  return { rise, set };
}

/* ---------- energy, for a cloudless sky ---------- */
/** Kilowatts from a panel rated 1 kW, facing the given way. Direct light uses Meinel's formula, plus a tenth more from the sky. */
export function power(sun, [west, south, up]) {
  if (sun.height <= 0) return 0; const air = 1 / (sun.up + 0.50572 * (sun.height + 6.07995) ** -1.6364), beam = 1.353 * 0.7 ** (air ** 0.678);
  return beam * max(0, sun.west * west + sun.south * south + sun.up * up) + 0.1 * beam * (1 + up) / 2;
}
export const facing = (servo) => { const t = (servo - 90) * RAD; return [sin(t), 0, cos(t)]; };
export const SETUPS = {
  sun: { name: 'Following the sun', face: (sun) => facing(servoAt(sun)) },
  clock: { name: 'First version, 6 to 6', face: (sun, m) => facing(servoByClock(m)) },
  tilted: { name: 'Fixed, tilted to the equator', face: (sun, m, { lat }) => [0, sin(lat * RAD), cos(lat * RAD)] },
  flat: { name: 'Fixed, lying flat', face: () => [0, 0, 1] },
};
/** Kilowatt-hours in a day. The panel moves every 10 minutes, as on the Arduino. */
export function energy(day, place) { const out = {}; for (const [id, s] of Object.entries(SETUPS)) { let sum = 0; for (let m = 0; m < 1440; m += 10) { const face = s.face(findSun(day, m, place), m, place); sum += power(findSun(day, m + 5, place), face) / 6; } out[id] = sum; } return out; }
export function yearly(year, place) { const total = {}; let n = 0; for (let d = daysSince2000(year, 1, 1); n < 73; d += 5, n++) for (const [k, v] of Object.entries(energy(d, place))) total[k] = (total[k] || 0) + v * 5; return total; }
export const settings = ({ lat, lon, offset, name }) => `// Where the panel is. The simulator can write this file for you:
// https://anasarfeen123.github.io/Smart-Solar-Panel/
#pragma once

const float LATITUDE = ${lat.toFixed(2)};     // ${name}. South of the equator is negative
const float LONGITUDE = ${lon.toFixed(2)};    // West of Greenwich is negative
const int UTC_OFFSET = ${offset};       // Minutes ahead of UTC. India is 330

const int SERVO_PIN = 9;
const int MINUTES_BETWEEN_MOVES = 10;
`;
