/*
  Display Azerbaijani UTF-8 text on LCD1602 (Latin-1 ROM version B) via I2C
  Required Latin-1 ROMs (version B):
  - Sitronix ST7066 - ROM 0B
  - Wuxi AIP31066 - ROM W2
  - Surenoo SLC European series
  Class:  LCDI2C_LatinB
  - Internal character set: LatinROMB
  - External character set:	MissingAzerbaijani
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_LatinB.h>          // or individual header file

// LCD1602 with Latin-1 ROM version B;
// I2C address = 0x27; Language pack = MissingAzerbaijani
LCDI2C_LatinB lcd(0x27, 16, 2, MissingAzerbaijani);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Göygöl işığı: 5€");
  lcd.print("düşbərə 8₼, 35°C");
}

void loop() {}