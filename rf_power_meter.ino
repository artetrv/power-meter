#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const int DETECTOR_PIN = A0;
const int ATT_HIGH_PIN = 2;
const int ATT_LOW_PIN  = 3;

const float VREF = 5.00;

const float slope       = -0.022160;
const float intercept   =  0.3172;
const float DET_MIN_DBM = -35.0;
const float DET_MAX_DBM =  -5.0;
const float ATT_HIGH_DB =  20.0;
const float ATT_LOW_DB  =   0.0;

float readVoltage() {
  long total = 0;
  for (int i = 0; i < 64; i++) {
    total += analogRead(DETECTOR_PIN);
    delayMicroseconds(500);
  }
  return (total / 64.0) * VREF / 1023.0;
}

void lcdLine(int row, String text) {
  while (text.length() < 20) text += ' ';
  lcd.setCursor(0, row);
  lcd.print(text.substring(0, 20));
}

int readAttSwitch() {
  bool isHigh = digitalRead(ATT_HIGH_PIN) == LOW;
  bool isLow  = digitalRead(ATT_LOW_PIN)  == LOW;
  if (isHigh && !isLow) return 1;
  if (isLow && !isHigh) return 0;
  return -1;
}

void setup() {
  Serial.begin(9600);
  pinMode(ATT_HIGH_PIN, INPUT_PULLUP);
  pinMode(ATT_LOW_PIN,  INPUT_PULLUP);
  lcd.init();
  lcd.backlight();
  lcdLine(0, "  RF Power Meter");
  lcdLine(1, "  805 MHz");
  lcdLine(2, "");
  lcdLine(3, "");
  delay(1500);
}

void loop() {
  int att = readAttSwitch();

  if (att < 0) {
    lcdLine(0, "RF Meter  Att: ??");
    lcdLine(1, "Check ATT switch");
    lcdLine(2, "");
    lcdLine(3, "");
    delay(300);
    return;
  }

  float attDB = (att == 1) ? ATT_HIGH_DB : ATT_LOW_DB;

  analogRead(DETECTOR_PIN);
  float v = readVoltage();
  float detDBm = (v - intercept) / slope;
  float powerDBm = detDBm + attDB;

  lcdLine(0, "RF Meter  Att: " + String(attDB, 0) + " dB");

  if (detDBm > DET_MAX_DBM) {
    lcdLine(1, "** OVER RANGE **");
    lcdLine(2, "Reduce input power");
  } else if (detDBm < DET_MIN_DBM) {
    lcdLine(1, "** LOW SIGNAL **");
    lcdLine(2, "");
  } else {
    lcdLine(1, "Power: " + String(powerDBm, 1) + " dBm");
    float watts = pow(10.0, (powerDBm - 30.0) / 10.0);
    if (watts >= 1.0)        lcdLine(2, "       " + String(watts, 2) + " W");
    else if (watts >= 0.001) lcdLine(2, "       " + String(watts * 1000.0, 2) + " mW");
    else                     lcdLine(2, "       " + String(watts * 1e6, 2) + " uW");
  }

  lcdLine(3, "Vout: " + String(v, 3) + " V");

  Serial.print("Att="); Serial.print(attDB, 1);
  Serial.print(" V=");  Serial.print(v, 4);
  Serial.print(" P=");  Serial.print(powerDBm, 2);
  Serial.println(" dBm");

  delay(300);
}
