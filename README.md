# Autonomous Maze Solver Robot

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F) ![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)

Arduino-based autonomous maze navigation robot using three ultrasonic sensors, an Arduino Uno and PWM motor control.

## Project overview
The robot measures front, left and right distances to detect maze walls and independently choose a direction. The supplied firmware implements a **forward-first, left-priority wall-following** algorithm. This reactive method is not a shortest-path solver.

## System architecture
```mermaid
flowchart LR
  S["3 × HC-SR04 ultrasonic sensors"] --> A["Arduino Uno"]
  A --> D["L298N motor driver"]
  D --> M["2 × DC motors"]
  A --> U["Serial Monitor"]
```

## Hardware components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| HC-SR04 ultrasonic distance sensor | 3 |
| L298N dual H-bridge motor driver | 1 |
| 300 RPM DC motor | 2 |
| Chassis, wheels, battery and wiring | As needed |

See the [pin configuration](hardware/pin_configuration.md) for pin assignments. The original Proteus simulation image appears to show an L293D rather than the L298N described in the physical implementation. Treat that schematic as a simulation reference, not an exact wiring guide.

## Navigation algorithm

1. Measure distances to walls in front, left and right.
2. If front distance exceeds **20 cm**, move forward.
3. Otherwise, stop; turn left if there is space, or right if left is blocked.
4. If front and both sides are blocked, reverse for **700 ms**, then measure again.

```mermaid
flowchart TD
    A([Start]) --> B[Initialize pins and Serial]
    B --> C[Read front, left and right distances]
    C --> D{Front > 20 cm?}
    D -->|Yes| E[Move forward]
    D -->|No| F[Stop motors]
    F --> G{Left > 20 cm?}
    G -->|Yes| H[Turn left and move forward]
    G -->|No| I{Right > 20 cm?}
    I -->|Yes| J[Turn right and move forward]
    I -->|No| K[Reverse and stop]
    E --> C
    H --> C
    J --> C
    K --> C
```

## Getting started

1. Install Arduino IDE and select the **Arduino Uno** board.
2. Connect sensors and motor driver according to the [firmware pinout](hardware/pin_configuration.md). Use a suitable motor power supply and common ground. Remove enable jumpers if PWM controls the L298N enable inputs.
3. Open [`firmware/maze_solver/maze_solver.ino`](firmware/maze_solver/maze_solver.ino), compile and upload it.
4. Open Serial Monitor at **9600 baud** to observe sensor readings.
5. Test motors with the wheels lifted before attempting maze navigation. Calibrate motor PWM and timed-turn duration for your surface.

## Testing and results

The team project report describes autonomous runs through multiple maze layouts and an average ultrasonic distance error of approximately **±2 cm**. It does not provide raw measurements, sample counts or success percentages.

See [testing and results](docs/testing_and_results.md) for the documented observations, calibration settings and suggested checks.

## Practical challenges

- Unequal left and right motor speeds require PWM calibration (initially 180 and 160).
- Timed turns vary with battery voltage and surface friction.
- Fixed-angle ultrasonic sensors can give misleading distances when the robot drifts.
- The firmware treats a missing sensor echo as a far-away wall, which should be improved before unattended deployment.
- The current code has no explicit maze exit detection or loop-prevention.

## Future improvements

- Closed-loop motor control using wheel encoders
- Sensor filtering and safer timeout handling
- Maze mapping and grid-based Flood-Fill shortest-path planning

**Note:** Flood-Fill is mentioned in the written project report, but its source code was not included with the provided firmware. The code in this repository implements wall-following only.

## Contributors

Akhshaiya S, Nivetha N and Krishnashree D — Department of Electronics and Communication Engineering, College of Engineering Guindy.

## Project source and verification status

The Arduino firmware was transcribed from pages 6–7 of the student project report. The repository has not yet been independently compiled or hardware-tested. The original report is not uploaded because it includes personal contact details. Prototype, maze and simulation photos can be added to an `images/` folder after obtaining team permission.
