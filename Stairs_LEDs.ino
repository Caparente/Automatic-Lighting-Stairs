// ======================= PIN DEFINITIONS =======================

// IR sensor at the bottom of the stairs
const int irBottom = 2;

// IR sensor at the top of the stairs
const int irTop = 3;

// LED pins (stairs LEDs)
int leds[5] = {8, 9, 10, 11, 12};

// ======================= SYSTEM STATES =======================

// True when the system is currently running a sequence
bool active = false;

// True only when the person is going UP
bool goingUp = false;

// True only when the person is going DOWN
bool goingDown = false;

// ======================= EDGE DETECTION =======================
// These store the PREVIOUS sensor state
// We use them to detect a CHANGE (HIGH → LOW)
int prevBottom = HIGH;
int prevTop = HIGH;

void setup() {

  // Set sensor pins as INPUT
  pinMode(irBottom, INPUT);
  pinMode(irTop, INPUT);

  // Set all LED pins as OUTPUT
  for (int i = 0; i < 5; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW); // LEDs start OFF
  }
}

void loop() {

  // Read current sensor values
  int bottomNow = digitalRead(irBottom);
  int topNow = digitalRead(irTop);

  // ======================= IDLE STATE =======================
  // System is waiting for someone to enter the stairs
  if (!active) {

    // ---- Person starts from BOTTOM ----
    // Detect HIGH → LOW (object detected)
    if (prevBottom == HIGH && bottomNow == LOW) {
      active = true;      // system is now busy
      goingUp = true;     // direction = UP
      lightUp();          // turn LEDs ON ascending
    }

    // ---- Person starts from TOP ----
    else if (prevTop == HIGH && topNow == LOW) {
      active = true;      // system is now busy
      goingDown = true;   // direction = DOWN
      lightDown();        // turn LEDs ON descending
    }
  }

  // ======================= ACTIVE STATE =======================
  // System is already running
  else {

    // -------- PERSON GOING UP --------
    if (goingUp) {

      // Normal exit at TOP sensor
      if (prevTop == HIGH && topNow == LOW) {
        turnOffUp();      // turn LEDs OFF ascending
        resetSystem();    // reset everything
      }

      // Person turned back (detected again at bottom)
      else if (prevBottom == HIGH && bottomNow == LOW) {
        turnOffDown();    // turn LEDs OFF descending
        resetSystem();    // reset system
      }
    }

    // -------- PERSON GOING DOWN --------
    if (goingDown) {

      // Normal exit at BOTTOM sensor
      if (prevBottom == HIGH && bottomNow == LOW) {
        turnOffDown();    // turn LEDs OFF descending
        resetSystem();    // reset system
      }

      // Person turned back (detected again at top)
      else if (prevTop == HIGH && topNow == LOW) {
        turnOffUp();      // turn LEDs OFF ascending
        resetSystem();    // reset system
      }
    }
  }

  // Save current sensor state for next loop
  prevBottom = bottomNow;
  prevTop = topNow;
}

// ======================= LED FUNCTIONS =======================

// Turn LEDs ON from bottom to top
void lightUp() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], HIGH);
    delay(1000); // 1 second delay between LEDs
  }
}

// Turn LEDs ON from top to bottom
void lightDown() {
  for (int i = 4; i >= 0; i--) {
    digitalWrite(leds[i], HIGH);
    delay(1000);
  }
}

// Turn LEDs OFF from bottom to top
void turnOffUp() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], LOW);
    delay(1000);
  }
}

// Turn LEDs OFF from top to bottom
void turnOffDown() {
  for (int i = 4; i >= 0; i--) {
    digitalWrite(leds[i], LOW);
    delay(1000);
  }
}

// ======================= RESET FUNCTION =======================
// Clears all states so system can run again
void resetSystem() {
  active = false;
  goingUp = false;
  goingDown = false;

  // Reset edge detection so sensors can trigger again
  prevBottom = HIGH;
  prevTop = HIGH;
}
