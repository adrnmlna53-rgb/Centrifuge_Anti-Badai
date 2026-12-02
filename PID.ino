unsigned long lastTime = 0;
float dt;
void updatePID() {

  unsigned long now = micros();

  dt = (now - lastTime) / 1000000.0;

  if (dt <= 0.000001) return;

  lastTime = now;

  // ERROR
  error = rpmPID - rpmFiltered;

  // HOLD ZONE
  // Setpoint 1000 RPM 999 - 1001 RPM = PWM HOLD, PWM terakhir dipertahankan
  if (rpmFiltered >= rpmPID - 2 && rpmFiltered <= rpmPID + 2) {

    pidOutput = 0;

    derivative = 0;

    ESC.writeMicroseconds(
      (int)pulsePWM);

    lastError = error;

    return;
  }

  // DERIVATIVE
  derivative =
    (error - lastError) / dt;

  derivative =
    constrain(
      derivative,
      -300,
      300);

  // INTEGRAL
  float tempIntegral =
    integral + (error * dt);

  float tempOutput =
    (Kp * error) + (Ki * tempIntegral) + (Kd * derivative);

  // ANTI WINDUP
  if (tempOutput > -1.0 && tempOutput < 1.0) {

    integral = tempIntegral;
  }

  integral =
    constrain(
      integral,
      -100,
      100);

  // PID
  pidOutput =
    (Kp * error) + (Ki * integral) + (Kd * derivative);


  // BATAS OUTPUT
  pidOutput =
    constrain(
      pidOutput,
      -1.0,
      1.0);

  // PWM STEP
  if (pidOutput > 0) {

    pulsePWM += 1;

  }

  else if (pidOutput < 0) {

    pulsePWM -= 1;
  }

  // BATAS PWM
  pulsePWM =
    constrain(
      pulsePWM,
      1025,
      1750);

  // ESC
  ESC.writeMicroseconds(
    (int)pulsePWM);

  // ERROR SEBELUMNYA
  lastError = error;
}

void updateSoftStart() {

  if (!softStart) return;

  if (millis() - lastRamp >= rampInterval) {

    lastRamp = millis();

    // NAIKKAN PWM PER 1
    if (pwmStart < pwmTarget) {

      pwmStart++;

      ESC.writeMicroseconds(
        pwmStart);

    }

    // SOFT START SELESAI
    else {

      pulsePWM = pwmTarget;

      softStart = false;

      // Reset PID saat PID mulai mengambil alih
      integral = 0;
      lastError = 0;
      lastTime = micros();

      Serial.println("Soft Start Selesai");
    }
  }
}