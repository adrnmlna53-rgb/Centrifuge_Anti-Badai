#include <TimeLib.h>
#include <SPI.h>
#include <SD.h>
#include <SPFD5408_Adafruit_GFX.h>     // Core graphics library
#include <SPFD5408_Adafruit_TFTLCD.h>  // Hardware-specific library
#include <Adafruit_MLX90614.h>
#include <Servo.h>
#include <EEPROM.h>
#include "config.h"
Servo ESC;  // objek servo untuk mengontrol ESC
Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);
Adafruit_MLX90614 mlx = Adafruit_MLX90614();
//SD CARD
File file;
char namaFile[40];
String filename;

void setup() {
  Serial.begin(115200);
  Serial.println("===== START =====");
  initPID();
  Serial.print(F("ID = 0x"));
  Serial.println(ID, HEX);
  Serial.println(F("CENTRIFUGE UMRAH"));
  initPins();
  initTFT();
  initInterrupts();
  initSD();
  logoAwal();
  initSensor();
  buatFile();
}

void loop() {
  tft.fillScreen(WHITE);
  bmpDraw("bmp/banner.bmp", 0, 0);
  if (menuPID()) {
    pengaturan();
    utama();
  }
}