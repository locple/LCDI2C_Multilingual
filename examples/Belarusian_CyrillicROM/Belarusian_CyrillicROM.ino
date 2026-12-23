/*
  Display Belarusian UTF-8 text on LCD1602 (Cyrillic ROM) via I2C
  Required Cyrillic ROMs:
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  - Surenoo SLC Russian series
  Class:  LCDI2C_Cyrillic
  - Internal character set:	CyrillicROM
  - External character set:	MissingBelarusian
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Cyrillic.h>        // or individual header file

// LCD1602 with Cyrillic ROM; I2C address = 0x27;
// Language pack = MissingBelarusian
LCDI2C_Cyrillic lcd(0x27, 16, 2, MissingBelarusian);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Іўе ўзʼеў яблык: 9 Br, -5°C");
}

void loop() {}