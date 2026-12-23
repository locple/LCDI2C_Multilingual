/*
  Print English, Japanese, Finish, Russian UTF-8 text
  (NFC normalized) to 3 text LCDs via I2C (PCF8574).
  Class name: LCDI2C_Katakana
  - Internal character set: KatakanaROM
  - External character set: none (not use CGRAM)
  Class name: LCDI2C_LatinB
  - Internal character set: LatinROMB
  - External character set: Symbols
  Class name: LCDI2C_Cyrillic
  - Internal character set: CyrillicROM
  - External character set: Symbols
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Multilingual.h>

LCDI2C_Katakana lcd1(0x27, 20, 4);          // I2C address: 0x27; Not use language pack
LCDI2C_LatinB   lcd2(0x26, 16, 2, Symbols); // I2C address: 0x26; Language pack = Symbols
LCDI2C_Cyrillic lcd3(0x25, 16, 2, Symbols); // I2C address: 0x25; Language pack = Symbols

void setup() {
  lcd1.init(); lcd1.backlight();
  lcd2.init(); lcd2.backlight();
  lcd3.init(); lcd3.backlight();

  lcd1.println("Temperature:25°C");
  lcd1.println("In total:   ¥500");
  lcd1.println("テンプレチャー:   25°C");
  lcd1.println("プライス:      円500");

  lcd2.println("Lämpötila:  25°C");
  lcd2.println("Yhteensä:   €500");

  lcd3.println("Температура:20°C");
  lcd3.println("Цена:       €500");
}

void loop() {}