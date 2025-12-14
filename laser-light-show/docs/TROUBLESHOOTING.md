# Troubleshooting Guide

Common issues and solutions for the Dual Laser Turret Light Show.

## Servo Issues

### Servos Not Moving At All

**Symptoms:**
- No movement when powered on
- No sound from servos
- Lasers work but servos don't

**Solutions:**
1. **Check power supply**
   - Verify external 5V supply is connected
   - Check power supply is turned on
   - Measure voltage with multimeter (should be 4.8-5.2V)

2. **Check ground connection**
   - External power (-) MUST connect to Arduino GND
   - All servo grounds must connect to power supply ground

3. **Verify pin connections**
   - D9 = Left Pan
   - D10 = Left Tilt
   - D11 = Right Pan
   - D6 = Right Tilt
   - Signal wires are Orange/Yellow on SG90

4. **Test with simple code**
   ```cpp
   #include <Servo.h>
   Servo s;
   void setup() { s.attach(9); }
   void loop() { s.write(90); delay(1000); s.write(45); delay(1000); }
   ```

### Only Some Servos Moving

**Symptoms:**
- Some servos work, others don't
- Inconsistent behavior

**Solutions:**
1. Check individual wire connections
2. Swap a working servo with non-working to test servo vs wiring
3. Test each pin individually

### Erratic/Jittery Servo Movement

**Symptoms:**
- Servos shake or vibrate
- Random unexpected movements
- Servos reset to random positions

**Solutions:**
1. **Insufficient power** (most common)
   - Upgrade to 5V 2A+ power supply
   - Add capacitor (470µF-1000µF) across power rails

2. **Electrical noise**
   - Keep signal wires away from motor wires
   - Add 0.1µF capacitor near each servo

3. **Poor connections**
   - Check for loose jumper wires
   - Ensure breadboard contacts are secure

### Servos Moving Wrong Direction

**Solutions:**
- Swap pan/tilt servo connections
- Adjust code: change + to - for angle offsets

---

## Laser Issues

### Lasers Not Lighting

**Symptoms:**
- One or both lasers stay off
- No beam visible

**Solutions:**
1. Check polarity (+ to signal pin, - to GND)
2. Test laser directly with 3-5V power
3. Verify code has `pinMode(pin, OUTPUT)` and `digitalWrite(pin, HIGH)`
4. Check for burned out laser (replace if necessary)

### Lasers Dim

**Solutions:**
- Check ground connection
- Verify power supply voltage
- Some lasers need current-limiting resistor (check datasheet)

### Lasers Flickering Unexpectedly

**Solutions:**
- Check for loose connections
- Verify code logic isn't causing rapid on/off
- Add small capacitor across laser power

---

## Button Issues

### Buttons Not Responding

**Symptoms:**
- Pressing buttons does nothing
- Can't change shows
- Alignment controls don't work

**Solutions:**
1. **Check wiring**
   - One side to D2 (left) or D3 (right)
   - Other side to GND

2. **Verify code uses INPUT_PULLUP**
   ```cpp
   pinMode(2, INPUT_PULLUP);
   pinMode(3, INPUT_PULLUP);
   ```

3. **Test buttons with simple code**
   ```cpp
   void setup() {
     Serial.begin(9600);
     pinMode(2, INPUT_PULLUP);
   }
   void loop() {
     if (digitalRead(2) == LOW) {
       Serial.println("Button pressed!");
     }
     delay(100);
   }
   ```

4. **Try swapping button wires**
   - Some buttons have specific orientations

### Buttons Triggering Multiple Times

**Solutions:**
- This is handled in code with debounce delays
- If still happening, increase debounce delay in code
- Check for loose connections causing intermittent contact

### Buttons Work During Shows But Not Alignment

**Solutions:**
- The alignment function has different button detection
- Check Serial Monitor for debug output
- Ensure buttons aren't stuck/held down at startup

---

## Power Issues

### Arduino Keeps Resetting

**Symptoms:**
- Arduino restarts during operation
- "Brown out" when servos move
- Serial Monitor shows repeated startup messages

**Solutions:**
1. **Insufficient current**
   - Use external power supply for servos
   - Minimum 2A recommended

2. **Voltage drop**
   - Add large capacitor (1000µF) across power rails
   - Use shorter, thicker wires

3. **USB power only**
   - USB provides max 500mA
   - Must use external supply for 4 servos

### Everything Works Then Stops

**Solutions:**
- Check for overheating power supply
- Verify power supply rated for continuous load
- Check for thermal shutdown on voltage regulators

---

## Alignment Issues

### Can't Align Lasers

**Symptoms:**
- Dots don't line up
- Movement range too small
- Can't reach desired position

**Solutions:**
1. **Physical mount adjustment**
   - Adjust servo arm position on servo spline
   - Reposition pan/tilt brackets

2. **Software adjustment**
   - Modify CENTER value (default 90)
   - Increase PAN_RANGE and TILT_RANGE values

3. **Servo limits**
   - SG90 has ~180° range
   - Physical mount may limit further

### Alignment Doesn't Save

**Solutions:**
- Position is saved when 30-second countdown ends
- Don't move servos manually after alignment
- If issue persists, check basePan/baseTilt variable updates in code

---

## Pattern Issues

### Patterns Too Small

**Solutions:**
- Increase PAN_RANGE and TILT_RANGE in code
- Current default is 35 (uses 95% of servo range)
- Maximum safe value ~40

### Patterns Distorted

**Solutions:**
- Check servo mounting angles
- Verify both turrets have same distance to projection surface
- Adjust projection surface angle

### Pong Game Not Working Right

**Solutions:**
- Ball should start in center
- Paddle (twin laser) should track ball
- If ball doesn't bounce, check collision detection code

---

## Serial Monitor Debugging

### Useful Debug Commands

Add these to your code for troubleshooting:

```cpp
// In setup()
Serial.begin(9600);

// Print button states
Serial.print("Left: ");
Serial.print(digitalRead(BUTTON_LEFT));
Serial.print(" Right: ");
Serial.println(digitalRead(BUTTON_RIGHT));

// Print servo positions
Serial.print("Pan: ");
Serial.print(currentPanLeft);
Serial.print(" Tilt: ");
Serial.println(currentTiltLeft);
```

### Expected Serial Output

```
Dual Laser Light Show v2.0
==========================
ALIGNMENT MODE - 30 seconds
Use buttons to position right laser between left laser dots
Pan: 91
Pan: 92
Tilt: 89
Alignment complete!
Ready! Starting shows...
Playing Show 0
```

---

## Still Having Issues?

1. **Simplify** - Test one component at a time
2. **Check connections** - Loose wires are the #1 cause
3. **Power** - 90% of erratic behavior is power-related
4. **Serial Monitor** - Add debug prints to track execution
5. **Fresh upload** - Re-upload code after any changes

If problems persist, check that:
- Code compiled without errors
- Correct board selected (Arduino Nano)
- Correct processor selected (ATmega328P or ATmega328P Old Bootloader)
- Correct COM port selected
