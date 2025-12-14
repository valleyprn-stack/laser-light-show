# Dual Laser Turret Light Show 🔴🔴

A dual laser pan/tilt light show system featuring animated patterns, shapes, and interactive games projected onto ceilings and walls. Built with Arduino Nano and SG90 micro servos.

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/platform-Arduino-brightgreen.svg)
![Status](https://img.shields.io/badge/status-Active-success.svg)

## 🎯 Features

- **14 Different Light Shows** - From geometric shapes to an interactive Pong game
- **30-Second Button-Controlled Alignment** - Precision positioning at startup
- **Dual Turret System** - Left turret (twin beam) + Right turret (single beam)
- **Realistic Physics** - Pong game with spin, speed progression, and AI paddle
- **Dramatic Effects** - Frequent flashing throughout all shows
- **Large Projection Area** - Uses 95% of servo range for maximum impact

## 📹 Demo

*Add your project photos and videos here!*

```
images/
├── setup.jpg
├── projection.jpg
└── demo.mp4
```

## 🔧 Hardware Requirements

### Components
| Component | Quantity | Notes |
|-----------|----------|-------|
| Arduino Nano | 1 | Or Arduino Uno |
| SG90 Micro Servo | 4 | 600°/sec speed recommended |
| Laser Module | 2 | Left: twin beam, Right: single beam |
| Momentary Push Button | 2 | For alignment and show control |
| External Power Supply | 1 | 5V 2A+ capacity |
| Pan/Tilt Bracket | 2 | 3D printed or purchased |
| Breadboard | 1 | For power distribution |
| Jumper Wires | ~20 | Various colors |

### Why SG90 Over MG996R?
- **Speed**: SG90 = 600°/sec vs MG996R = 350°/sec
- **Weight**: Lighter = less inertia for faster pattern changes
- **Power**: Lower current draw

## 📐 Wiring Diagram

```
╔══════════════════════════════════════════════════════╗
║     DUAL LASER TURRET - ARDUINO PINOUT DIAGRAM       ║
╚══════════════════════════════════════════════════════╝

┌─────────────────────────────────────────────────────┐
│  BUTTONS                                             │
├─────────────────────────────────────────────────────┤
│  D2   →  Left Button (white wire) to GND            │
│  D3   →  Right Button (grey wire) to GND            │
└─────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────┐
│  LEFT TURRET (Twin Beam Laser)                      │
├─────────────────────────────────────────────────────┤
│  D9   →  Left Pan Servo (signal wire)               │
│  D10  →  Left Tilt Servo (signal wire)              │
│  D7   →  Left Laser Module (+)                      │
└─────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────┐
│  RIGHT TURRET (Single Beam Laser)                   │
├─────────────────────────────────────────────────────┤
│  D11  →  Right Pan Servo (signal wire)              │
│  D6   →  Right Tilt Servo (signal wire)             │
│  D8   →  Right Laser Module (+)                     │
└─────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────┐
│  SERVO POWER - ⚠️ CRITICAL ⚠️                        │
├─────────────────────────────────────────────────────┤
│  All 4 Servo RED wires:                             │
│    → External 5V Power Supply (+)                   │
│                                                      │
│  All 4 Servo BROWN/BLACK wires:                     │
│    → External 5V Power Supply (-)                   │
│    → AND Arduino GND (common ground!)               │
│                                                      │
│  ⚠️ DO NOT use Arduino 5V for servos!               │
│  ⚠️ MUST connect external (-) to Arduino GND!       │
└─────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────┐
│  LASER POWER                                         │
├─────────────────────────────────────────────────────┤
│  Both Laser (-) wires  →  Arduino GND               │
│  Left Laser (+)  →  D7                              │
│  Right Laser (+) →  D8                              │
└─────────────────────────────────────────────────────┘
```

### Quick Pin Reference

| Pin | Function |
|-----|----------|
| D2 | Left Button (white) |
| D3 | Right Button (grey) |
| D6 | Right Tilt Servo |
| D7 | Left Laser (+) |
| D8 | Right Laser (+) |
| D9 | Left Pan Servo |
| D10 | Left Tilt Servo |
| D11 | Right Pan Servo |
| GND | All grounds |

## 🚀 Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/laser-light-show.git
   ```

2. **Open in Arduino IDE**
   - Open `src/laser_light_show.ino`

3. **Install dependencies**
   - Servo library (included with Arduino IDE)

4. **Upload to Arduino**
   - Select "Arduino Nano" (or your board)
   - Select correct COM port
   - Click Upload

## 🎮 Usage

### Alignment Sequence (30 seconds at startup)

When powered on, the lasers will blink with increasing speed for 30 seconds:

| Button | Tap | Hold |
|--------|-----|------|
| Left (white) | Move right laser LEFT | Move right laser RIGHT continuously |
| Right (grey) | Move right laser UP | Move right laser DOWN continuously |

**Goal**: Position the single right laser dot between the twin left laser dots.

### During Shows

| Button | Action |
|--------|--------|
| Left (white) | Previous show |
| Right (grey) | Next show |

Lasers blink 2x to confirm show change.

## 📺 Available Shows

| # | Show Name | Duration | Description |
|---|-----------|----------|-------------|
| 0 | Chasing Beams | 25s | Twin lasers chase single in figure-8 |
| 1 | Spirograph | 30s | Expanding/contracting circles |
| 2 | Plus Sign (+) | 25s | Vertical and horizontal lines |
| 3 | Minus Sign (-) | 25s | Horizontal line sweep |
| 4 | **Pong Game** | 60s | Twin = paddle, single = ball with AI |
| 5 | Slow Chase Wide | 30s | Gentle patterns, full area |
| 6 | Nested Squares | 30s | Large square with smaller inside |
| 7 | Heart | 25s | Single laser draws heart |
| 8 | Cage Circle | 30s | Single orbits around twin |
| 9 | Small Circle | 25s | Tight focused circle |
| 10 | Large Circle | 25s | Maximum size circle |
| 11 | Small Square | 25s | Tight square with corner flashes |
| 12 | Large Square | 25s | Maximum size square |
| 13 | Flashing Shapes | 30s | Triangle, X, zigzag, spiral, diamond |

## ⚡ Power Considerations

**CRITICAL**: Four SG90 servos can draw ~1A when moving simultaneously.

- ❌ **DO NOT** power servos from Arduino 5V pin (500mA max)
- ✅ **DO** use external 5V 2A+ power supply
- ✅ **DO** connect external power ground to Arduino GND

### Symptoms of Power Issues
- Erratic servo behavior
- Servos moving randomly
- Arduino resetting during operation
- "Brown out" resets

## 🔨 3D Printed Parts

Pan/tilt brackets can be sourced from Thingiverse. Recommended parts:
- Base mount
- Pan-to-tilt bracket
- Laser holder

Or design your own in Tinkercad!

## 📁 Project Structure

```
laser-light-show/
├── src/
│   └── laser_light_show.ino    # Main Arduino code
├── docs/
│   ├── WIRING.md               # Detailed wiring guide
│   └── TROUBLESHOOTING.md      # Common issues & fixes
├── hardware/
│   └── BOM.md                  # Bill of materials
├── images/                     # Your project photos
├── README.md                   # This file
├── LICENSE                     # MIT License
└── CHANGELOG.md                # Version history
```

## 🐛 Troubleshooting

### Servos Not Moving
1. Check external power supply connected
2. Verify common ground between power supply and Arduino
3. Confirm signal wires on correct pins (D6, D9, D10, D11)

### Buttons Not Working
1. Verify buttons connected to D2 and D3
2. Verify other side of buttons connected to GND
3. Try swapping button wires

### Lasers Not Lighting
1. Check polarity (+ to D7/D8, - to GND)
2. Test laser modules independently

### Erratic Behavior
1. Add external power supply (5V 2A+)
2. Check all ground connections
3. Verify wire connections are secure

## 🤝 Contributing

Contributions welcome! Feel free to:
- Add new show patterns
- Improve existing animations
- Fix bugs
- Improve documentation

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Built with Claude AI assistance
- SG90 servo specifications from Tower Pro
- Arduino community resources

## ⚠️ Safety Warning

**LASER SAFETY**
- Never look directly into laser beams
- Never point lasers at people, animals, or aircraft
- Keep lasers away from reflective surfaces at eye level
- Supervise children when operating
- Check local regulations regarding laser use

---

*Made with ❤️ and lasers*
