/*
  Display Ukrainian UTF-8 text on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: ASCIICyrillic (automatic setting)
  - External character set:	Ukrainian
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Generic.h>

// LCD1602; I2C address = 0x27
// Language pack = Ukrainian
LCDI2C_Generic lcd(0x27, 16, 2, Ukrainian);

void setup() {
  lcd.init();
  lcd.backlight();

  int tempe = 54;
  float price = 99.986;
  char buff[7];
  dtostrf(price, 2, 2, buff);

  //lcd.print("ҐґЄєІіЇї");
  lcd.println("Гріє ґрунт: " + String(tempe) + "°C");
  lcd.print("Копії: "); lcd.print(buff);
  lcd.println("₴"); // This character is replaced because CGRAM is full
}

void loop() {}