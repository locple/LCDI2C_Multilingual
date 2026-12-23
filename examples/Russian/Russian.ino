/*
  Display Russian UTF-8 text to LCD1602 (any ROM) via I2C.
  This is a demo of CGRAM overflow on non-Cyrillic ROMs,
  as the long string requires more than the 8 available CGRAM characters.
  Class:  LCDI2C_Generic
  - Internal character set:	ASCIICyrillic (automatic setting)
  - External character set:	Russian
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Generic.h>

// LCD1602; I2C address = 0x27; Language pack = Russian
LCDI2C_Generic lcd(0x27, 16, 2, Russian);

void setup() {
  lcd.init();
  lcd.backlight();

  // The long string causes CGRAM overflow,
  // resulting in some Russian letters being replaced
  lcd.println("Расцветали яблони и груши, Поплыли туманы над рекой.\
 Выходила на берег Катюша, На высокий берег на крутой.\
 Выходила, песню заводила, Про степного, сизого орла,\
 Про того, которого любила, Про того, чьи письма берегла.\
 Ой ты, песня, песенка девичья, Ты лети за ясным солнцем вслед.\
 И бойцу на дальнем пограничье, От Катюши передай привет.\
 Пусть он вспомнит девушку простую, Пусть услышит, как она поет,\
 Пусть он землю бережет родную, А любовь Катюша сбережет.", 4);
  // wait for 4 seconds before each next screen
}

void loop() {}