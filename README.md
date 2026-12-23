<div align="center">

# Smart Solar Panel

A solar panel that turns to follow the sun, with one servo and an Arduino Uno. It has no light sensors: it works out where the sun is from the date and time.

[![Try the simulator](https://img.shields.io/badge/Try%20the%20simulator-a84b00?style=for-the-badge)](https://anasarfeen123.github.io/Smart-Solar-Panel/)

[![Tests](https://github.com/Anasarfeen123/Smart-Solar-Panel/actions/workflows/arduino.yml/badge.svg)](https://github.com/Anasarfeen123/Smart-Solar-Panel/actions/workflows/arduino.yml) [![Licence: MIT](https://img.shields.io/badge/licence-MIT-59636e)](LICENSE)

![The simulator at 9 in the morning, with the panel tilted east to face the sun](docs/screenshot.png)

</div>

Drag through a day to watch the panel turn, see what the Arduino prints, and compare the energy with a fixed panel. It can also write the settings file for your place.

## Parts and wiring

| Part | Arduino Uno |
|---|---|
| Servo signal | Pin 9 |
| DS3231 clock SDA | A4 |
| DS3231 clock SCL | A5 |
| Servo and clock power | 5V and GND |

A large servo needs its own 5V supply. Join its ground to the Arduino's. The demo doesn't need the clock module.

## Upload it

You need [PlatformIO](https://platformio.org/install), which fetches the libraries for you.

1. Set your place in `include/settings.h`, or copy the settings from the simulator. It starts as Chennai.
2. Upload one of these:

```bash
git clone https://github.com/Anasarfeen123/Smart-Solar-Panel.git
cd Smart-Solar-Panel
pio run -e demo -t upload    # sweeps through seven angles
pio run -e real -t upload    # follows the sun
pio device monitor
```

The clock sets itself the first time, from your computer's time when the code was built. If its battery ever runs out, it says so in the monitor.

## How it works

- **Every 10 minutes** it reads the clock and works out the sun's position for your latitude and longitude.
- **It turns the panel** to face that way: 0° is east, 90° is flat and 180° is west. It moves one degree at a time, so the panel doesn't jerk.
- **At night** it waits at 0°, facing east, ready for sunrise.

The first version turned steadily from 0° at 6 am to 180° at 6 pm, all year. In the simulator that does nearly as well in Chennai. Following the real sun adds more in places like Guwahati, where the June sun rises at about 4:30.

## How sure is it?

- The tests check the sun's height and timing against known values, and check that the Arduino's code and the simulator agree.
- Both versions are built for an Uno on every change.
- **This version hasn't been run on a real panel yet.**
- The energy figures assume a cloudless sky and leave out the servo's own power, so real gains are smaller.

## How it's organised

| File | What it does |
|---|---|
| `src/main.cpp` | Reads the clock and moves the servo |
| `include/sun.h` | Works out where the sun is |
| `include/settings.h` | Your place, and the servo pin |
| `site/` | The simulator |

Run the tests with `npm test`. They need Node.js and `g++`.

## Credits

Made by Anas Arfeen. [MIT licensed](LICENSE). The font is Chakra Petch, under the SIL Open Font License.
