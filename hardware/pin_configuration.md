# Pin configuration (from supplied Arduino firmware)

| Signal | Arduino Uno pin |
|---|---|
| L298N IN1 / IN2 / ENA | D3 / D4 / D5 |
| L298N IN3 / IN4 / ENB | D6 / D7 / D9 |
| Front TRIG / ECHO | D8 / D10 |
| Right TRIG / ECHO | A0 / A1 |
| Left TRIG / ECHO | A2 / A3 |

Use common ground, 5 V sensor power and a motor supply appropriate for the motors and driver. Verify module power jumper settings. The supplied schematic appears to use L293D and is retained as a simulation reference, not a verified wiring diagram.
