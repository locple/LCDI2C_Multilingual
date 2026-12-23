/*
  External character set: German supplement to
  Latin-1 internal character set via CGRAM
  ROM pack requirement: LatinROM (Latin-1 ROM), or LatinROMB (Latin-1 ROM version B).
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up German Unicode code points to German 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// German Latin-1 code points are already mapped in ROM, except these letters:
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x1E9E,
         {0b01111111, 0b10000000, 0b10010010, 0b10110010, 0b01001100}}, // ẞ
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

extern const LanguagePack MissingGerman = USE_LANGUAGE_PACK(ExternalMap, NULL);