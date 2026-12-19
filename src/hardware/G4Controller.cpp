#include "G4Controller.h"
#include "../config.h"

void G4Controller::begin() {
  pinMode(Config::G4_PWM_PIN, OUTPUT);
  analogWrite(Config::G4_PWM_PIN, 0);
}
void G4Controller::setBrightness(uint8_t brightness) {
  analogWrite(Config::G4_PWM_PIN, brightness);
}
