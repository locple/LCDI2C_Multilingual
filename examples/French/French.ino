/*
  Display French UTF-8 text on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: GenericROM
  - External character set:	French
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Generic.h>         // or individual header file

// LCD1602; I2C address: 0x27; Language pack = French
LCDI2C_Generic lcd(0x27, 16, 2, French);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Cœur brûlé à 15€");
  lcd.print("Dès Noël, Æther!");
}

void loop() {}