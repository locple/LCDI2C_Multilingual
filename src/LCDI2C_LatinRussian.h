/*
  ** LCDI2C_LatinRussian class **
  Print UTF-8 strings to text-based LCD (equipped with Latin-1 ROM) via I2C:
  - Internal character set = LatinROMRussian
    => Print Latin-1 Supplement characters and uppercase Russian characters
  - External character set (optional): by language packs (refer to LanguagePacks.h)
    + Missing language pack: print additional characters of a Latin-1 language by using CGRAM
    + Full language pack: print all characters of a different language by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  ** Compatible Latin-1 ROMs (with uppercase Russian)**
  - Hitachi HD44780U - ROM A02
  - Sitronix ST7066U - ROM 0R
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Latin-1 ROM pack
extern const ROMPack LatinROMRussian;
// ASCII Cyrillic ROM pack
extern const ROMPack ASCIICyrillic;

class LCDI2C_LatinRussian : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_LatinRussian(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = LatinROMRussian.map;
    InternalCharset.num = LatinROMRussian.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_LatinRussian(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = LatinROMRussian.map;
    InternalCharset.num = LatinROMRussian.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for Cyrillic custom external character set (Cyrillic language pack)
  LCDI2C_LatinRussian(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, CyrillicLanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = ASCIICyrillic.map;
    InternalCharset.num = ASCIICyrillic.num;
    ExternalCharset.map = pack.map;
    ExternalCharset.num = pack.num;
    ExternalCharset.mapper = pack.mapper;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }
};