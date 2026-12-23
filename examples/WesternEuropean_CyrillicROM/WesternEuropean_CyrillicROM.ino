/*
  Display Western European (Latin-1 Supplement) text on LCD1602 (Cyrillic ROM) via I2C
  Requỉred Latin-1 ROMs:
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  - Surenoo SLC Russian series
  Class:  LCDI2C_Cyrillic
  - Internal character set:  CyrillicROM
  - External character set:  Latin
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Cyrillic.h>

// LCD1602 with Cyrillic ROM; I2C address = 0x27;
// Language pack = Latin
LCDI2C_Cyrillic lcd(0x27, 16, 2, Latin);

void setup() {
  lcd.init(); lcd.backlight();

  // Print Russian (Cyrillic)
  lcd.println("Температура в Москве: 17±2°C");
  delay(3000); lcd.clear();

  // Print French (Latin-1)
  lcd.print("Ça température: 25±3°C");
  delay(3000); lcd.clear();

  // Print German (Latin-1)
  lcd.println("Ist das Wetter dafür schön?");
  delay(3000); lcd.clear();

  // Print Spanish (Latin-1)
  lcd.println("¿Cuál es la temp");
  lcd.println("España a 25°C");
  delay(3000);

  // Print Norwegian (Latin-1) across entire screen
  lcd.print("Når vil snøværet");
  lcd.print("stoppe? Snøpris↑");
  delay(3000); lcd.clear();

  // Print Italian (Latin-1) & Russian (Cyrillic)
  lcd.print("L'importo è: ");
  lcd.println("9°C");
  lcd.print("До свидания!");
}

void loop() {}