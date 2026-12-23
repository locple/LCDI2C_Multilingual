/*
  Display Russian and Polish UTF-8 text on LCD1602 (Cyrillic ROM) via I2C
  Required Cyrillic ROMs:
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  - Surenoo SLC Russian series
  Class name: LCDI2C_Cyrillic
  - Internal character set: CyrillicROM
  - External character set: Polish
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Cyrillic.h>

// LCD1602 with Cyrillic ROM; I2C address = 0x27;
// Language pack = Polish
LCDI2C_Cyrillic lcd(0x25, 16, 2, Polish);

void setup() {
  lcd.init(); lcd.backlight();
  lcd.println("Температура:20°C");
  lcd.println("Dochód całkowity");
}

void loop() {}