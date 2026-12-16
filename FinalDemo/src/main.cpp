#include <Arduino.h>

const uint8_t RED_PIN = 1;     // D0
const uint8_t GREEN_PIN = 2;   // D1
const uint8_t BLUE_PIN = 3;    // D2
const uint8_t BUTTON_PIN = 4;  // D3

void flashColor(uint8_t pin) {
  digitalWrite(pin, HIGH);  // Common-cathode LEDs turn on HIGH
  delay(800);
  digitalWrite(pin, LOW);
  delay(300);
}

void setup() {
  Serial.begin(115200);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);

  delay(500);
  flashColor(RED_PIN);
  flashColor(GREEN_PIN);
  flashColor(BLUE_PIN);

  Serial.println("LED test done. Press the button.");
}

void loop() {
  static int lastState = HIGH;
  int state = digitalRead(BUTTON_PIN);

  if (state != lastState) {
    delay(25);  // Debounce the button
    state = digitalRead(BUTTON_PIN);

    if (state != lastState) {
      lastState = state;
      Serial.println(state == LOW ? "BUTTON PRESSED" : "BUTTON RELEASED");
    }
  }
}