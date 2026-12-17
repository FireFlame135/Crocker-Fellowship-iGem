#include <Arduino.h>

const uint8_t RED_PIN = 1;     // D0
const uint8_t GREEN_PIN = 2;   // D1
const uint8_t BLUE_PIN = 3;    // D2, unused here
const uint8_t BUTTON_PIN = 4;  // D3

const unsigned long DEBOUNCE_MS = 35;

bool nextFlashIsRed = true;
bool lastRawButtonState = HIGH;
bool stableButtonState = HIGH;
unsigned long lastChangeTime = 0;

void flashThreeTimes(uint8_t pin) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(pin, HIGH);  // Common-cathode LED on
    delay(400);
    digitalWrite(pin, LOW);   // Off between flashes
    delay(400);
  }
}

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastRawButtonState) {
    lastChangeTime = millis();
    lastRawButtonState = reading;
  }

  if (millis() - lastChangeTime >= DEBOUNCE_MS &&
      reading != stableButtonState) {
    stableButtonState = reading;

    // Button connects D3 to GND, so a press reads LOW.
    if (stableButtonState == LOW) {
      if (nextFlashIsRed) {
        flashThreeTimes(RED_PIN);
      } else {
        flashThreeTimes(GREEN_PIN);
      }

      nextFlashIsRed = !nextFlashIsRed;
    }
  }
}