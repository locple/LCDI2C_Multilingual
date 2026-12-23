/*
  External character set: French supplement to
  Latin-1 internal character set via CGRAM
  ROM pack requirement: LatinROM (Latin-1 ROM), or LatinROMB (Latin-1 ROM version B).
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up French Unicode code points to French 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// French Latin-1 code points are already mapped in ROM, except these letters:
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x0152,
         {0b01111100, 0b10000010, 0b11111110, 0b10010010, 0b10010010}}, // Œ
        {0x0153,
         {0b00011100, 0b00100010, 0b00011100, 0b00101010, 0b00011010}}, // œ
        {0x0178,
         {0b00110000, 0b10001000, 0b00000110, 0b10001000, 0b00110000}},	// Ÿ
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

extern const LanguagePack MissingFrench = USE_LANGUAGE_PACK(ExternalMap, NULL);