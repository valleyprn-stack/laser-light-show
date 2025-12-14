# Wiring Guide

Complete wiring instructions for the Dual Laser Turret Light Show.

## Overview

This project uses:
- 4 SG90 micro servos (2 per turret)
- 2 laser modules
- 2 momentary push buttons
- External 5V power supply

## Arduino Nano Pinout

### Digital Pins Used

| Pin | Function | Wire Color (typical) |
|-----|----------|---------------------|
| D2 | Left Button | White |
| D3 | Right Button | Grey |
| D6 | Right Tilt Servo | Orange/Yellow |
| D7 | Left Laser (+) | Red |
| D8 | Right Laser (+) | Red |
| D9 | Left Pan Servo | Orange/Yellow |
| D10 | Left Tilt Servo | Orange/Yellow |
| D11 | Right Pan Servo | Orange/Yellow |
| GND | All grounds | Black/Brown |

## Step-by-Step Wiring

### 1. Power Supply Setup

**CRITICAL: Never power servos from Arduino's 5V pin!**

1. Connect external 5V power supply (+) to breadboard power rail
2. Connect external 5V power supply (-) to breadboard ground rail
3. Connect Arduino GND to breadboard ground rail (COMMON GROUND)

### 2. Servo Wiring

Each SG90 servo has 3 wires:
- **Brown/Black**: Ground
- **Red**: 5V Power
- **Orange/Yellow**: Signal

**Left Pan Servo (D9)**
```
Brown  → Breadboard GND rail
Red    → Breadboard 5V rail
Orange → Arduino D9
```

**Left Tilt Servo (D10)**
```
Brown  → Breadboard GND rail
Red    → Breadboard 5V rail
Orange → Arduino D10
```

**Right Pan Servo (D11)**
```
Brown  → Breadboard GND rail
Red    → Breadboard 5V rail
Orange → Arduino D11
```

**Right Tilt Servo (D6)**
```
Brown  → Breadboard GND rail
Red    → Breadboard 5V rail
Orange → Arduino D6
```

### 3. Laser Module Wiring

**Left Laser (D7)**
```
(+) → Arduino D7
(-) → Arduino GND
```

**Right Laser (D8)**
```
(+) → Arduino D8
(-) → Arduino GND
```

### 4. Button Wiring

Buttons use internal pullup resistors (no external resistors needed).

**Left Button (D2)**
```
One side  → Arduino D2
Other side → Arduino GND
```

**Right Button (D3)**
```
One side  → Arduino D3
Other side → Arduino GND
```

## Visual Diagram

```
                    ARDUINO NANO
                   ┌─────────────┐
                   │   D13  D12  │
        Right Pan ←│   D11  D10 │→ Left Tilt
       Left Laser ←│   D7   D9  │→ Left Pan
      Right Laser ←│   D8   D6  │→ Right Tilt
                   │   D5   D5  │
                   │   D4   D4  │
      Right Button→│   D3   D3  │
       Left Button→│   D2   D2  │
                   │   GND  GND │→ Common Ground
                   │   RST  RST │
                   │   RX0  TX1 │
                   │   5V   VIN │
                   │   A7   A0  │
                   │   A6   A1  │
                   │   A5   A2  │
                   │   A4   A3  │
                   │   3V3  REF │
                   └─────────────┘

         BREADBOARD POWER RAILS
    ┌──────────────────────────────┐
    │  + + + + + + + + + + + + + + │← External 5V (+)
    │  - - - - - - - - - - - - - - │← External 5V (-) + Arduino GND
    │                              │
    │  Servo RED wires → (+) rail  │
    │  Servo BRN wires → (-) rail  │
    └──────────────────────────────┘
```

## Common Ground Explained

**Why is common ground critical?**

The Arduino and external power supply must share the same ground reference for proper signal communication. Without common ground:
- Servo signals may not be recognized
- Erratic behavior occurs
- Potential damage to components

**How to achieve common ground:**
1. Connect external power supply (-) to breadboard ground rail
2. Connect Arduino GND to same ground rail
3. All servo grounds go to this rail
4. All laser grounds can go to Arduino GND or the rail

## Power Budget

| Component | Current Draw |
|-----------|-------------|
| SG90 Servo (idle) | ~10mA |
| SG90 Servo (moving) | ~200-300mA |
| 4x Servos (all moving) | ~800mA-1.2A |
| Laser Module | ~30mA |
| Arduino Nano | ~50mA |
| **Total Maximum** | **~1.5A** |

**Recommended Power Supply**: 5V 2A (minimum)

## Troubleshooting Connections

### Test Each Component Individually

**Test Servos:**
```cpp
#include <Servo.h>
Servo testServo;

void setup() {
  testServo.attach(9);  // Change pin to test each servo
}

void loop() {
  testServo.write(45);
  delay(1000);
  testServo.write(135);
  delay(1000);
}
```

**Test Lasers:**
```cpp
void setup() {
  pinMode(7, OUTPUT);  // Left laser
  pinMode(8, OUTPUT);  // Right laser
}

void loop() {
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  delay(500);
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  delay(500);
}
```

**Test Buttons:**
```cpp
void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(2) == LOW) Serial.println("Left Button");
  if (digitalRead(3) == LOW) Serial.println("Right Button");
  delay(100);
}
```

## Wire Color Conventions

While not mandatory, following color conventions helps debugging:

| Color | Function |
|-------|----------|
| Red | Power (+5V) |
| Black/Brown | Ground |
| Orange/Yellow | Servo Signal |
| White | Left Button |
| Grey | Right Button |
| Other colors | Laser signals |
