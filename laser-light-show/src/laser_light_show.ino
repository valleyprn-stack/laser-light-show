/*
 * DUAL LASER TURRET LIGHT SHOW
 * ============================
 * 
 * A dual laser pan/tilt light show system featuring animated patterns,
 * shapes, and interactive games projected onto ceilings/walls.
 * 
 * Hardware:
 * - Arduino Nano (or Uno)
 * - 4x SG90 Micro Servos (2 per turret)
 * - 2x Laser Modules (left: twin beam, right: single beam)
 * - 2x Momentary Push Buttons
 * - External 5V 2A+ Power Supply
 * 
 * Pin Configuration:
 * - D2  = Left Button (white wire)
 * - D3  = Right Button (grey wire)
 * - D6  = Right Tilt Servo
 * - D7  = Left Laser (+)
 * - D8  = Right Laser (+)
 * - D9  = Left Pan Servo
 * - D10 = Left Tilt Servo
 * - D11 = Right Pan Servo
 * - GND = All grounds (servos, lasers, buttons, external power)
 * 
 * Features:
 * - 30-second button-controlled alignment sequence
 * - 14 different light shows with button switching
 * - Realistic Pong game with physics
 * - Letters, shapes, and geometric patterns
 * - Dramatic flashing effects throughout
 * 
 * Author: JR's Laser Light Show
 * Version: 2.0
 * Date: November 2025
 * License: MIT
 */

#include <Servo.h>

// ===== SERVO OBJECTS =====
Servo panServoLeft, tiltServoLeft;
Servo panServoRight, tiltServoRight;

// ===== PIN DEFINITIONS =====
// Servos
const int PAN_LEFT = 9;
const int TILT_LEFT = 10;
const int PAN_RIGHT = 11;
const int TILT_RIGHT = 6;

// Lasers
const int LASER_LEFT = 7;
const int LASER_RIGHT = 8;

// Buttons
const int BUTTON_LEFT = 2;   // White wire - prev show / pan alignment
const int BUTTON_RIGHT = 3;  // Grey wire - next show / tilt alignment

// ===== MOVEMENT PARAMETERS =====
const int CENTER = 90;
const int PAN_RANGE = 35;   // ±35° from center (uses 95% of area)
const int TILT_RANGE = 35;  // ±35° from center

// ===== CALIBRATION =====
int basePanLeft = CENTER;
int baseTiltLeft = CENTER;
int basePanRight = CENTER;
int baseTiltRight = CENTER;

// Current positions for smooth movement
float currentPanLeft = CENTER;
float currentTiltLeft = CENTER;
float currentPanRight = CENTER;
float currentTiltRight = CENTER;

// ===== SHOW MANAGEMENT =====
int currentShow = 0;
const int NUM_SHOWS = 14;
volatile bool showChanged = false;

// ===== ALIGNMENT SETTINGS =====
const int ALIGN_INCREMENT = 1;       // 1 degree per button press
const unsigned long HOLD_THRESHOLD = 300;  // ms to detect hold vs tap

// ===== SETUP =====
void setup() {
  // Attach servos
  panServoLeft.attach(PAN_LEFT);
  tiltServoLeft.attach(TILT_LEFT);
  panServoRight.attach(PAN_RIGHT);
  tiltServoRight.attach(TILT_RIGHT);
  
  // Setup laser pins
  pinMode(LASER_LEFT, OUTPUT);
  pinMode(LASER_RIGHT, OUTPUT);
  
  // Setup button pins with internal pullup
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  
  // Initialize serial for debugging
  Serial.begin(9600);
  Serial.println("Dual Laser Light Show v2.0");
  Serial.println("==========================");
  
  // Move to center position
  panServoLeft.write(CENTER);
  tiltServoLeft.write(CENTER);
  panServoRight.write(CENTER);
  tiltServoRight.write(CENTER);
  
  delay(500);
  
  // Run alignment sequence
  alignmentSequence();
  
  // Calibration confirmation sequence
  calibratedSequence();
  
  Serial.println("Ready! Starting shows...");
}

