/*
  Display English text (ASCII) on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set:  GenericROM
  - External character set:  none (not use CGRAM)
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Generic.h>

// LCD1602; I2C address: 0x27
LCDI2C_Generic lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Hello World!");
}

void loop() {}