// Warna TFT
#define CONFIG_H
#define BLACK 0x0000
#define NAVY 0x000F
#define DARKGREEN 0x03E0
#define DARKCYAN 0x03EF
#define MAROON 0x7800
#define PURPLE 0x780F
#define OLIVE 0x7BE0
#define LIGHTGREY 0xC618
#define DARKGREY 0x7BEF
#define BLUE 0x001F
#define GREEN 0x07E0
#define CYAN 0x07FF
#define RED 0xF800
#define MAGENTA 0xF81F
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define ORANGE 0xFD20
#define GREENYELLOW 0xAFE5
#define PINK 0xF81F
 
float suhu;
String tanggal;
int pulsePWM = 1000;

// ukuran TFT
const unsigned int imageWidth = 240;
const unsigned int imageHeight = 240;
const unsigned int screenWidth = 320;
const unsigned int screenHeight = 240;
unsigned int xAwal, yAwal, xAkhir, yAkhir;
int16_t x, y;
uint16_t w, h;
byte tinggiTulisan = 28;
uint16_t ID = 0x9341;  // force ID
byte ukuranTeks;
unsigned int rpm;
unsigned int waktu;

// Epprom
#define ADDR_KP 0
#define ADDR_KI 4
#define ADDR_KD 8
#define ADDR_LASTFILE 12

// RPM SENSOR HALL
#define HALL_PIN 2
volatile unsigned long lastPulseTime = 0;
volatile unsigned long pulseInterval = 0;
volatile unsigned long pulseCounter = 0;
float rpmActual = 0;
float rpmFiltered = 0;

// PID
float pidStep = 0.01;
float Kp = 0.10;
float Ki = 0.0000;
float Kd = 0.01;
float error = 0;
float lastError = 0;
float integral = 0;
unsigned long lastPID = 0;
float derivative = 0;
float pidOutput = 0;
//==========================
// SOFT START
//==========================
bool softStart = false;

int pwmStart = 1016;
int pwmTarget = 1025;

unsigned long lastPWMChange = 0;
int rpmTarget = 0;
int rpmPID = 0;

unsigned long lastRPMRamp = 0;

unsigned long lastRamp = 0;
const unsigned long rampInterval = 50;   // ms
const float intervalList[5] = {
  1.0,
  0.1,
  0.01,
  0.001,
  0.0001
};

float suhuMLX = 0;
float suhuKalibrasi = 0;

// PID TUNING MENU
byte pidIndex = 0;
byte confirmIndex = 0;
float tempValue = 0;
enum PIDMode {
  PID_MENU,
  STEP_MENU,
  VALUE_MENU,
  SAVE_MENU
};
PIDMode pidMode = PID_MENU;

byte intervalIndex = 4;

// Pin Arduino
#define BUZZER_PIN 7
#define pinMotor 4 
#define lampuMerah 10
#define lampuHijau 11

#define SSpin 53
#define LCD_CS 40
#define LCD_CD 38
#define LCD_WR 37
#define LCD_RD 39
#define LCD_RESET 42

#define LCD_D0 44
#define LCD_D1 45
#define LCD_D2 46
#define LCD_D3 47
#define LCD_D4 48
#define LCD_D5 49
#define LCD_D6 41
#define LCD_D7 43

// Kotak nilai
unsigned int valueTop = 1000; 
unsigned int valueBottom = 0;
unsigned int prevValueTop = 10;  // nilai awal tidak mungkin tercapai
unsigned int prevValueBottom = 10;
unsigned int rpmMin = 400;   //1037;
unsigned int rpmMax = 1200;  //1053;

// Pilihan aktif: 0 = atas, 1 = bawah
byte selectedBox = 0;

// Untuk debounce joystick
unsigned long lastMoveTime = 0;
const int debounceDelay = 100;

// Joystick pins
#define SW A11
#define vRx A9
#define vRy A10