/*
  ** LCDI2C_Latin class **
  Print UTF-8 strings to text-based LCD (equipped with Latin-1 ROM) via I2C.
  Support Latin-1 Supplement characters: English, French, German, Finnish, Spanish, etc.
  - Internal character set:
    + LatinROM (default) => Print some symbols in Latin-1 ROM
    + ASCIICyrillic: choose automatically with Cyrillic language pack
  - External character set (optional): by language packs (refer to LanguagePacks.h)
    + Missing language pack: print additional characters of a Latin-1 language by using CGRAM
    + Full language pack: print all characters of a different language by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  ** Compatible Latin-1 ROMs **
  - Hitachi HD44780U - ROM A02
  - Samsung KS0066 - ROM F06
  - Sitronix ST7066U - ROM 0R
  - Sunplus SPLC780D - ROM 12, 54
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Latin-1 ROM pack
extern const ROMPack LatinROM;
// ASCII Cyrillic ROM pack
extern const ROMPack ASCIICyrillic;

class LCDI2C_Latin : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_Latin(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = LatinROM.map;
    InternalCharset.num = LatinROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_Latin(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = LatinROM.map;
    InternalCharset.num = LatinROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for Cyrillic custom external character set (Cyrillic language pack)
  LCDI2C_Latin(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, CyrillicLanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = ASCIICyrillic.map;
    InternalCharset.num = ASCIICyrillic.num;
    ExternalCharset.map = pack.map;
    ExternalCharset.num = pack.num;
    ExternalCharset.mapper = pack.mapper;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }
};