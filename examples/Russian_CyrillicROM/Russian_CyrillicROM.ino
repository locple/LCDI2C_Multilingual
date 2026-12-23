/*
  Print a long Russian string to LCD1602 (Cyrillic ROM) via I2C
  Required Cyrillic ROMs:
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  - Surenoo SLC Russian series
  Class:  LCDI2C_Cyrillic
  - Internal character set:	CyrillicROM
  - External character set:  none (not use CGRAM)
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <LCDI2C_Cyrillic.h>

// LCD1602 with Cyrillic ROM; I2C address = 0x27;
LCDI2C_Cyrillic lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();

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