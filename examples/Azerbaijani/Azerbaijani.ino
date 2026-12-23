/*
  Display Azerbaijani UTF-8 text on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: GenericROM
  - External character set:	Azerbaijani
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Generic.h>         // or individual header file

// LCD1602; I2C address: 0x27;
// Language pack = Azerbaijani
LCDI2C_Generic lcd(0x27, 16, 2, Azerbaijani);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Çörək,süd Ödəniş");
  lcd.print("Məbləğ: 570₼");
}

void loop() {}