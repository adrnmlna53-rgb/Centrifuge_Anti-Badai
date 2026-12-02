// enum PIDMode {
//   PID_MENU,
//   STEP_MENU,
//   VALUE_MENU,
//   SAVE_MENU
// };

// PIDMode pidMode;

bool menuPID() {

  bool selesai = false;

  pidMode = PID_MENU;

  drawPIDMain();
  drawPIDValues();

  while (!selesai) {

    int xVal = analogRead(vRy);
    int yVal = analogRead(vRx);
    int swVal = analogRead(SW);

    unsigned long now = millis();

    //=================================================
    // PID MENU
    //=================================================
    if (pidMode == PID_MENU) {

      if (yVal > 1000 && now - lastMoveTime > debounceDelay) {

        if (pidIndex == 0)
          pidIndex = 3;
        else
          pidIndex--;

        drawPIDMain();

        lastMoveTime = now;
      }

      else if (yVal < 300 && now - lastMoveTime > debounceDelay) {

        pidIndex++;

        if (pidIndex > 3)
          pidIndex = 0;

        drawPIDMain();

        lastMoveTime = now;
      }

      // KANAN
      if (xVal < 300 && now - lastMoveTime > debounceDelay) {

        if (pidIndex == 3) {

          selesai = true;
        }

        else {

          pidMode = STEP_MENU;

          drawStepMenu();
        }

        lastMoveTime = now;
      }
    }

    //=================================================
    // STEP MENU
    //=================================================
    else if (pidMode == STEP_MENU) {

      if (yVal > 1000 && now - lastMoveTime > debounceDelay) {
        if (intervalIndex == 0) {

          if (pidIndex == 1)
            intervalIndex = 4;
          else
            intervalIndex = 3;

        } else {
          intervalIndex--;
        }

        pidStep = intervalList[intervalIndex];

        drawStepMenu();

        lastMoveTime = now;

      }

      else if (yVal < 300 && now - lastMoveTime > debounceDelay) {

        intervalIndex++;

        if (pidIndex == 1) {

          if (intervalIndex > 4)
            intervalIndex = 0;

        } else {

          if (intervalIndex > 3)
            intervalIndex = 0;
        }

        pidStep = intervalList[intervalIndex];

        drawStepMenu();

        lastMoveTime = now;
      }

      // KIRI = kembali PID MENU
      if (xVal > 700 && now - lastMoveTime > debounceDelay) {

        pidMode = PID_MENU;

        drawPIDMain();

        lastMoveTime = now;
      }

      // KANAN = masuk edit nilai
      else if (xVal < 300 && now - lastMoveTime > debounceDelay) {

        if (pidIndex == 0)
          tempValue = Kp;

        else if (pidIndex == 1)
          tempValue = Ki;

        else
          tempValue = Kd;

        pidMode = VALUE_MENU;

        drawValueMenu();

        lastMoveTime = now;
      }
    }

    //=================================================
    // VALUE MENU
    //=================================================
    else if (pidMode == VALUE_MENU) {

      // ATAS
      if (yVal > 1000 && now - lastMoveTime > debounceDelay) {

        tempValue += pidStep;

        drawValueMenu();

        lastMoveTime = now;
      }

      // BAWAH
      else if (yVal < 300 && now - lastMoveTime > debounceDelay) {

        tempValue -= pidStep;

        if (tempValue < 0)
          tempValue = 0;

        drawValueMenu();

        lastMoveTime = now;
      }

      // KIRI = step lebih kecil
      if (xVal > 700 && now - lastMoveTime > debounceDelay) {

        if (intervalIndex > 0) {

          intervalIndex--;

          pidStep = intervalList[intervalIndex];
        }

        drawValueMenu();

        lastMoveTime = now;
      }

      // KANAN = step lebih besar
      else if (xVal < 300 && now - lastMoveTime > debounceDelay) {

        if (intervalIndex < 4) {

          intervalIndex++;

          pidStep = intervalList[intervalIndex];
        }

        drawValueMenu();

        lastMoveTime = now;
      }

      // TOMBOL = SAVE
      if (swVal == 0) {

        delay(150);

        while (analogRead(SW) == 0)
          ;

        confirmIndex = 0;

        pidMode = SAVE_MENU;

        drawSaveMenu();
      }
    }

    //=================================================
    // SAVE MENU
    //=================================================
    else if (pidMode == SAVE_MENU) {

      // KIRI = OK
      if (xVal > 700 && now - lastMoveTime > debounceDelay) {

        confirmIndex = 0;

        drawSaveMenu();

        lastMoveTime = now;
      }

      // KANAN = BATAL
      else if (xVal < 300 && now - lastMoveTime > debounceDelay) {

        confirmIndex = 1;

        drawSaveMenu();

        lastMoveTime = now;
      }

      // TOMBOL
      if (swVal == 0) {

        delay(150);

        while (analogRead(SW) == 0)
          ;

        if (confirmIndex == 0) {

          if (pidIndex == 0) {

            Kp = tempValue;
            EEPROM.put(ADDR_KP, Kp);
          }

          else if (pidIndex == 1) {

            Ki = tempValue;
            EEPROM.put(ADDR_KI, Ki);
          }

          else if (pidIndex == 2) {

            Kd = tempValue;
            EEPROM.put(ADDR_KD, Kd);
          }

          drawPIDValues();

          pidMode = PID_MENU;

          drawPIDMain();
        }

        else {

          pidMode = VALUE_MENU;

          drawValueMenu();
        }
      }
    }

    delay(30);
  }

  return true;
}

