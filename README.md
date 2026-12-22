# Smart Solar Panel

Arduino code for a solar panel that turns to follow the sun, using one servo motor.

It doesn't need light sensors. The sun's path is predictable, so the full version reads the time from a clock module and works out the angle from that.

## Two versions

Both are in `src/main.cpp`.

| Version | What it does | Status |
|---|---|---|
| **Demo** | Sweeps the panel through seven angles, 0.8 seconds apart, to show the movement | Active |
| **Real use** | Turns the panel from 0° at 6 am to 180° at 6 pm, updating every 10 minutes, then returns to 0° at night | Commented out |

To use the real version, uncomment the top block and comment out the demo block below it.

## Parts

- Arduino Uno
- Servo motor
- DS3231 clock module (real version only)

## Wiring

| Part | Arduino Uno |
|---|---|
| Servo signal | Pin 9 |
| DS3231 SDA | A4 |
| DS3231 SCL | A5 |

Power both from 5V and connect all the grounds together. A larger servo should have its own 5V supply.

## Upload it

You need [PlatformIO](https://platformio.org/install), which installs the libraries for you.

```bash
git clone https://github.com/Anasarfeen123/Smart-Solar-Panel.git
cd Smart-Solar-Panel
pio run --target upload
pio device monitor
```

The monitor prints each angle as the panel moves.

**First time with the clock module:** uncomment the `rtc.adjust(...)` line, upload once to set the time, then comment it out and upload again. Otherwise the clock resets to that same time at every restart.