// ===== MAIN LOOP =====
void loop() {
  // Check for button press to change show
  checkShowChange();
  
  Serial.print("Playing Show ");
  Serial.println(currentShow);
  
  // Play current show
  switch(currentShow) {
    case 0:  chasingBeams(); break;
    case 1:  spirograph(); break;
    case 2:  plusSign(); break;
    case 3:  minusSign(); break;
    case 4:  pongGame(); break;
    case 5:  slowChaseWide(); break;
    case 6:  nestedSquares(); break;
    case 7:  drawHeart(); break;
    case 8:  cageCircle(); break;
    case 9:  smallCircle(); break;
    case 10: largeCircle(); break;
    case 11: smallSquare(); break;
    case 12: largeSquare(); break;
    case 13: flashingShapes(); break;
  }
}

// ===== ALIGNMENT SEQUENCE =====
// 30-second alignment with button controls
void alignmentSequence() {
  Serial.println("ALIGNMENT MODE - 30 seconds");
  Serial.println("Use buttons to position right laser between left laser dots");
  
  unsigned long startTime = millis();
  unsigned long duration = 30000;  // 30 seconds
  unsigned long lastBlink = 0;
  bool laserState = true;
  
  // Start at center
  int alignPan = CENTER;
  int alignTilt = CENTER;
  
  panServoRight.write(alignPan);
  tiltServoRight.write(alignTilt);
  
  // Turn lasers on initially
  digitalWrite(LASER_LEFT, HIGH);
  digitalWrite(LASER_RIGHT, HIGH);
  
  while (millis() - startTime < duration) {
    unsigned long elapsed = millis() - startTime;
    float progress = (float)elapsed / duration;
    
    // Blink interval decreases as we progress (500ms to 50ms)
    // Lasers ON 80% of the time
    int blinkInterval = 500 - (int)(450 * progress);
    int onTime = blinkInterval * 0.8;
    int offTime = blinkInterval * 0.2;
    
    // Handle blinking (non-blocking)
    unsigned long blinkElapsed = millis() - lastBlink;
    if (laserState && blinkElapsed >= onTime) {
      laserState = false;
      digitalWrite(LASER_LEFT, LOW);
      digitalWrite(LASER_RIGHT, LOW);
      lastBlink = millis();
    } else if (!laserState && blinkElapsed >= offTime) {
      laserState = true;
      digitalWrite(LASER_LEFT, HIGH);
      digitalWrite(LASER_RIGHT, HIGH);
      lastBlink = millis();
    }
    
    // Check left button (pan control)
    if (digitalRead(BUTTON_LEFT) == LOW) {
      delay(50);  // Debounce
      unsigned long pressStart = millis();
      
      // Wait to detect tap vs hold
      while (digitalRead(BUTTON_LEFT) == LOW && (millis() - pressStart) < HOLD_THRESHOLD) {
        delay(10);
      }
      
      if ((millis() - pressStart) < HOLD_THRESHOLD) {
        // TAP - Move left
        alignPan -= ALIGN_INCREMENT;
        alignPan = constrain(alignPan, CENTER - PAN_RANGE, CENTER + PAN_RANGE);
        Serial.print("Pan: ");
        Serial.println(alignPan);
      } else {
        // HOLD - Move right continuously
        while (digitalRead(BUTTON_LEFT) == LOW) {
          alignPan += ALIGN_INCREMENT;
          alignPan = constrain(alignPan, CENTER - PAN_RANGE, CENTER + PAN_RANGE);
          panServoRight.write(alignPan);
          Serial.print("Pan: ");
          Serial.println(alignPan);
          delay(80);
        }
      }
      
      panServoRight.write(alignPan);
      delay(100);
    }
    
    // Check right button (tilt control)
    if (digitalRead(BUTTON_RIGHT) == LOW) {
      delay(50);  // Debounce
      unsigned long pressStart = millis();
      
      // Wait to detect tap vs hold
      while (digitalRead(BUTTON_RIGHT) == LOW && (millis() - pressStart) < HOLD_THRESHOLD) {
        delay(10);
      }
      
      if ((millis() - pressStart) < HOLD_THRESHOLD) {
        // TAP - Move up
        alignTilt -= ALIGN_INCREMENT;
        alignTilt = constrain(alignTilt, CENTER - TILT_RANGE, CENTER + TILT_RANGE);
        Serial.print("Tilt: ");
        Serial.println(alignTilt);
      } else {
        // HOLD - Move down continuously
        while (digitalRead(BUTTON_RIGHT) == LOW) {
          alignTilt += ALIGN_INCREMENT;
          alignTilt = constrain(alignTilt, CENTER - TILT_RANGE, CENTER + TILT_RANGE);
          tiltServoRight.write(alignTilt);
          Serial.print("Tilt: ");
          Serial.println(alignTilt);
          delay(80);
        }
      }
      
      tiltServoRight.write(alignTilt);
      delay(100);
    }
    
    delay(10);
  }
  
  // Save the aligned position as the new base
  basePanRight = alignPan;
  baseTiltRight = alignTilt;
  currentPanRight = alignPan;
  currentTiltRight = alignTilt;
  
  // Ensure lasers are on after alignment
  digitalWrite(LASER_LEFT, HIGH);
  digitalWrite(LASER_RIGHT, HIGH);
  
  Serial.println("Alignment complete!");
}

