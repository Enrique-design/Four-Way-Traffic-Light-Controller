# Four-Way Traffic Light Controller with Pedestrian Crossing

An Arduino-based educational prototype that models a four-way intersection with a pedestrian crossing request system.

## Overview

The controller manages traffic signals for the north, south, east and west approaches. A pedestrian push button records a crossing request, which is served only after the vehicle signals reach an all-red clearance phase.

## Features

- Four-way traffic signal sequencing (north/south and east/west phases)
- Separate red, yellow and green LEDs for each approach
- Pedestrian WALK and DON'T WALK indicators
- Push-button pedestrian request using the Arduino's internal pull-up resistor
- 50 ms software debouncing to reduce false button triggers
- Non-blocking timing with `millis()` so the button remains responsive
- State-machine control with all-red clearance before pedestrian crossing

## Hardware

- Arduino Uno
- 12 traffic LEDs (red, yellow and green for each of four approaches)
- 2 pedestrian indicator LEDs (WALK and DON'T WALK)
- 1 push button
- 220 Ω current-limiting resistors for traffic LEDs
- Breadboard and jumper wires

## Pin Mapping

| Component | Arduino pin |
|---|---:|
| North red / yellow / green | 2 / 3 / 4 |
| South red / yellow / green | 5 / 6 / 7 |
| East red / yellow / green | 8 / 9 / 10 |
| West red / yellow / green | 11 / 12 / 13 |
| Pedestrian request button | A0 |
| WALK LED | A1 |
| DON'T WALK LED | A2 |

The pedestrian button is configured with `INPUT_PULLUP`, so a pressed button is read as `LOW`.

## Timing Configuration

The values in the sketch are easy to adjust:

| Phase | Duration |
|---|---:|
| Green | 7 seconds |
| Yellow | 2 seconds |
| All-red clearance | 2 seconds |
| WALK | 5 seconds |
| DON'T WALK | 2 seconds |
| Button debounce | 50 milliseconds |

## Run the Simulation / Build

1. Open the [Tinkercad circuit](https://www.tinkercad.com/things/imgxT57sgXJ-amazing-densor-kieran).
2. Open the sketch in the Arduino editor or open `src/FourWayTrafficLightController.ino` in the Arduino IDE.
3. Select **Arduino Uno** as the board.
4. Connect the components according to `docs/circuit-diagram.png`.
5. Compile and run the simulation.

## Project Structure

```text
Four-Way-Traffic-Light-Controller/
├── docs/
│   └── circuit-diagram.png
├── src/
│   └── FourWayTrafficLightController.ino
├── .gitignore
└── README.md
```

## Learning Outcomes

This project demonstrates embedded C++ programming, digital input/output, state-machine design, non-blocking timing, button debouncing and basic hardware interfacing.

## Scope and Safety

This is an educational prototype and simulation, not a certified traffic-control system. It must not be used to control real-world road traffic or pedestrian crossings.
