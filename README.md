# RoboCap 🤖

Arduino robot sketch with L298N motor driver — forward, backward, left, right with **PWM speed control** and **serial command interface**.

## Wiring (L298N → Arduino Uno)

| L298N Pin | Arduino Pin | Notes           |
|-----------|-------------|-----------------|
| enA       | 6 (PWM)     | Motor A speed   |
| IN1       | 5           | Motor A dir     |
| IN2       | 4           | Motor A dir     |
| IN3       | 3           | Motor B dir     |
| IN4       | 2           | Motor B dir     |
| enB       | 9 (PWM)     | Motor B speed   |

> ⚠️ enA/enB **must** be on PWM pins for speed control to work.

## Serial Commands (9600 baud)

| Key | Action    |
|-----|-----------|
| F   | Forward   |
| B   | Backward  |
| L   | Turn Left |
| R   | Turn Right|
| S   | Stop      |
| 0–9 | Speed (0=slow → 9=fast) |

## What Changed (v2)
- Fixed enA/enB to proper PWM pins (6, 9)
- Added `setSpeed()` with PWM via `analogWrite()`
- Added serial control interface
- All movement functions accept optional duration param
- Removed unused LCD comment, cleaned up structure
