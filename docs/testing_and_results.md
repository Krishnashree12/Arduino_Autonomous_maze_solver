# Testing and results

## Reported observations
The team report (page 5) describes successful autonomous navigation in multiple maze configurations, sensor measurement error averaging ±2 cm, and inconsistent turning caused by friction, battery voltage, motor mismatch and sensor angles. No raw logs, sample counts or success-rate measurements were provided.

## Firmware calibration
- Left PWM: 180; right PWM: 160 (0–255 scale).
- Obstacle threshold: 20 cm; turn duration: 500 ms.
- Reverse duration: 700 ms; forward after turn: 300 ms.

## Suggested verification (not yet performed for this repository)
| Test | Expected behavior |
|---|---|
| Clear front | Forward |
| Blocked front, clear left | Left turn |
| Blocked front and left, clear right | Right turn |
| All three blocked | Reverse and reassess |
| Echo timeout | Original code returns 999; unsafe clear-path assumption to improve |

Test with wheels raised before running in an enclosed maze. Record actual distances, turn angles, collisions and completion times. No independent compile or hardware validation was performed when preparing this package.