// Calibration confirmation sequence
void calibratedSequence() {
  // Flash pattern to confirm calibration
  for (int i = 0; i < 3; i++) {
    digitalWrite(LASER_LEFT, LOW);
    digitalWrite(LASER_RIGHT, LOW);
    delay(100);
    digitalWrite(LASER_LEFT, HIGH);
    digitalWrite(LASER_RIGHT, HIGH);
    delay(100);
  }
  
  // Hold solid for 1 second
  delay(1000);
  
  // Quick sweep to show it's ready
  for (int i = 0; i < 20; i++) {
    int offset = sin(i * 0.5) * 10;
    panServoLeft.write(basePanLeft + offset);
    panServoRight.write(basePanRight + offset);
    delay(50);
  }
  
  // Return to base
  panServoLeft.write(basePanLeft);
  panServoRight.write(basePanRight);
}

// ===== UTILITY FUNCTIONS =====

// Check for show change button press
bool checkShowChange() {
  if (digitalRead(BUTTON_LEFT) == LOW) {
    delay(50);  // Debounce
    if (digitalRead(BUTTON_LEFT) == LOW) {
      currentShow--;
      if (currentShow < 0) currentShow = NUM_SHOWS - 1;
      blinkPattern(2, 100);  // Confirm change
      while (digitalRead(BUTTON_LEFT) == LOW) delay(10);  // Wait for release
      return true;
    }
  }
  
  if (digitalRead(BUTTON_RIGHT) == LOW) {
    delay(50);  // Debounce
    if (digitalRead(BUTTON_RIGHT) == LOW) {
      currentShow++;
      if (currentShow >= NUM_SHOWS) currentShow = 0;
      blinkPattern(2, 100);  // Confirm change
      while (digitalRead(BUTTON_RIGHT) == LOW) delay(10);  // Wait for release
      return true;
    }
  }
  
  return false;
}

// Smooth movement interpolation
void smoothMove(float targetPanL, float targetTiltL, float targetPanR, float targetTiltR, float speed) {
  currentPanLeft += (targetPanL - currentPanLeft) * speed;
  currentTiltLeft += (targetTiltL - currentTiltLeft) * speed;
  currentPanRight += (targetPanR - currentPanRight) * speed;
  currentTiltRight += (targetTiltR - currentTiltRight) * speed;
  
  panServoLeft.write(constrain(currentPanLeft, CENTER - PAN_RANGE, CENTER + PAN_RANGE));
  tiltServoLeft.write(constrain(currentTiltLeft, CENTER - TILT_RANGE, CENTER + TILT_RANGE));
  panServoRight.write(constrain(currentPanRight, CENTER - PAN_RANGE, CENTER + PAN_RANGE));
  tiltServoRight.write(constrain(currentTiltRight, CENTER - TILT_RANGE, CENTER + TILT_RANGE));
}

