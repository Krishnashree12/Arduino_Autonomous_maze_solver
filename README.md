# Autonomous Maze Solver Robot

Arduino-based mobile robot for autonomous maze navigation using ultrasonic distance sensing and PWM motor control.

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F) ![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)

## Overview
The robot measures distances in three directions and selects movements in real time without manual steering. The firmware uses a forward-first, left-priority reactive navigation algorithm.

![Robot prototype](images/robot_prototype.png)

## System architecture
```mermaid
flowchart LR
  S[Three HC-SR04 sensors] --> A[Arduino Uno]
  A --> D[L298N motor driver]
  D --> M[Two DC motors]
  A --> U[Serial monitor]
```

## Hardware
| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| HC-SR04 ultrasonic sensor | 3 |
| L298N motor driver | 1 |
| 300 RPM DC motor | 2 |
| Chassis, wheels, battery and wiring | As required |

See [pin configuration](hardware/pin_configuration.md) for firmware wiring. The supplied [simulation schematic](hardware/circuit_diagram.png) appears to use an L293D rather than the L298N described in the report; do not use it as an exact wiring guide.

## Navigation algorithm
1. Measure front, left and right distances.
2. If front distance exceeds 20 cm, move forward.
3. Otherwise stop and turn left if clear, or right if clear.
4. If all directions are blocked, reverse for 700 ms and reassess.

![Algorithm flowchart](images/algorithm_flowchart.png)

## Getting started
1. Install Arduino IDE and select Arduino Uno.
2. Wire the hardware using the pin configuration and common ground. Use a suitable motor supply; remove L298N enable jumpers when driving ENA/ENB with PWM.
3. Open `firmware/maze_solver/maze_solver.ino`, select the board and port, and upload.
4. Open Serial Monitor at 9600 baud. Test with wheels lifted first, then calibrate PWM and turn durations on the test surface.

## Experimental results
The project report describes multiple autonomous maze runs and an average sensor measurement error of ±2 cm. Raw measurements and run counts were not supplied. See [testing and results](docs/testing_and_results.md).

![Cardboard maze setup](images/maze_setup.png)

## Limitations and future work
- Timed turns depend on battery voltage and surface friction.
- Unequal motor speeds and sensor alignment affect navigation.
- The original firmware treats missing echoes as clear paths; improve timeout handling before unattended use.
- No rear obstacle sensor, explicit exit detection, or loop prevention is present in the supplied sketch.
- The report mentions Flood-Fill integration, but its source is not included. The supplied sketch does not guarantee a shortest path.
- Future improvements: encoder feedback, closed-loop motor control, sensor filtering and grid-based Flood-Fill mapping.

## Contributors
Akhshaiya S, Nivetha N and Krishnashree D — Department of Electronics and Communication Engineering, College of Engineering Guindy.

## Source and status
Firmware transcribed from pages 6–7 of the team project report. This repository package has not been compiled or hardware-tested independently. The original report is omitted to avoid publishing personal contact details without consent. Confirm team permission and licensing before public release.
