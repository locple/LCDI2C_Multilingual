/*
  ** LCDI2C_Multilingual header **
  All headers for printing multilingual UTF-8 strings (NFC normalized) to text LCD via I2C.
  - Include this whole header file (or one of the header files below, depending on the ROM type of LCD).
  - Declare your chosen ROM class, pass language pack argument of your choice.
    Refer to https://github.com/locple/LCDI2C_Multilingual
  - Print UTF-8 strings in a manner similar to the popular LiquidCrystal_I2C class.
  Author:  Loc P. Le <phuocloc@gmail.com>.
  Contributors: @mcendu
*/
#pragma once

#include "LCDI2C_Generic.h"     // for generic ROM
#include "LCDI2C_Latin.h"       // for Latin-1 ROM: French, Spanish, Finnish, Norwegian, Luxembourgish, German, etc.
#include "LCDI2C_LatinB.h"      // for Latin-1 ROM version B
#include "LCDI2C_LatinRussian.h"// for Latin-1 ROM with uppercase Russian
#include "LCDI2C_Cyrillic.h"		// for Cyrillic ROM: Russian, Belarusian, Ukrainian, Bulgarian, etc.
#include "LCDI2C_Katakana.h"    // for Japanese Katakana ROM

// Deprecated - for backward compatibility, may be removed in the future versions.
typedef LCDI2C_Generic LCDI2C_English;
typedef LCDI2C_Cyrillic LCDI2C_Russian;
extern const LanguagePack Vietnamese;
class LCDI2C_Vietnamese : public LCDI2C_Generic {
  public:
    LCDI2C_Vietnamese(uint8_t addr, uint8_t cols, uint8_t rows)
      : LCDI2C_Generic(addr, cols, rows, Vietnamese) {}
};