// Blink pattern for effects
void blinkPattern(int count, int interval) {
  for (int i = 0; i < count; i++) {
    digitalWrite(LASER_LEFT, LOW);
    digitalWrite(LASER_RIGHT, LOW);
    delay(interval / 2);
    digitalWrite(LASER_LEFT, HIGH);
    digitalWrite(LASER_RIGHT, HIGH);
    delay(interval / 2);
  }
}

// ===== SHOW 0: CHASING BEAMS =====
void chasingBeams() {
  unsigned long startTime = millis();
  float angle = 0;
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    angle += 0.15;
    
    // Twin lasers lead
    float leftPan = basePanLeft + sin(angle) * PAN_RANGE * 0.95;
    float leftTilt = baseTiltLeft + cos(angle * 0.7) * TILT_RANGE * 0.95;
    
    // Single laser chases (slightly behind)
    float rightPan = basePanRight + sin(angle - 0.5) * PAN_RANGE * 0.95;
    float rightTilt = baseTiltRight + cos((angle - 0.5) * 0.7) * TILT_RANGE * 0.95;
    
    smoothMove(leftPan, leftTilt, rightPan, rightTilt, 0.4);
    
    // Periodic flash
    if ((int)(angle * 10) % 50 == 0) {
      blinkPattern(1, 60);
    }
    
    delay(10);
  }
}

// ===== SHOW 1: SPIROGRAPH =====
void spirograph() {
  unsigned long startTime = millis();
  float angle = 0;
  float radius = 5;
  bool growing = true;
  
  while (millis() - startTime < 30000) {
    if (checkShowChange()) return;
    
    angle += 0.12;
    
    // Pulsing radius
    if (growing) {
      radius += 0.3;
      if (radius >= PAN_RANGE * 0.95) {
        growing = false;
        blinkPattern(2, 80);  // Flash at peak
      }
    } else {
      radius -= 0.3;
      if (radius <= 5) {
        growing = true;
        blinkPattern(2, 80);  // Flash at minimum
      }
    }
    
    float x = cos(angle) * radius;
    float y = sin(angle) * radius;
    
    smoothMove(basePanLeft + x, baseTiltLeft + y,
               basePanRight + x, baseTiltRight + y, 0.5);
    delay(8);
  }
}

// ===== SHOW 2: PLUS SIGN =====
void plusSign() {
  unsigned long startTime = millis();
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    // Vertical line
    for (float y = -TILT_RANGE * 0.95; y <= TILT_RANGE * 0.95; y += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft, baseTiltLeft + y,
                 basePanRight, baseTiltRight + y, 0.5);
      delay(8);
    }
    blinkPattern(1, 60);
    
    // Horizontal line
    for (float x = -PAN_RANGE * 0.95; x <= PAN_RANGE * 0.95; x += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft,
                 basePanRight + x, baseTiltRight, 0.5);
      delay(8);
    }
    blinkPattern(1, 60);
  }
}

// ===== SHOW 3: MINUS SIGN =====
void minusSign() {
  unsigned long startTime = millis();
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    // Horizontal line left to right
    for (float x = -PAN_RANGE * 0.95; x <= PAN_RANGE * 0.95; x += 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft,
                 basePanRight + x, baseTiltRight, 0.5);
      delay(8);
    }
    blinkPattern(1, 60);
    
    // Horizontal line right to left
    for (float x = PAN_RANGE * 0.95; x >= -PAN_RANGE * 0.95; x -= 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft,
                 basePanRight + x, baseTiltRight, 0.5);
      delay(8);
    }
    blinkPattern(1, 60);
  }
}