void drawPIDMain() {

  tft.fillRect(0, 90, 320, 150, WHITE);

  String menu[4] = {
    "KP",
    "KI",
    "KD",
    "OK"
  };

  tft.setTextSize(2);

  for (byte i = 0; i < 4; i++) {

    if (pidIndex == i) {

      tft.fillRoundRect(
        20,
        100 + (i * 30),
        100,
        25,
        5,
        BLUE);

      tft.setTextColor(WHITE);
    }

    else {

      tft.fillRoundRect(
        20,
        100 + (i * 30),
        100,
        25,
        5,
        LIGHTGREY);

      tft.setTextColor(BLACK);
    }

    tft.setCursor(
      50,
      107 + (i * 30));

    tft.print(menu[i]);
  }

  tft.setTextColor(NAVY);
  tft.setTextSize(2);

  tft.setCursor(170, 95);
  tft.print("PID TUNING");

  drawPIDValues();
}

void drawPIDValues() {

  tft.fillRect(160, 120, 150, 100, WHITE);

  tft.setTextColor(BLACK);
  tft.setTextSize(2);

  tft.setCursor(170, 125);
  tft.print("KP:");
  tft.print(Kp, 3);

  tft.setCursor(170, 155);
  tft.print("KI:");
  tft.print(Ki, 4);

  tft.setCursor(170, 185);
  tft.print("KD:");
  tft.print(Kd, 3);
}

void drawStepMenu() {

  tft.fillRect(0, 90, 320, 150, WHITE);

  tft.setTextColor(BLUE);
  tft.setTextSize(2);

  tft.setCursor(30, 95);
  tft.print("PILIH INTERVAL");

  byte jumlahInterval = (pidIndex == 1) ? 5 : 4;

  for (byte i = 0; i < jumlahInterval; i++) {

    if (intervalIndex == i) {

      tft.fillRoundRect(
        30,
        120 + (i * 22),
        100,
        20,
        5,
        GREEN);

      tft.setTextColor(BLACK);
    }

    else {

      tft.fillRoundRect(
        30,
        120 + (i * 22),
        100,
        20,
        5,
        LIGHTGREY);

      tft.setTextColor(BLACK);
    }

    tft.setCursor(
      50,
      125 + (i * 22));

    tft.print(intervalList[i], 4);
  }
}

void drawValueMenu() {

  tft.fillRect(0, 90, 320, 150, WHITE);

  tft.setTextColor(BLUE);
  tft.setTextSize(2);

  if (pidIndex == 0)
    tft.setCursor(40, 95);

  if (pidIndex == 1)
    tft.setCursor(40, 95);

  if (pidIndex == 2)
    tft.setCursor(40, 95);

  if (pidIndex == 0)
    tft.print("SET KP");

  else if (pidIndex == 1)
    tft.print("SET KI");

  else
    tft.print("SET KD");

  tft.drawRect(
    40,
    130,
    150,
    40,
    BLACK);

  tft.setTextColor(RED);
  tft.setTextSize(3);

  tft.setCursor(55, 140);
  if (pidIndex == 1)
    tft.print(tempValue, 4);
  else
    tft.print(tempValue, 3);

  tft.setTextSize(2);
  tft.setTextColor(BLACK);

  tft.setCursor(40, 190);
  tft.print("STEP=");
  tft.print(pidStep, 3);
}

void drawSaveMenu() {

  tft.fillRect(0, 90, 320, 150, WHITE);

  tft.setTextColor(NAVY);
  tft.setTextSize(2);

  tft.setCursor(40, 100);
  tft.print("SIMPAN NILAI?");

  // OK
  if (confirmIndex == 0) {

    tft.fillRoundRect(
      50,
      150,
      80,
      35,
      5,
      GREEN);

    tft.setTextColor(BLACK);
  }

  else {

    tft.fillRoundRect(
      50,
      150,
      80,
      35,
      5,
      LIGHTGREY);

    tft.setTextColor(BLACK);
  }

  tft.setCursor(75, 160);
  tft.print("OK");

  // BATAL
  if (confirmIndex == 1) {

    tft.fillRoundRect(
      170,
      150,
      80,
      35,
      5,
      RED);

    tft.setTextColor(WHITE);
  }

  else {

    tft.fillRoundRect(
      170,
      150,
      80,
      35,
      5,
      LIGHTGREY);

    tft.setTextColor(BLACK);
  }

  tft.setCursor(185, 160);
  tft.print("BATAL");
}

void naikStep() {
  if (intervalIndex < 4) {
    intervalIndex++;
    pidStep = intervalList[intervalIndex];
  }
}

void turunStep() {
  if (intervalIndex > 0) {
    intervalIndex--;
    pidStep = intervalList[intervalIndex];
  }
}
