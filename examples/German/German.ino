/*
  Display German UTF-8 text to LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: GenericROM
  - External character set:	German
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Generic.h>         // or individual header file

// LCD1602; I2C address: 0x27; Language pack = German
LCDI2C_Generic lcd(0x27, 16, 2, German);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Wärme & Öl: 24°C");
  lcd.print("Übersüßes:  15€");
}

void loop() {}