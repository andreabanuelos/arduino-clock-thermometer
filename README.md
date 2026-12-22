# Arduino clock & thermometer

![simulation](https://github.com/andreabanuelos/arduino-clock-thermometer/actions/workflows/simulation.yml/badge.svg)
![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D)
![C++](https://img.shields.io/badge/C%2B%2B-Arduino-blue)

An adjustable clock and thermometer for **Arduino UNO** with a 16x2 LCD shield
and an **LM35** temperature sensor, controlled with five buttons through a menu.
Everything runs without `delay()`: the clock, the button reading, the blinking
cursor and the temperature updates are all timed with `millis()`, so the board
never stops responding.

Lab project at **UPV/EHU** (Computer Engineering, 1st year, 2025/26),
built and tested in Tinkercad. The interface text is in Basque.

<p align="center"><img src="docs/lcd-screens.png" alt="The five LCD screens" width="640"></p>

## How it works

| Screen | Buttons |
| --- | --- |
| **Cover** — project title and authors | `3` open the menu |
| **Menu** — clock or temperature | `1` clock · `2` temperature · `5` back |
| **Clock** — `HH:MM:SS`, counts while the screen is open | `1` adjust · `5` back |
| **Adjust** — the selected field blinks every 400 ms | `1` + · `2` − · `3` next field · `4` OK |
| **Temperature** — LM35 reading, updated every second | `5` back |

**Temperature**: the LM35 outputs 10 mV/°C. The ADC gives a value from 0 to 1023
for 0–5 V, so `°C = analogRead(A5) × 5.0 / 1023.0 × 100`.

**Buttons**: a button only counts on the moment it is pressed (edge detection),
so holding it down doesn't repeat the action.

## Hardware

| Part | Pins |
| --- | --- |
| Arduino UNO | |
| LCD shield 16x2 (HD44780) | RS 7 · E 6 · D4 5 · D5 4 · D6 3 · D7 2 · backlight 9 |
| 5 buttons | Tinkercad: A0–A4 (one each) · real shield: all on A0 |
| LM35 sensor | A5 |

The sketch works in both setups: keep `#define SIMULATOR` for Tinkercad, or
comment it out for the real shield, where the buttons share A0 through a resistor ladder.

## Run it

- **Arduino IDE**: open `erloju_tenp/erloju_tenp.ino` and upload it to the board.
- **On your computer** (no board needed):

  ```bash
  make test
  ```

  This compiles the sketch against a fake LCD, clock and buttons
  (`test/`) and checks every screen:

  ```
  PASS cover on start-up                  | ERLOJU - TENP  |Andrea eta Nahia|
  PASS clock counts seconds               |KRONO   00:00:03|1:doitu 5:atzera|
  PASS + + > - OK sets 02:59:03           |KRONO   02:59:03|1:doitu 5:atzera|
  PASS LM35 reading shown in C            |TENP  23.0*C    |5: ATZERA       |
  ...
  ```

## Authors

Andrea Bañuelos and Nahia Hormaza.

Pin mapping and LCD set-up are based on the *LCD Shield for Arduino 16x2* test
sketch by Mirko Prosseda (Microbot).

## Changes after the course

- Fixed a bug where the clock jumped forward when you came back from the menu
  (it caught up on all the time spent on other screens).
- Board/simulator button reading moved behind a `#define` instead of commented-out code.
- Removed unused variables and leftover template code; repeated code moved into small functions.
- Added the PC simulation test and a GitHub Actions workflow.
