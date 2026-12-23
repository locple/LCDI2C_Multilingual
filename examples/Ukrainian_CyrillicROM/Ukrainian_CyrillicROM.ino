/*
  Display Ukrainian UTF-8 text on LCD1602 (Cyrillic ROM) via I2C
  Required Cyrillic ROMs:
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  - Surenoo SLC Russian series
  Class:  LCDI2C_Cyrillic
  - Internal character set: CyrillicROM
  - External character set:	MissingUkrainian
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Cyrillic.h>

// LCD1602 with Cyrillic ROM; I2C address = 0x27;
// Language pack = MissingUkrainian
LCDI2C_Cyrillic lcd(0x27, 16, 2, MissingUkrainian);

void setup() {
  lcd.init();
  lcd.backlight();

  int tempe = 54;
  float price = 99.986;
  char buff[7];
  dtostrf(price, 2, 2, buff);

  //lcd.print("ҐґЄєІіЇї");
  lcd.println("Гріє ґрунт: " + String(tempe) + "°C");
  lcd.print("Копії: "); lcd.print(buff); lcd.println("₴");
}

void loop() {}