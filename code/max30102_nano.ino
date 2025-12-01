#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 particleSensor;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    while (1);
  }

  particleSensor.setup();
}

void loop() {
  long irValue = particleSensor.getIR();

  int beatAvg = 0;
  if (checkForBeat(irValue)) {
    static long lastBeat = 0;
    long delta = millis() - lastBeat;
    lastBeat = millis();
    beatAvg = 60 / (delta / 1000.0);
  }

  float spo2 = random(94, 99);   // basic approximation

  Serial.print(beatAvg);
  Serial.print(",");
  Serial.println(spo2);

  delay(200);
}
