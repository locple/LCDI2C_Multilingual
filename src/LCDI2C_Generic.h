/*
  ** LCDI2C_Generic class **
    Print UTF-8 strings (English by default) to text-based LCD (equipped with generic ROM) via I2C:
  - Internal character set:
    + GenericROM (default) => Print some symbols in generic ROM
    + ASCIICyrillic: choose automatically with Cyrillic language pack
  - External character set (optional): by language pack (refer to LanguagePacks.h)
    => Print all characters of the chosen language pack by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Generic ROM pack
extern const ROMPack GenericROM;
// ASCIICyrillic ROM pack
extern const ROMPack ASCIICyrillic;

class LCDI2C_Generic : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_Generic(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = GenericROM.map;
    InternalCharset.num = GenericROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_Generic(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = GenericROM.map;
    InternalCharset.num = GenericROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for Cyrillic custom external character set (Cyrillic language pack)
  LCDI2C_Generic(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, CyrillicLanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = ASCIICyrillic.map;
    InternalCharset.num = ASCIICyrillic.num;
    ExternalCharset.map = pack.map;
    ExternalCharset.num = pack.num;
    ExternalCharset.mapper = pack.mapper;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }
};