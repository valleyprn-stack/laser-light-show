# Bill of Materials (BOM)

Complete parts list for the Dual Laser Turret Light Show project.

## Electronics

| Component | Quantity | Specifications | Est. Cost | Notes |
|-----------|----------|---------------|-----------|-------|
| Arduino Nano | 1 | ATmega328P, 16MHz | $3-20 | Clone or official |
| SG90 Micro Servo | 4 | 9g, 180°, 600°/sec | $2 each | NOT MG996R |
| Laser Module | 2 | 5mW, 650nm red | $3 each | One twin-beam, one single |
| Momentary Push Button | 2 | NO (Normally Open) | $0.50 each | Any size |
| Power Supply | 1 | 5V DC, 2A+ | $5-10 | Wall adapter or buck converter |

### Subtotal Electronics: ~$25-40

## Passive Components

| Component | Quantity | Specifications | Est. Cost | Notes |
|-----------|----------|---------------|-----------|-------|
| Breadboard | 1 | 400+ tie points | $3 | Half-size minimum |
| Jumper Wires | 20+ | Male-Male | $3 | Various colors |
| USB Cable | 1 | Mini-USB or Micro-USB | $2 | For Arduino programming |
| DC Barrel Jack | 1 | 2.1mm (optional) | $1 | For power supply |

### Subtotal Passives: ~$9

## Mechanical

| Component | Quantity | Specifications | Est. Cost | Notes |
|-----------|----------|---------------|-----------|-------|
| Pan/Tilt Bracket | 2 | SG90 compatible | $5-10 each | 3D printed or purchased |
| Base Mount | 1 | Stable platform | $3 | 3D printed or wood |
| Mounting Hardware | - | M2/M3 screws, nuts | $3 | Various sizes |
| Project Enclosure | 1 | Optional | $5-15 | For finished look |

### Subtotal Mechanical: ~$20-40

## Total Estimated Cost: $55-90

---

## Recommended Sources

### US Suppliers
- **Amazon** - Arduino, servos, breadboards
- **Adafruit** - Quality components, good documentation
- **SparkFun** - Arduino, sensors, tutorials
- **AliExpress** - Budget components (longer shipping)
- **Thingiverse** - 3D printable pan/tilt brackets

### Specific Product Recommendations

**Arduino Nano**
- Official: Arduino Nano Every
- Clone: Any ATmega328P based Nano

**SG90 Servos**
- Tower Pro SG90 (original)
- Any 9g micro servo with similar specs

**Laser Modules**
- 5mW 650nm laser diode modules
- Look for modules with driver board included

**Power Supply**
- 5V 2A USB wall adapter
- Or: 5V buck converter if using higher voltage source

---

## Optional Upgrades

| Component | Purpose | Est. Cost |
|-----------|---------|-----------|
| Capacitors (470-1000µF) | Smooth power delivery | $1 |
| Heat shrink tubing | Clean wire management | $3 |
| Proto board | Permanent circuit | $2 |
| Potentiometers | Manual speed/range control | $2 |
| OLED Display | Show current pattern info | $5 |
| IR Remote + Receiver | Wireless control | $5 |

---

## 3D Printing Requirements

If printing your own brackets:

**Material**: PLA or PETG
**Infill**: 20-30%
**Layer Height**: 0.2mm
**Supports**: Yes, for overhangs

**Recommended Files** (search Thingiverse):
- "SG90 pan tilt bracket"
- "Servo laser mount"
- "Mini pan tilt mechanism"

---

## Tools Required

| Tool | Purpose |
|------|---------|
| Soldering iron | Optional, for permanent connections |
| Wire strippers | Preparing jumper wires |
| Small screwdriver | Servo horn attachment |
| Multimeter | Troubleshooting (recommended) |
| Computer | Arduino IDE for programming |

---

## Safety Equipment

| Item | Purpose |
|------|---------|
| Safety glasses | Laser protection during testing |
| Laser warning signs | If in shared space |

---

## Where to Save Money

1. **Buy servo packs** - 10-packs much cheaper per unit
2. **Clone Arduinos** - Work identically for ~$3
3. **AliExpress** - 2-4 week shipping but much cheaper
4. **3D print brackets** - If you have access to a printer
5. **Salvage components** - Old electronics often have usable parts
