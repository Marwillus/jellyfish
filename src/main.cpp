#include "controller/LampController.h"

LampController lamp;

void setup() {
  lamp.begin(millis());
}

void loop() {
  lamp.update(millis());
}
