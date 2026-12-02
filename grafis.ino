void utama() {
  digitalWrite(lampuHijau, 1);
  digitalWrite(lampuMerah, 0);
  tft.fillRect(75, 80, 200, 20, WHITE);

  tft.setTextColor(NAVY);
  tft.setTextSize(5);
  for (byte i = 3; i >= 1; i--) {
    tft.fillRect(0, 100, 320, 200, WHITE);
    String teks = String(i);
    getTextBounds(teks, 5);
    tft.setCursor((320 - w) / 2, 125);
    tft.print(i);
    delay(1000);
  }

  tft.fillRect(0, 90, 320, 200, WHITE);
  bmpDraw("bmp/banner.bmp", 0, 0);
  tft.drawFastVLine(160, 100, 150, BLACK);
  tft.drawFastHLine(0, 165, 320, BLACK);

  // Gambar Kotak Setpoint
  tft.fillRoundRect(30, 90, 100, 28, 8, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  getTextBounds("SETPOINT", 2);
  tft.setCursor(30 + (100 - w) / 2, 97);
  tft.print("SETPOINT");

  // Gambar kotak Suhu
  tft.fillRoundRect(190, 90, 100, 28, 8, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  getTextBounds("SUHU", 2);
  tft.setCursor(190 + (100 - w) / 2, 97);
  tft.print("SUHU");

  // Gambar Kotak Aktual
  tft.fillRoundRect(30, 175, 100, 28, 8, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  getTextBounds("AKTUAL", 2);
  tft.setCursor(30 + (100 - w) / 2, 182);
  tft.print("AKTUAL");

  // Gambar Kotak Waktu
  tft.fillRoundRect(190, 175, 100, 28, 8, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  getTextBounds("WAKTU", 2);
  tft.setCursor(190 + (100 - w) / 2, 182);
  tft.print("WAKTU");

  // AREA NILAI SETPOINT
  tft.fillRect(10, 125, 140, 40, WHITE);
  String rpmSet = String(rpm);
  tft.setTextColor(BLACK);
  tft.setTextSize(3);
  getTextBounds(rpmSet, 3);
  tft.setCursor((160 - w) / 2, 135);
  tft.print(rpmSet);

  // // PID
  // integral = 0;
  // lastError = 0;
  // lastTime = micros();

  // //ubah RPM menjadi delaymicrosend
  // // pulsePWM = rpmToPulseWidth(rpm, 2200, 12.0);  // KV=2200, tegangan=12V
  // pulsePWM = 1025;
  // Serial.print("Nilai RPM = ");
  // Serial.print(rpm);
  // Serial.print(", pulsa = ");
  // Serial.println(pulsePWM);


  // for (int speed = 1016; speed <= pulsePWM; speed++) {
  //   ESC.writeMicroseconds(speed);
  //   delay(100);  // Atur percepatan (50 ms per step)
  // }

  ESC.writeMicroseconds(1000);
  delay(1000);  // beri waktu ESC benar-benar idle

  // Reset PID
  integral = 0;
  lastError = 0;
  lastTime = micros();

  // Soft Start
  pwmStart = 1050;
  pwmTarget = 1062;
  pulsePWM = pwmStart;
  softStart = true;
  lastRamp = millis();
  rpmTarget = rpm;
  rpmPID = 0;

  Serial.print("Nilai RPM = ");
  Serial.print(rpm);
  Serial.print(", PWM Awal = ");
  Serial.println(pwmTarget);
  unsigned int totalSeconds = waktu * 60;
  unsigned int displayMinutes = totalSeconds / 60;
  unsigned int displaySeconds = totalSeconds % 60;
  char buffer[6];
  sprintf(buffer, "%02d:%02d", displayMinutes, displaySeconds);

  // Kotak Waktu
  String TulisWaktu = String(buffer);
  tft.setTextColor(RED);
  tft.setTextSize(3);
  tft.setCursor(190, 215);
  tft.print(TulisWaktu);

  setTime(0, 0, 0, 1, 1, 2025);

  unsigned long lastSecond = millis();
  unsigned long lastDisplay = millis();
  unsigned long lastTemp = millis();

  while (totalSeconds > 0) {
    if (millis() - lastRPMRamp >= 10) {

      if (rpmPID < rpmTarget)
        rpmPID += 20;

      if (rpmPID > rpmTarget)
        rpmPID = rpmTarget;

      lastRPMRamp = millis();
    }
    updateRPM();

    updateSoftStart();

    if (!softStart) {

      if (millis() - lastPID >= 100) {

        updatePID();

        lastPID = millis();
      }
    }

    // Baca dan kalibrasi suhu setiap 1000 ms
    if (millis() - lastTemp >= 1000) {

      lastTemp = millis();

      // Membaca suhu asli MLX90614
      suhuMLX = mlx.readObjectTempC();

      // Koreksi berdasarkan persamaan kalibrasi
      suhuKalibrasi = (1.0158 * suhuMLX) - 0.4442;

      // Menggunakan suhu hasil kalibrasi
      suhu = suhuKalibrasi;
    }

    // Update TFT setiap 250 ms
    if (millis() - lastDisplay >= 250) {

      lastDisplay = millis();

      // RPM Aktual
      tft.fillRect(10, 205, 140, 35, WHITE);
      String rpmText = String((int)rpmFiltered);
      getTextBounds(rpmText, 3);
      tft.setTextColor(RED);
      tft.setTextSize(3);
      tft.setCursor((160 - w) / 2, 215);
      tft.print(rpmText);

      // Suhu
      tft.fillRect(165, 125, 140, 38, WHITE);
      String suhuText = String(suhu, 1);
      getTextBounds(suhuText, 3);
      tft.setTextColor(BLACK);
      tft.setTextSize(3);
      tft.setCursor(160 + (160 - w) / 2 - 5, 135);
      tft.print(suhuText);
      tft.setTextSize(2);
      tft.print(" C");
    }

    // Countdown dan simpan data setiap 1 detik
    if (millis() - lastSecond >= 1000) {

      lastSecond += 1000;

      totalSeconds--;

      displayMinutes = totalSeconds / 60;
      displaySeconds = totalSeconds % 60;

      sprintf(buffer, "%02d:%02d", displayMinutes, displaySeconds);

      tft.fillRect(170, 205, 140, 40, WHITE);
      tft.setTextColor(RED);
      tft.setTextSize(3);
      tft.setCursor(185, 215);
      tft.print(buffer);

      simpanData();
    }
    yield();
  }

  // Tampilkan waktu
  tft.fillRect(180, 210, 120, 35, WHITE);
  tft.setTextColor(RED);
  tft.setTextSize(3);
  tft.setCursor(190, 215);
  tft.print("00:00");

  //matikan motor
  ESC.writeMicroseconds(1000);
  integral = 0;
  lastError = 0;
  error = 0;
  delay(1000);  // Tunggu 1 detik

  //buzzer bunyai lima kali

  // Tampilkan Tulisan Selesai
  tft.fillScreen(WHITE);
  tft.setTextColor(MAROON);
  tft.setTextSize(4);
  getTextBounds("SELESAI", 4);
  tft.setCursor((320 - w) / 2 - 5, (240 - h) / 2);
  tft.print("SELESAI");

  // Buzzer
  for (int i = 0; i < 6; i++) {
    tone(BUZZER_PIN, 1200);  // Nada 1000 Hz
    delay(200);              // Durasi bunyi
    noTone(BUZZER_PIN);      // Matikan buzzer
    delay(200);              // Jeda antar bunyi
  }

  digitalWrite(lampuHijau, 0);
  digitalWrite(lampuMerah, 1);
  delay(2000);
}

void opsi() {
  tft.fillRect(0, 90, 320, 200, WHITE);
  tft.fillRect(20, 150, 100, 30, WHITE);

  bool ok = 0;
  byte pilihan = 0;

  // Gambar kotak kiri
  tft.fillRoundRect(10, 135, 140, 40, 10, BLUE);
  tft.setTextColor(PINK);
  tft.setTextSize(3);
  getTextBounds("LANJUT", 3);
  tft.setCursor((160 - w - 15) / 2, 145);
  tft.print("LANJUT");

  tft.fillRoundRect((160 - 140) / 2 + 160, 135, 140, 40, 10, MAROON);
  tft.setTextColor(GREEN);
  tft.setTextSize(3);
  getTextBounds("SELESAI", 3);
  tft.setCursor((160 - w - 15) / 2 + 160, 145);
  tft.print("SELESAI");

  tft.drawRoundRect(10 - 1, 135 - 1, 140 + 2, 40 + 2, 11, RED);
  tft.drawRoundRect(10 - 2, 135 - 2, 140 + 4, 40 + 4, 12, RED);

  unsigned int swValue = 100;

  // tambah dan kurang nilai
  while (ok != 1) {
    swValue = analogRead(SW);
    int yVal = analogRead(vRy);

    unsigned long now = millis();

    // Naikkan/turunkan nilai
    if (yVal > 1000 && now - lastMoveTime > debounceDelay) {
      pilihan = pilihan + 1;
      if (pilihan == 2) pilihan = 0;
      highlightBox(pilihan);
      lastMoveTime = now;
    } else if (yVal < 300 && now - lastMoveTime > debounceDelay) {
      pilihan = pilihan - 1;
      if (pilihan == 255) pilihan = 1;
      highlightBox(pilihan);
      lastMoveTime = now;
    }

    if (swValue == 0 && now - lastMoveTime > debounceDelay) {
      ok = 1;
      lastMoveTime = now;
    }

    Serial.println(pilihan);
    delay(100);
  }

  if (pilihan == 0) {
    pengaturan();
    utama();
  } else {
    tft.fillRect(0, 90, 320, 200, WHITE);
    Serial.println("DONE");
    tft.setTextColor(NAVY);
    tft.setTextSize(5);
    getTextBounds("SELESAI", 5);
    x = (320 - w - (5 * 5)) / 2;
    tft.setCursor(x, 150);
    tft.print("SELESAI");
  }
}

void highlightBox(bool pilihan) {
  if (pilihan == 0) {
    tft.drawRoundRect(10 - 1, 135 - 1, 140 + 2, 40 + 2, 11, RED);
    tft.drawRoundRect(10 - 2, 135 - 2, 140 + 4, 40 + 4, 12, RED);

    tft.drawRoundRect(160 + 10 - 1, 135 - 1, 140 + 2, 40 + 2, 11, WHITE);
    tft.drawRoundRect(160 + 10 - 2, 135 - 2, 140 + 4, 40 + 4, 12, WHITE);
  } else {
    tft.drawRoundRect(10 - 1, 135 - 1, 140 + 2, 40 + 2, 11, WHITE);
    tft.drawRoundRect(10 - 2, 135 - 2, 140 + 4, 40 + 4, 12, WHITE);

    tft.drawRoundRect(160 + 10 - 1, 135 - 1, 140 + 2, 40 + 2, 11, RED);
    tft.drawRoundRect(160 + 10 - 2, 135 - 2, 140 + 4, 40 + 4, 12, RED);
  }
}

void drawBoxes() {
  tft.setTextColor(YELLOW);
  tft.setTextSize(2);
  tft.drawRect(180, 120 - 10, 135, 40, 0x0000);  // kotak atas
  tft.drawRect(180, 180 - 10, 135, 40, 0x0000);  // kotak bawah

  tft.fillRoundRect(265, 215, 40, 20, 4, BLUE);
  tft.setCursor(273, 218);
  tft.print("OK");
}

void highlightSelectedBox() {
  tft.setTextColor(YELLOW);
  tft.setTextSize(2);
  if (selectedBox == 0) {
    tft.drawRect(178, 108, 139, 44, RED);  // highlight merah
    tft.drawRect(179, 109, 137, 42, RED);  // highlight merah

    tft.drawRect(178, 168, 139, 44, WHITE);  // putih
    tft.drawRect(179, 169, 137, 42, WHITE);  // putih

    tft.fillRoundRect(265, 215, 40, 20, 4, BLUE);
    tft.setCursor(273, 218);
    tft.print("OK");
  } else if (selectedBox == 1) {
    tft.drawRect(178, 108, 139, 44, WHITE);  // highlight merah
    tft.drawRect(179, 109, 137, 42, WHITE);  // highlight merah

    tft.drawRect(178, 168, 139, 44, RED);  // putih
    tft.drawRect(179, 169, 137, 42, RED);  // putih

    tft.fillRoundRect(265, 215, 40, 20, 4, BLUE);
    tft.setCursor(273, 218);
    tft.print("OK");
  } else {
    tft.drawRect(178, 108, 139, 44, WHITE);  // highlight merah
    tft.drawRect(179, 109, 137, 42, WHITE);  // highlight merah

    tft.drawRect(178, 168, 139, 44, WHITE);  // putih
    tft.drawRect(179, 169, 137, 42, WHITE);  // putih

    tft.fillRoundRect(265, 215, 40, 20, 4, RED);
    tft.setCursor(273, 218);
    tft.print("OK");
  }
}

void logoAwal() {
  tft.fillScreen(WHITE);
  bmpDraw("bmp/CENTRI~1.bmp", (320 - 165) / 2, (240 - 206) / 2);
  delay(2000);

  tft.fillScreen(WHITE);
  bmpDraw("bmp/univ.bmp", (320 - 120) / 2, (240 - 120) / 2);
  delay(2000);
}

void getTextBounds(String Str, byte sizes) {
  int widths = 6;
  int heights = 8;

  unsigned int jumlahKarakter = Str.length();
  w = jumlahKarakter * widths * sizes;
  h = heights * sizes;
}


void pengaturan() {
  tft.fillRect(0, 90, 320, 200, WHITE);
  Serial.println("Pengaturan");
  tft.setTextColor(NAVY);
  tft.setTextSize(2);
  getTextBounds("PENGATURAN", 2);
  x = (320 - w) / 2;
  tft.setCursor(x, 80);
  tft.print("PENGATURAN");

  //  tft.drawFastVLine(320/2,0,240,BLACK);

  tft.setTextSize(2);
  tft.setTextColor(BLACK);
  tft.setCursor(10, 120);
  tft.print("Kecepatan(RPM)");
  tft.setCursor(10, 180);
  tft.print("Waktu (menit)");

  drawBoxes();
  prevValueTop = 10;  // nilai awal tidak mungkin tercapai
  prevValueBottom = 10;
  selectedBox = 0;
  highlightSelectedBox();
  drawValues(0);
  drawValues(1);
  unsigned int swValue = 100;
  bool ok = 0;
  while (ok != 1) {
    swValue = analogRead(SW);
    int xVal = analogRead(vRx);
    int yVal = analogRead(vRy);
    /*
      Serial.print("swValue = ");
      Serial.print(swValue);
      Serial.print(", vRx = ");
      Serial.print(xVal);
      Serial.print(", vRy = ");
      Serial.println(yVal);
    */

    unsigned long now = millis();

    // Navigasi naik/turun
    if (xVal > 700 && now - lastMoveTime > debounceDelay) {
      if (selectedBox > 0) selectedBox--;
      else if (selectedBox == 0) selectedBox = 2;
      highlightSelectedBox();
      lastMoveTime = now;
    } else if (xVal < 300 && now - lastMoveTime > debounceDelay) {
      if (selectedBox < 2) selectedBox++;
      else if (selectedBox == 2) selectedBox = 0;
      highlightSelectedBox();
      lastMoveTime = now;
    }

    // tambah/kurang nilai
    if (yVal < 300 && now - lastMoveTime > debounceDelay) {
      if (selectedBox == 0 && valueTop != 0) valueTop -= 50;
      else if (selectedBox == 1 && valueBottom != 0) valueBottom -= 1;
      if (valueTop < rpmMin) valueTop = rpmMax;
      if (valueBottom > 120) valueBottom = 0;

      drawValues(selectedBox);
      lastMoveTime = now;
    } else if (yVal > 1000 && now - lastMoveTime > debounceDelay) {
      if (selectedBox == 0) valueTop += 50;
      if (selectedBox == 1) valueBottom += 1;
      if (valueTop > rpmMax) {
        valueTop = rpmMin;
      }
      if (valueBottom > 120) {
        valueBottom = 0;
      }

      drawValues(selectedBox);
      lastMoveTime = now;
    }

    if (selectedBox == 2 && swValue == 0 && valueTop != 0 && valueBottom != 0) ok = 1;
    rpm = valueTop;
    waktu = valueBottom;
    updateRPM();

    delay(100);
  }

  tft.setCursor(20, 220);
  tft.setTextSize(2);
  tft.setTextColor(BLUE);
  tft.print("Tersimpan!");
  Serial.println("Selesai");
  delay(2000);
}

void drawValues(byte box) {
  tft.setTextColor(0x0000, 0xFFFF);  // teks hitam dengan latar putih
  tft.setTextSize(2);

  if (box == 0 && prevValueTop != valueTop) {
    tft.fillRect(181, 111, 133, 38, WHITE);
    String teks = String(valueTop);
    getTextBounds(teks, 2);

    tft.setCursor(180 + (135 - w) / 2, 120);
    tft.print(valueTop);
    prevValueTop = valueTop;
  }

  else if (box == 1 && prevValueBottom != valueBottom) {
    tft.fillRect(181, 171, 133, 38, WHITE);
    String teks = String(valueBottom);
    getTextBounds(teks, 2);

    tft.setCursor(180 + (135 - w) / 2, 180);
    tft.print(valueBottom);
    prevValueBottom = valueBottom;
  }
}

void Error(String teksError) {
  Serial.println(teksError);
  byte jumlahKarakter = teksError.length();
  w = jumlahKarakter * 8 * 1;
  Serial.println(w);

  tft.fillRect(0, 220, 320, 30, WHITE);
  tft.setTextColor(RED);
  byte ukuranTeks = 1;
  tft.setTextSize(ukuranTeks);
  tft.setCursor(70, 215);
  tft.print(teksError);
  delay(100);
  while (1)
    ;
}
