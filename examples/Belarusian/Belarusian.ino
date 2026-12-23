/*
  Display Belarusian UTF-8 text on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set:	ASCIICyrillic (automatic setting)
  - External character set:	Belarusian
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Generic.h>         // or individual header file

// LCD1602; I2C address: 0x27;
// Language pack = Belarusian
LCDI2C_Generic lcd(0x27, 16, 2, Belarusian);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Кава сёння каштуе 10 еўра");
}

void loop() {}