// ===== SHOW 4: PONG GAME =====
void pongGame() {
  unsigned long startTime = millis();
  
  // Ball position and velocity
  float ballX = 0;
  float ballY = 0;
  float ballVelX = 1.5;
  float ballVelY = 1.0;
  bool ballMovingRight = true;
  
  // Paddle position
  float paddleY = 0;
  
  // Game stats
  int rallyCount = 0;
  
  while (millis() - startTime < 60000) {  // 60 second game
    if (checkShowChange()) return;
    
    // Move ball
    ballX += ballVelX * (ballMovingRight ? 1 : -1);
    ballY += ballVelY;
    
    // Bounce off top/bottom walls
    if (ballY > TILT_RANGE * 0.85 || ballY < -TILT_RANGE * 0.85) {
      ballVelY = -ballVelY;
      blinkPattern(1, 40);  // Flash on wall hit
    }
    
    // Bounce off right wall
    if (ballX > PAN_RANGE * 0.9) {
      ballMovingRight = false;
      blinkPattern(1, 40);  // Flash on wall hit
    }
    
    // Check paddle collision (left side)
    if (ballX < -PAN_RANGE * 0.75 && ballX > -PAN_RANGE * 0.85) {
      if (abs(ballY - paddleY) < 12) {
        ballMovingRight = true;
        rallyCount++;
        
        // Add spin based on where ball hit paddle
        float hitOffset = (ballY - paddleY) / 12.0;
        ballVelY += hitOffset * 0.5;
        ballVelY = constrain(ballVelY, -2.5, 2.5);
        
        // Speed up after every 3 rallies
        if (rallyCount % 3 == 0) {
          ballVelX *= 1.1;
          ballVelX = constrain(ballVelX, 1.0, 3.0);
        }
        
        blinkPattern(2, 50);  // Flash on paddle hit
      }
    }
    
    // Reset if ball goes past paddle (miss)
    if (ballX < -PAN_RANGE * 1.1) {
      // Miss animation - flash rapidly
      blinkPattern(5, 60);
      
      // Reset ball to center
      ballX = 0;
      ballY = 0;
      ballVelX = 1.5;
      ballVelY = random(-100, 100) / 100.0;
      ballMovingRight = true;
      rallyCount = 0;
      delay(500);
    }
    
    // AI paddle follows ball with realistic lag
    float paddleTarget = ballY;
    float paddleSpeed = 2.5;
    
    if (paddleY < paddleTarget - 2) {
      paddleY += paddleSpeed;
    } else if (paddleY > paddleTarget + 2) {
      paddleY -= paddleSpeed;
    }
    paddleY = constrain(paddleY, -TILT_RANGE * 0.8, TILT_RANGE * 0.8);
    
    // Twin lasers = paddle (stays on left side, moves up/down)
    float leftPan = basePanLeft - PAN_RANGE * 0.9;
    float leftTilt = baseTiltLeft + paddleY;
    
    // Single laser = ball
    float rightPan = basePanRight + ballX;
    float rightTilt = baseTiltRight + ballY;
    
    smoothMove(leftPan, leftTilt, rightPan, rightTilt, 0.6);
    delay(15);
  }
}

// ===== SHOW 5: SLOW CHASE WIDE =====
void slowChaseWide() {
  unsigned long startTime = millis();
  float angle = 0;
  
  while (millis() - startTime < 30000) {
    if (checkShowChange()) return;
    
    angle += 0.03;
    
    // Wide gentle chase using full area
    float leftPan = basePanLeft + sin(angle) * PAN_RANGE * 0.95;
    float leftTilt = baseTiltLeft + cos(angle * 1.3) * TILT_RANGE * 0.95;
    
    float rightPan = basePanRight + sin(angle + PI/2) * PAN_RANGE * 0.95;
    float rightTilt = baseTiltRight + cos((angle + PI/2) * 1.3) * TILT_RANGE * 0.95;
    
    smoothMove(leftPan, leftTilt, rightPan, rightTilt, 0.15);
    delay(20);
  }
}

