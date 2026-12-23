/*
  Display Western European (Latin-1 Supplement) text on LCD1602 (Latin-1 ROM) via I2C
  Requỉred Latin-1 ROMs:
  - Hitachi HD44780U - ROM A02
  - Samsung KS0066 - ROM F06
  - Sitronix ST7066U - ROM 0R
  - Sunplus SPLC780D - ROM 12, ROM 54
  Class:  LCDI2C_Latin
  - Internal character set:  LatinROM
  - External character set:  none (not use CGRAM)
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Latin.h>

// LCD1602 with Latin-1 ROM; I2C address = 0x27;
LCDI2C_Latin lcd(0x27, 16, 2);

void setup() {
  lcd.init(); lcd.backlight();

  // Print French (Latin-1)
  lcd.print("Ça température: 25±3°C");
  delay(3000); lcd.clear();

  // Print German (Latin-1)
  lcd.println("Ist das Wetter dafür schön?");
  delay(3000); lcd.clear();

  // Print Spanish (Latin-1)
  lcd.println("¿Cuál es la temp");
  lcd.println("España a 25°C");
  delay(3000); lcd.clear();

  // Print Norwegian (Latin-1)
  lcd.println("Når vil snøværet");
  lcd.print("≥ 25°C");
  delay(2000); lcd.clear();

  // Print Italian text with symbols (Latin-1)
  lcd.print("L'importo è: ");
  lcd.print((char) 0x91);   // print symbol ♪ (hasn't been mapped in "LatỉnROM")
  lcd.println((char) 0x96); // print symbol ♫ (hasn't been mapped in "LatỉnROM")
  lcd.print("1.5£ = π10²¥");
}

void loop() {}