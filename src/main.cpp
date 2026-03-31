#include <Arduino.h>
#include <debug.h>
#include <lcd.h>
#include <led.h>
#include <relay.h>

void setup() {
  Debug::initialize();
  Relay::initialize();
  Led::initialize();
  Lcd::initialize();
}

void loop() {
  Relay::update();
  Led::update();
  Lcd::update();
}