// ===== SHOW 6: NESTED SQUARES =====
void nestedSquares() {
  unsigned long startTime = millis();
  
  while (millis() - startTime < 30000) {
    if (checkShowChange()) return;
    
    // Outer square (95% of area)
    float outerSize = PAN_RANGE * 0.95;
    
    // Top edge
    for (float x = -outerSize; x <= outerSize; x += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft - outerSize,
                 basePanRight + x, baseTiltRight - outerSize, 0.5);
      delay(6);
    }
    blinkPattern(1, 40);
    
    // Right edge
    for (float y = -outerSize; y <= outerSize; y += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + outerSize, baseTiltLeft + y,
                 basePanRight + outerSize, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(1, 40);
    
    // Bottom edge
    for (float x = outerSize; x >= -outerSize; x -= 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft + outerSize,
                 basePanRight + x, baseTiltRight + outerSize, 0.5);
      delay(6);
    }
    blinkPattern(1, 40);
    
    // Left edge
    for (float y = outerSize; y >= -outerSize; y -= 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft - outerSize, baseTiltLeft + y,
                 basePanRight - outerSize, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(1, 40);
    
    // Inner square (40% of area)
    float innerSize = PAN_RANGE * 0.4;
    
    for (float x = -innerSize; x <= innerSize; x += 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft - innerSize,
                 basePanRight + x, baseTiltRight - innerSize, 0.4);
      delay(6);
    }
    for (float y = -innerSize; y <= innerSize; y += 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + innerSize, baseTiltLeft + y,
                 basePanRight + innerSize, baseTiltRight + y, 0.4);
      delay(6);
    }
    for (float x = innerSize; x >= -innerSize; x -= 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft + innerSize,
                 basePanRight + x, baseTiltRight + innerSize, 0.4);
      delay(6);
    }
    for (float y = innerSize; y >= -innerSize; y -= 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft - innerSize, baseTiltLeft + y,
                 basePanRight - innerSize, baseTiltRight + y, 0.4);
      delay(6);
    }
    blinkPattern(2, 60);
  }
}

// ===== SHOW 7: HEART =====
void drawHeart() {
  unsigned long startTime = millis();
  
  // Keep twin lasers centered
  float leftPan = basePanLeft;
  float leftTilt = baseTiltLeft;
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    // Draw heart shape with parametric equations
    for (float t = 0; t < TWO_PI; t += 0.04) {
      if (checkShowChange()) return;
      
      // Heart parametric equation
      float x = 16 * pow(sin(t), 3);
      float y = 13 * cos(t) - 5 * cos(2*t) - 2 * cos(3*t) - cos(4*t);
      
      // Scale to fit in range (95% of area)
      float rightPan = basePanRight + (x / 16.0) * PAN_RANGE * 0.95;
      float rightTilt = baseTiltRight - (y / 18.0) * TILT_RANGE * 0.95;
      
      smoothMove(leftPan, leftTilt, rightPan, rightTilt, 0.3);
      delay(12);
    }
    blinkPattern(3, 80);
  }
}

// ===== SHOW 8: CAGE CIRCLE =====
void cageCircle() {
  unsigned long startTime = millis();
  float angle = 0;
  
  while (millis() - startTime < 30000) {
    if (checkShowChange()) return;
    
    angle += 0.1;
    
    // Twin lasers stay in center
    float leftPan = basePanLeft;
    float leftTilt = baseTiltLeft;
    
    // Single laser orbits around them - FULL RANGE (95%)
    float radius = PAN_RANGE * 0.95;
    float rightPan = basePanRight + cos(angle) * radius;
    float rightTilt = baseTiltRight + sin(angle) * radius;
    
    smoothMove(leftPan, leftTilt, rightPan, rightTilt, 0.3);
    
    // Flash every orbit
    if ((int)(angle / TWO_PI) != (int)((angle - 0.1) / TWO_PI)) {
      blinkPattern(1, 50);
    }
    
    delay(12);
  }
}

