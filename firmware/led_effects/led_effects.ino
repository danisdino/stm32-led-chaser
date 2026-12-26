// LED effects for my STM32 board (Rev 3.4)
//
// Short press on USER: next effect
// Long press on USER:  change speed
//
// Arduino IDE with STM32duino, board: Generic STM32F1 series -> Generic F103C8Tx

const int ledPin[4] = {PA8, PB15, PB14, PB13};   // LED 1 to 4, left to right
const int buttonPin = PB12;                      // button connects to GND when pressed

// How long each step takes, in milliseconds
const int stepTime[3] = {240, 120, 60};          // slow, medium, fast

int effect = 0;       // which effect is running, 0 to 5
int speed = 1;        // which entry of stepTime we use, start with medium
int step = 0;         // where we are inside the effect
int level[4];         // brightness of each LED, 0 = off, 100 = full

unsigned long lastStep = 0;       // when the last step happened

// Button stuff
bool pressed = false;             // is the button down right now?
bool longPressDone = false;       // so a long press only counts once
unsigned long pressedAt = 0;      // when it went down
unsigned long lastChange = 0;     // when it last went up or down


void allOff() {
  for (int i = 0; i < 4; i++) {
    level[i] = 0;
  }
}

// ---------- The effects ----------
// Each one looks at "step" and decides which LEDs are on.

// 1, 2, 3, 4 and start over
void chaser() {
  int pos = step % 4;
  level[pos] = 100;
}

// 1, 2, 3, 4, 3, 2 and start over
void backAndForth() {
  int pos = step % 6;
  if (pos > 3) {
    pos = 6 - pos;    // past the last LED, so walk back
  }
  level[pos] = 100;
}

// Like the chaser, but the two LEDs behind it still glow a bit
void chaserWithTail() {
  int pos = step % 4;

  int behind = pos - 1;
  if (behind < 0) behind = 3;           // wrap around to the last LED

  int farBehind = behind - 1;
  if (farBehind < 0) farBehind = 3;

  level[pos] = 100;
  level[behind] = 20;
  level[farBehind] = 4;
}

// LED 2 and 4, then LED 1 and 3
void alternatingBlink() {
  if (step % 2 == 0) {
    level[1] = 100;
    level[3] = 100;
  } else {
    level[0] = 100;
    level[2] = 100;
  }
}

// Counts from 0 to 15. LED 1 is worth 8, then 4, 2 and 1.
void binaryCounter() {
  int number = step % 16;

  if (number >= 8) {
    level[0] = 100;
    number = number - 8;
  }
  if (number >= 4) {
    level[1] = 100;
    number = number - 4;
  }
  if (number >= 2) {
    level[2] = 100;
    number = number - 2;
  }
  if (number == 1) {
    level[3] = 100;
  }
}

// Turn on one LED after another, then turn them off again in the same order
void fillAndEmpty() {
  int pos = step % 8;

  if (pos < 4) {
    // Filling: everything up to pos is on
    for (int i = 0; i <= pos; i++) {
      level[i] = 100;
    }
  } else {
    // Emptying: the first few are already off, the rest stays on
    int alreadyOff = pos - 3;
    for (int i = alreadyOff; i < 4; i++) {
      level[i] = 100;
    }
  }
}

void updateEffect() {
  allOff();
  if (effect == 0) chaser();
  if (effect == 1) backAndForth();
  if (effect == 2) chaserWithTail();
  if (effect == 3) alternatingBlink();
  if (effect == 4) binaryCounter();
  if (effect == 5) fillAndEmpty();
}

// ---------- LEDs ----------

// A pin can only be on or off. To dim an LED we switch it so fast
// that you can't see it blink. Level 20 means: on for 20% of the time.
void showLeds() {
  int now = (micros() / 50) % 100;      // counts 0 to 99 every 5 ms

  for (int i = 0; i < 4; i++) {
    if (now < level[i]) {
      digitalWrite(ledPin[i], HIGH);
    } else {
      digitalWrite(ledPin[i], LOW);
    }
  }
}

// ---------- Button ----------

void nextEffect() {
  effect++;
  if (effect > 5) effect = 0;

  step = 0;               // start the new effect from the beginning
  lastStep = millis();
  updateEffect();
}

void nextSpeed() {
  speed++;
  if (speed > 2) speed = 0;
}

void checkButton() {
  bool down = (digitalRead(buttonPin) == LOW);

  // Buttons bounce, so ignore changes within 30 ms of the last one
  if (down != pressed && millis() - lastChange > 30) {
    pressed = down;
    lastChange = millis();

    if (pressed) {
      pressedAt = millis();
      longPressDone = false;
    } else if (!longPressDone) {
      nextEffect();       // let go early, so it was a short press
    }
  }

  // Still holding it after 0.6 s? Then it's a long press.
  if (pressed && !longPressDone && millis() - pressedAt > 600) {
    nextSpeed();
    longPressDone = true;
  }
}

// ---------- Main program ----------

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(ledPin[i], OUTPUT);
  }
  pinMode(buttonPin, INPUT_PULLUP);     // reads HIGH until you press it
  updateEffect();
}

void loop() {
  checkButton();

  // No delay() here, otherwise the button would react late
  if (millis() - lastStep >= (unsigned long)stepTime[speed]) {
    lastStep = millis();
    step++;
    if (step >= 48) step = 0;           // 48 works out evenly for every effect
    updateEffect();
  }

  showLeds();
}
