/*
  Display Turkish UTF-8 text on LCD1602 (Latin-1 ROM) via I2C
  Required Latin-1 ROMs:
  - Hitachi HD44780U - ROM A02
  - Samsung KS0066 - ROM F06
  - Sitronix ST7066U - ROM 0R
  - Sunplus SPLC780D - ROM 12, ROM 54
  Class:  LCDI2C_Latin
  - Internal character set: LatinROM
  - External character set:	MissingTurkish
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Latin.h>

// LCD1602 with Latin-1 ROM; I2C address = 0x27;
// Language pack = MissingTurkish
LCDI2C_Latin lcd(0x27, 16, 2, MissingTurkish);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("İğdır ışığı: çiğ söğüş ₺9, 38°C");
}

void loop() {}