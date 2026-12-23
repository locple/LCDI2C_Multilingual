/*
  ** LCDI2C_Katakana class **
  Print UTF-8 strings to text-based LCD (equipped with Katakana ROM) via I2C:
  - Internal character set = KatakanaROM
    => Print English and Japanese Katakana characters
  - External character set (optional): by language packs (refer to LanguagePacks.h)
    => Print all characters of a different language (except Cyrillic) by using CGRAM
    Usage: pass the language pack as the last argument to the class constructor.
    Limitation: print up to 8 custom characters at once.
  ** Compatible Katakana ROMs **
  - Hitachi HD44780U - ROM A00
  - Samsung KS0066 - ROM F00, F04
  - Sitronix ST7066U - ROM 0A
  - Sunplus SPLC780D - ROM 01
  - Wuxi AIP31066
  - Jewel Hill SPLC780D1
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include "base/LCDI2C_UTF8.h"
#include "external/LanguagePacks.h"


// Katakana ROM pack
extern const ROMPack KatakanaROM;
extern const KanaDiacriticCharacter KanaDiacriticMap[];

class LCDI2C_Katakana : public LCDI2C_UTF8 {
public:
  // Default constructor (not use external character set)
  LCDI2C_Katakana(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows) {
    InternalCharset.map = KatakanaROM.map;
    InternalCharset.num = KatakanaROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

  // Constructor for custom external character set (language pack)
  LCDI2C_Katakana(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
      : LCDI2C_UTF8(lcd_addr, lcd_cols, lcd_rows, pack) {
    InternalCharset.map = KatakanaROM.map;
    InternalCharset.num = KatakanaROM.num;
    setLongestWordLength(10);	// Adjust if needed, don't set it too large with small LCD.
  }

protected:
  uint8_t nextWordLength(const byte text[], uint16_t start,
                         uint16_t code) override;
  uint16_t getCharacter(uint16_t code) override;
};

typedef LCDI2C_Katakana LCDI2C_Japanese;