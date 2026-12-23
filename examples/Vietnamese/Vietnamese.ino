/*
  Display Vietnamese UTF-8 text on LCD1602 (any ROM) via I2C
  Class:  LCDI2C_Generic
  - Internal character set: GenericROM
  - External character set: Vietnamese
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Generic.h>

// LCD1602; I2C address: 0x27;
// Language pack = Vietnamese
LCDI2C_Generic lcd(0x27, 16, 2, Vietnamese);

void setup() {
  lcd.init();
  lcd.backlight();

  float tempe = 27.78;
  float price = 19.758;
  char buff[7];
  dtostrf(price, 2, 2, buff);

  lcd.println("Nhiệt độ: " + String(tempe, 1) + "°C");
  lcd.print("Thời giá: "); lcd.print(buff); lcd.println("₫");
}

void loop() {}