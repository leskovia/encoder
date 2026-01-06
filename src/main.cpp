#include <Arduino.h>
#include <Keyboard.h>

// Pins
const uint8_t PIN_A = 4;
const uint8_t PIN_B = 5;
const uint8_t PIN_BTN = 3;

// Encoder state
uint8_t prevState;
// state transition table: index = (prev<<2)|curr  => -1,0,+1
const int8_t ENC_TABLE[16] = {0, -1, 1, 0,
                             1,  0, 0, -1,
                            -1,  0, 0,  1,
                             0,  1, -1, 0};

// Sensitivity: number of encoder ticks required to emit one keypress
// Increase this to make the encoder less sensitive. Default 2 = half sensitivity.
const uint8_t SENSITIVITY = 4;
int8_t stepAccum = 0;

// Modes: Up/Down or Left/Right
enum Mode { MODE_UPDOWN = 0, MODE_LEFTRIGHT = 1 };
Mode currentMode = MODE_UPDOWN;

// Long-press detection for mode switching
const unsigned long LONG_PRESS_MS = 3000UL; // hold button 3s to toggle mode
unsigned long btnPressedTime = 0;
bool btnPressed = false;
bool longHandled = false;

// Button debounce
bool lastBtnState = HIGH;
unsigned long lastBtnChange = 0;
const unsigned long DEBOUNCE_MS = 50;

void setup() {
  pinMode(PIN_A, INPUT_PULLUP);
  pinMode(PIN_B, INPUT_PULLUP);
  pinMode(PIN_BTN, INPUT_PULLUP);

  prevState = (digitalRead(PIN_A) << 1) | digitalRead(PIN_B);

  Keyboard.begin();
  delay(200);
}

void loop() {
  // Read encoder
  uint8_t curr = (digitalRead(PIN_A) << 1) | digitalRead(PIN_B);
  if (curr != prevState) {
    int8_t delta = ENC_TABLE[(prevState << 2) | curr];
    if (delta != 0) {
      stepAccum += delta;
      if (stepAccum >= (int8_t)SENSITIVITY) {
        if (currentMode == MODE_UPDOWN) {
          Keyboard.write(KEY_UP_ARROW);
        } else {
          Keyboard.write(KEY_LEFT_ARROW);
        }
        stepAccum = 0;
      } else if (stepAccum <= -(int8_t)SENSITIVITY) {
        if (currentMode == MODE_UPDOWN) {
          Keyboard.write(KEY_DOWN_ARROW);
        } else {
          Keyboard.write(KEY_RIGHT_ARROW);
        }
        stepAccum = 0;
      }
    }
    prevState = curr;
  }

  // Read button with debounce and long-press handling (active LOW)
  bool reading = digitalRead(PIN_BTN);

  // Press started
  if (reading == LOW && !btnPressed) {
    btnPressed = true;
    btnPressedTime = millis();
    longHandled = false;
  }

  // While pressed, check for long-press
  if (btnPressed && reading == LOW) {
    if (!longHandled && (millis() - btnPressedTime >= LONG_PRESS_MS)) {
      // Toggle mode
      currentMode = (currentMode == MODE_UPDOWN) ? MODE_LEFTRIGHT : MODE_UPDOWN;
      longHandled = true;
    }
  }

  // Release
  if (reading == HIGH && btnPressed) {
    unsigned long pressedDuration = millis() - btnPressedTime;
    btnPressed = false;
    if (!longHandled && pressedDuration > DEBOUNCE_MS) {
      // Short press -> Enter
      Keyboard.write(KEY_RETURN);
    }
    // update lastBtnChange for debounce history
    lastBtnChange = millis();
    lastBtnState = reading;
  }

  delay(2);
}