// ===== SHOW 9: SMALL CIRCLE =====
void smallCircle() {
  unsigned long startTime = millis();
  float angle = 0;
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    angle += 0.15;
    
    float radius = PAN_RANGE * 0.3;  // Small circle
    float x = cos(angle) * radius;
    float y = sin(angle) * radius;
    
    smoothMove(basePanLeft + x, baseTiltLeft + y,
               basePanRight + x, baseTiltRight + y, 0.4);
    
    // Flash every rotation
    if ((int)(angle / TWO_PI) != (int)((angle - 0.15) / TWO_PI)) {
      blinkPattern(1, 40);
    }
    
    delay(10);
  }
}

// ===== SHOW 10: LARGE CIRCLE =====
void largeCircle() {
  unsigned long startTime = millis();
  float angle = 0;
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    angle += 0.08;
    
    float radius = PAN_RANGE * 0.95;  // Maximum size
    float x = cos(angle) * radius;
    float y = sin(angle) * radius;
    
    smoothMove(basePanLeft + x, baseTiltLeft + y,
               basePanRight + x, baseTiltRight + y, 0.35);
    
    // Flash every rotation
    if ((int)(angle / TWO_PI) != (int)((angle - 0.08) / TWO_PI)) {
      blinkPattern(2, 60);
    }
    
    delay(12);
  }
}

// ===== SHOW 11: SMALL SQUARE =====
void smallSquare() {
  unsigned long startTime = millis();
  float size = PAN_RANGE * 0.3;
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    // Top edge
    for (float x = -size; x <= size; x += 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft - size,
                 basePanRight + x, baseTiltRight - size, 0.5);
      delay(8);
    }
    blinkPattern(1, 40);  // Corner flash
    
    // Right edge
    for (float y = -size; y <= size; y += 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + size, baseTiltLeft + y,
                 basePanRight + size, baseTiltRight + y, 0.5);
      delay(8);
    }
    blinkPattern(1, 40);
    
    // Bottom edge
    for (float x = size; x >= -size; x -= 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft + size,
                 basePanRight + x, baseTiltRight + size, 0.5);
      delay(8);
    }
    blinkPattern(1, 40);
    
    // Left edge
    for (float y = size; y >= -size; y -= 2) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft - size, baseTiltLeft + y,
                 basePanRight - size, baseTiltRight + y, 0.5);
      delay(8);
    }
    blinkPattern(1, 40);
  }
}

