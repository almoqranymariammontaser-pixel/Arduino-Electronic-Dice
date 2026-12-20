
/*
  Electronic Dice Project
  Arduino UNO
  Two Seven Segment Displays
  ROLL Button: Pin 2
  MODE Button: Pin 3

  Display type: Common Cathode
*/

// 1. Pin Configuration

const byte SEGMENT_PINS_1[] = {4, 5, 6, 7, 8, 9, 10};
const byte SEGMENT_PINS_2[] = {11, 12, 13, A0, A1, A2, A3};

const byte ROLL_BUTTON_PIN = 2;
const byte MODE_BUTTON_PIN = 3;

// 2. Seven Segment Patterns
// Order: A, B, C, D, E, F, G
// Common Cathode: HIGH = ON

const byte DIGITS[7][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}  // 6
};

// 3. Button Structure

struct Button {
  byte pin;
  byte rawState;
  byte stableState;
  unsigned long lastChange;
};

Button rollButton = {ROLL_BUTTON_PIN, HIGH, HIGH, 0};
Button modeButton = {MODE_BUTTON_PIN, HIGH, HIGH, 0};

const unsigned long DEBOUNCE_MS = 30;

// 4. Game Variables

bool twoDice = false;

byte dieOne = 1;
byte dieTwo = 1;

// 5. Read Button

bool pressed(Button &button) {

  byte reading = digitalRead(button.pin);
  unsigned long now = millis();

  if (reading != button.rawState) {
    button.rawState = reading;
    button.lastChange = now;
  }

  if (reading != button.stableState &&
      now - button.lastChange >= DEBOUNCE_MS) {

    button.stableState = reading;

    return button.stableState == LOW;
  }

  return false;
}

// 6. Display a Number

void showDigit(byte value, const byte segmentPins[]) {

  for (byte i = 0; i < 7; i++) {

    digitalWrite(
      segmentPins[i],
      DIGITS[value][i] ? HIGH : LOW
    );

  }
}

// 7. Turn Off Second Display

void clearSecondDisplay() {

  for (byte i = 0; i < 7; i++) {

    digitalWrite(SEGMENT_PINS_2[i], LOW);

  }
}

// 8. Update Displays

void updateDisplays() {

  showDigit(dieOne, SEGMENT_PINS_1);

  if (twoDice) {

    showDigit(dieTwo, SEGMENT_PINS_2);

  } else {

    clearSecondDisplay();

  }
}

// 9. Roll Dice

void rollDice() {

  // Rolling animation

  for (byte frame = 0; frame < 10; frame++) {

    dieOne = random(1, 7);

    if (twoDice) {
      dieTwo = random(1, 7);
    }

    updateDisplays();

    delay(75);
  }

  // Final random result

  dieOne = random(1, 7);

  if (twoDice) {
    dieTwo = random(1, 7);
  }

  updateDisplays();
}

// 10. SETUP

void setup() {

  for (byte i = 0; i < 7; i++) {

    pinMode(SEGMENT_PINS_1[i], OUTPUT);
    pinMode(SEGMENT_PINS_2[i], OUTPUT);

  }

  pinMode(ROLL_BUTTON_PIN, INPUT_PULLUP);
  pinMode(MODE_BUTTON_PIN, INPUT_PULLUP);

  randomSeed(analogRead(A5));

  updateDisplays();

}

// 11. LOOP

void loop() {

  // ROLL Button

  if (pressed(rollButton)) {

    rollDice();

  }

  // MODE Button

  if (pressed(modeButton)) {

    twoDice = !twoDice;

    updateDisplays();

  }

}
