// BoilerPowerOn v1.0.0
// Arduino Nano classic (ATmega328P, 5 V).
// One normally-open dry-contact pulse after each MCU startup/reset.
// No boiler state feedback; do not connect to safety/reset circuits.

#include <Arduino.h>

constexpr uint8_t RELAY_PIN = 4;       // D4 -> relay module IN
constexpr bool RELAY_ACTIVE_LOW = true; // false for active-HIGH modules
constexpr unsigned long START_DELAY_MS = 60000UL;
constexpr unsigned long PRESS_TIME_MS  = 500UL;

constexpr uint8_t RELAY_ON  = RELAY_ACTIVE_LOW ? LOW : HIGH;
constexpr uint8_t RELAY_OFF = RELAY_ACTIVE_LOW ? HIGH : LOW;

void setup() {
  // Preload the inactive output latch before enabling the output driver.
  // An external 10 kOhm pull resistor is still needed during reset/boot.
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  delay(START_DELAY_MS);

  digitalWrite(RELAY_PIN, RELAY_ON);
  digitalWrite(LED_BUILTIN, HIGH);
  delay(PRESS_TIME_MS);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  // Intentionally empty: no repeated pulses without a new startup/reset.
}
