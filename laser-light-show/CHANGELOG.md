# Changelog

All notable changes to the Dual Laser Turret Light Show project.

## [2.0.0] - 2025-11-27

### Added
- 14 different light shows
- Realistic Pong game with physics (spin, speed progression, AI paddle)
- Button-controlled show switching during playback
- 30-second alignment sequence with button controls
- Heart pattern (Show 7)
- Cage Circle pattern (Show 8)
- Small/Large circle patterns (Shows 9-10)
- Small/Large square patterns (Shows 11-12)
- Flashing Shapes extravaganza (Show 13)
- Dramatic flashing effects throughout all shows
- 95% projection area utilization

### Changed
- Alignment time extended from 15s to 30s
- Increased movement range for larger patterns
- Faster servo movements for more dramatic effect
- Lasers active 80% of time during alignment (was 50%)

### Fixed
- Button detection during alignment sequence
- Servo jitter on rapid direction changes
- Pong ball physics for realistic bouncing

## [1.5.0] - 2025-11-20

### Added
- Button controls for show switching
- 8 themed show categories
- Letter drawing patterns (H, O, I, L, A, S, X)
- Shape patterns (star, square, triangle, circle)
- Chase and spiral patterns
- Serial debug output

### Changed
- Pin assignments optimized for Arduino Nano
- Reduced alignment time from 25s to 15s

## [1.0.0] - 2025-11-18

### Added
- Initial dual laser system
- 4 SG90 servo support
- Basic geometric patterns
- 5-minute looping show
- External power supply support
- Wiring diagrams (HTML)

### Hardware
- Left turret: twin beam laser
- Right turret: single beam laser
- Pin configuration established:
  - D9: Left Pan
  - D10: Left Tilt
  - D11: Right Pan
  - D6: Right Tilt
  - D7: Left Laser
  - D8: Right Laser

## [0.5.0] - 2025-11-14

### Added
- Single laser calibration prototype
- Manual alignment concept
- Basic servo testing code

---

## Roadmap

### Planned Features
- [ ] Music synchronization
- [ ] Bluetooth/WiFi remote control
- [ ] Custom pattern creator
- [ ] EEPROM pattern storage
- [ ] Multiple color laser support
- [ ] DMX integration

### Under Consideration
- IR remote control support
- OLED display for pattern info
- Automatic ceiling detection
- Mobile app control
