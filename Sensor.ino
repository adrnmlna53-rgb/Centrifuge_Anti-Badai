void initSensor() {
  Serial.println("Init MLX");
  if (!mlx.begin()) {
    Serial.println("MLX error");
    Error("Error!Contact Customer Service");
  }
  Serial.println("MLX OK");
}

int rpmToPulseWidth(int targetRPM, int kv, float voltage) {
  float maxRPM = kv * voltage;
  float fraction = (float)targetRPM / maxRPM;
  if (fraction < 0) fraction = 0;
  if (fraction > 1) fraction = 1;
  int pulseWidth = 1000 + (int)(fraction * 1000);
  return pulseWidth;
}

void hallISR() {
  unsigned long now = micros();
  if (now - lastPulseTime < 8000)
    return;
  pulseInterval = now - lastPulseTime;
  lastPulseTime = now;
}

void updateRPM() {
  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 100) {
    lastUpdate = millis();
    unsigned long interval;
    unsigned long lastPulse;

    noInterrupts();
    interval = pulseInterval;
    lastPulse = lastPulseTime;
    interrupts();
    if ((micros() - lastPulse) > 500000) {
      rpmActual = 0;

      // Jangan langsung dibuat nol
      rpmFiltered *= 0.95;

      if (rpmFiltered < 5)
        rpmFiltered = 0;
    } else if (interval > 0) {
      rpmActual = (60000000.0 / interval) / 3;

      rpmFiltered =
        (0.9 * rpmFiltered) + (0.1 * rpmActual);
    }
          // Serial.print("Interval = ");
      // Serial.print(interval);
      // Serial.print(" us");
      // Serial.print(" RPM = ");
      // Serial.println(rpmFiltered);
  }
}

