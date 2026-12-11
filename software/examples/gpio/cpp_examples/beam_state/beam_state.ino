#include <Arduino.h>

constexpr int SIGNAL_PIN = 2;  // Change to the host GPIO wired to J2 pin 1.

void setup() {
  Serial.begin(115200);
  pinMode(SIGNAL_PIN, INPUT);
}

void loop() {
  static int previousLevel = -1;
  const int level = digitalRead(SIGNAL_PIN);
  if (level != previousLevel) {
    Serial.println(level == HIGH ? "HIGH - beam clear" : "LOW - beam blocked");
    previousLevel = level;
  }
  delay(5);
}
