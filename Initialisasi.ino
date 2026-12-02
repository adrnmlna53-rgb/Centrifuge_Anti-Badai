void initPins() {

  pinMode(lampuMerah, OUTPUT);
  pinMode(lampuHijau, OUTPUT);
  pinMode(HALL_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(lampuHijau, LOW);
  digitalWrite(lampuMerah, HIGH);
  digitalWrite(BUZZER_PIN, LOW);

  // ESC
  ESC.attach(pinMotor);
  ESC.writeMicroseconds(1000);
}

void initTFT() {

  uint16_t identifier = tft.readID();

  Serial.print("TFT ID = 0x");
  Serial.println(identifier, HEX);

  tft.begin(identifier);
  tft.setRotation(1);
}

void initInterrupts() {

  attachInterrupt(
    digitalPinToInterrupt(HALL_PIN),
    hallISR,
    FALLING);
}

void initPID() {

  EEPROM.get(ADDR_KP, Kp);
  EEPROM.get(ADDR_KI, Ki);
  EEPROM.get(ADDR_KD, Kd);

  if (isnan(Kp) || Kp < 0 || Kp > 100)
    Kp = 0.10;

  if (isnan(Ki) || Ki < 0 || Ki > 100)
    Ki = 0.02;

  if (isnan(Kd) || Kd < 0 || Kd > 100)
    Kd = 0.01;
}