// ===== SHOW 12: LARGE SQUARE =====
void largeSquare() {
  unsigned long startTime = millis();
  float size = PAN_RANGE * 0.95;  // Maximum size
  
  while (millis() - startTime < 25000) {
    if (checkShowChange()) return;
    
    // Top edge
    for (float x = -size; x <= size; x += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft - size,
                 basePanRight + x, baseTiltRight - size, 0.5);
      delay(6);
    }
    blinkPattern(1, 50);  // Corner flash
    
    // Right edge
    for (float y = -size; y <= size; y += 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + size, baseTiltLeft + y,
                 basePanRight + size, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(1, 50);
    
    // Bottom edge
    for (float x = size; x >= -size; x -= 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft + x, baseTiltLeft + size,
                 basePanRight + x, baseTiltRight + size, 0.5);
      delay(6);
    }
    blinkPattern(1, 50);
    
    // Left edge
    for (float y = size; y >= -size; y -= 3) {
      if (checkShowChange()) return;
      smoothMove(basePanLeft - size, baseTiltLeft + y,
                 basePanRight - size, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(1, 50);
  }
}

// ===== SHOW 13: FLASHING SHAPES =====
void flashingShapes() {
  unsigned long startTime = millis();
  
  while (millis() - startTime < 30000) {
    if (checkShowChange()) return;
    
    // Triangle with flashes
    float triSize = PAN_RANGE * 0.9;
    for (int i = 0; i < 3; i++) {
      if (checkShowChange()) return;
      float angle1 = (i * TWO_PI / 3) - PI/2;
      float angle2 = ((i + 1) * TWO_PI / 3) - PI/2;
      
      for (float t = 0; t <= 1; t += 0.05) {
        float x = cos(angle1) * triSize + (cos(angle2) - cos(angle1)) * triSize * t;
        float y = sin(angle1) * triSize + (sin(angle2) - sin(angle1)) * triSize * t;
        smoothMove(basePanLeft + x, baseTiltLeft + y,
                   basePanRight + x, baseTiltRight + y, 0.5);
        delay(6);
      }
      blinkPattern(2, 50);  // Flash at each vertex
    }
    
    // X pattern with flashes
    float xSize = PAN_RANGE * 0.9;
    for (float t = 0; t <= 1; t += 0.05) {
      if (checkShowChange()) return;
      float x = -xSize + 2 * xSize * t;
      float y = -xSize + 2 * xSize * t;
      smoothMove(basePanLeft + x, baseTiltLeft + y,
                 basePanRight + x, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(2, 50);
    
    for (float t = 0; t <= 1; t += 0.05) {
      if (checkShowChange()) return;
      float x = xSize - 2 * xSize * t;
      float y = -xSize + 2 * xSize * t;
      smoothMove(basePanLeft + x, baseTiltLeft + y,
                 basePanRight + x, baseTiltRight + y, 0.5);
      delay(6);
    }
    blinkPattern(3, 40);
    
    // Zigzag lightning
    float zigSize = PAN_RANGE * 0.9;
    float zigStep = zigSize / 4;
    float positions[][2] = {
      {-zigSize, -zigSize},
      {0, -zigSize/2},
      {-zigSize/2, 0},
      {zigSize/2, zigSize/2},
      {0, zigSize}
    };
    
    for (int i = 0; i < 4; i++) {
      if (checkShowChange()) return;
      for (float t = 0; t <= 1; t += 0.08) {
        float x = positions[i][0] + (positions[i+1][0] - positions[i][0]) * t;
        float y = positions[i][1] + (positions[i+1][1] - positions[i][1]) * t;
        smoothMove(basePanLeft + x, baseTiltLeft + y,
                   basePanRight + x, baseTiltRight + y, 0.6);
        delay(5);
      }
      blinkPattern(1, 30);
    }
    blinkPattern(5, 40);  // Lightning strike!
    
    // Spiral with increasing flash frequency
    float angle = 0;
    for (int i = 0; i < 100; i++) {
      if (checkShowChange()) return;
      angle += 0.2;
      float radius = (i / 100.0) * PAN_RANGE * 0.9;
      float x = cos(angle) * radius;
      float y = sin(angle) * radius;
      smoothMove(basePanLeft + x, baseTiltLeft + y,
                 basePanRight + x, baseTiltRight + y, 0.4);
      
      if (i % 20 == 0) blinkPattern(1, 40);
      delay(8);
    }
    blinkPattern(4, 60);
    
    // Diamond with corner flashes
    float dSize = PAN_RANGE * 0.9;
    float diamondPoints[][2] = {
      {0, -dSize},
      {dSize, 0},
      {0, dSize},
      {-dSize, 0},
      {0, -dSize}
    };
    
    for (int i = 0; i < 4; i++) {
      if (checkShowChange()) return;
      for (float t = 0; t <= 1; t += 0.05) {
        float x = diamondPoints[i][0] + (diamondPoints[i+1][0] - diamondPoints[i][0]) * t;
        float y = diamondPoints[i][1] + (diamondPoints[i+1][1] - diamondPoints[i][1]) * t;
        smoothMove(basePanLeft + x, baseTiltLeft + y,
                   basePanRight + x, baseTiltRight + y, 0.5);
        delay(6);
      }
      blinkPattern(2, 50);
    }
  }
}
