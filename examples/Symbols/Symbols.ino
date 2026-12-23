/*
  Display UTF-8 symbols (° € ~ ≈) to LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: GenericROM
  - External character set:	Symbols
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Generic.h>         // or individual header file

// LCD1602; I2C address: 0x27; Language pack = Symbols
LCDI2C_Generic lcd(0x27, 16, 2, Symbols);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("Temperature:25°C");
  lcd.println("Price:      €500");
}

void loop() {}