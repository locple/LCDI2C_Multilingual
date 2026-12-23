/*
  Display Portuguese string & UTF-8 symbols on LCD1602 (Latin-1 ROM) via I2C
  Required Latin-1 ROMs:
  - Hitachi HD44780U - ROM A02
  - Samsung KS0066 - ROM F06
  - Sitronix ST7066U - ROM 0R
  - Sunplus SPLC780D - ROM 12, ROM 54
  Class:  LCDI2C_Latin
  - Internal character set:  LatinROM
  - External character set:  Symbols
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Latin.h>           // or individual header file

// LCD1602 with Latin-1 ROM; I2C address = 0x27;
// Language pack = Symbols
LCDI2C_Latin lcd(0x27, 16, 2, Symbols);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Preço do café≈4€");  // symbols ≈ € (mapped in language pack "Symbols")
  lcd.print("◄");                   // symbol ◄ (mapped in "LatinROM")
  lcd.setCursor(7, 1);    // move cursor to (column 8, row 2)
  lcd.println((char) 0x9D);           // symbol ❤ (hasn't been mapped in "LatỉnROM")
  lcd.setCursor(15, 1);   // move cursor to (column 16, row 2)
  lcd.print("►");                   // symbol ► (mapped in "LatinROM")
}

void loop() {}