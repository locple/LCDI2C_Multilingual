/*
  Display UTF-8 Japanese text (Katakana) to LCD1602 (Katakana ROM) via I2C
  Required Katakana ROMs (Generic ROMs including Katakana characters):
  - Hitachi HD44780U - ROM A00
  - Samsung KS0066 - ROM F00, F04
  - Sitronix ST7066U - ROM 0A
  - Sunplus SPLC780D - ROM 01
  - Wuxi AIP31066
  - Jewel Hill SPLC780D1
  Class:  LCDI2C_Katakana
  - Internal character set:	KatakanaROM
  - External character set:  none (not use CGRAM)
  https://github.com/locple/LCDI2C_Multilingual
*/
//#include <LCDI2C_Multilingual.h>  // Include the master header file
#include <LCDI2C_Katakana.h>        // or individual header file

// LCD2004 with Katakana ROM; I2C address: 0x27;
LCDI2C_Katakana lcd(0x27, 20, 4);

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.println("アメリカン ス ポーツ: カフェ、ビデオ ゲーム、Ｔシャツ、ジーンズ、ビール、ホットドッグ。", 3);       // wait for 3 seconds before next screen
  lcd.println("クラウドオフィス、データセンター、エンタープライズ「１２９0円 AI-ＨＰＣ」、データサイエンス。", 3);  // wait for 3 seconds before next screen
}

void loop() {}