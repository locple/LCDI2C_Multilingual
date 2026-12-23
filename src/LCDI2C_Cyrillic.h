/*
  ** LCDI2C_Cyrillic class **
  Print UTF-8 strings to text-based LCD (equipped with Cyrillic ROM) via I2C:
  - Internal character set = CyrillicROM
    => Print English and Cyrillic characters (including Russian)
  - External character set (optional): by language packs (refer to LanguagePacks.h)
    + Missing language pack: print additional characters of a Cyrillic language by using CGRAM
    + Full language pack: print all characters of a non-Cyrillic language by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  ** Compatible Cyrillic ROMs **
  - Sitronix ST7066U - ROM 0T
  - Sunplus SPLC780D - ROM 02
  - Wuxi AIP31066 - ROM W3
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Cyrillic ROM pack
extern const ROMPack CyrillicROM;

class LCDI2C_Cyrillic : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_Cyrillic(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = CyrillicROM.map;
    InternalCharset.num = CyrillicROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_Cyrillic(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = CyrillicROM.map;
    InternalCharset.num = CyrillicROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }
};