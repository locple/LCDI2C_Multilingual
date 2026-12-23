/*
  ** LCDI2C_LatinB class **
  Print UTF-8 strings to text-based LCD (equipped with Latin-1 ROM version B) via I2C:
  - Internal character set = LatinROMB
    => Print Latin-1 Supplement characters: English, French, German, Finnish, Spanish, etc.
  - External character set (optional): by language packs (refer to LanguagePacks.h)
    + Missing language pack: print additional characters of a Latin-1 language by using CGRAM
    + Full language pack: print all characters of a different language (except Cyrillic) by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  ** Compatible Latin-1 ROMs (version B) **
  - Sitronix ST7066 - ROM 0B
  - Wuxi AIP31066 - ROM W2
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Latin-1 ROM pack
extern const ROMPack LatinROMB;

class LCDI2C_LatinB : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_LatinB(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = LatinROMB.map;
    InternalCharset.num = LatinROMB.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_LatinB(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = LatinROMB.map;
    InternalCharset.num = LatinROMB.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }
};