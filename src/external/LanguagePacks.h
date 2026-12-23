/*
  External character set packs: List of Unicode mapping tables to specific language's character sets.
  Use the language pack's name as the last argument of the class constructor to activate the external character sets.
*/
#pragma once
#include "base/LCDI2C_Types.h"


// Azerbaijani
extern const LanguagePack Azerbaijani;
extern const LanguagePack MissingAzerbaijani; // supplement to Latin-1 ROM

// Belarusian
extern const CyrillicLanguagePack Belarusian;
extern const LanguagePack MissingBelarusian;  // supplement to Cyrillic ROM

// Bulgarian
extern const CyrillicLanguagePack Bulgarian;

// French
extern const LanguagePack French;
extern const LanguagePack MissingFrench;      // supplement to Latin-1 ROM

// German
extern const LanguagePack German;
extern const LanguagePack MissingGerman;      // supplement to Latin-1 ROM

// Mongolian
extern const CyrillicLanguagePack Mongolian;
extern const LanguagePack MissingMongolian;  // supplement to Cyrillic ROM

// Polish
extern const LanguagePack Polish;

// Russian
extern const CyrillicLanguagePack Russian;
extern const LanguagePack MissingRussian;   // supplement to Cyrillic ROM

// Turkish
extern const LanguagePack Turkish;
extern const LanguagePack MissingTurkish;   // supplement to Latin-1 ROM

// Ukrainian
extern const CyrillicLanguagePack Ukrainian;
extern const LanguagePack MissingUkrainian; // supplement to Cyrillic ROM

// Vietnamese
extern const LanguagePack Vietnamese;

// Western European (Latin-1)
extern const LanguagePack Latin;

// Symbols
extern const LanguagePack Symbols;