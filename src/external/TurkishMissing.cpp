/*
  External character set: Turkish supplement to Latin-1 Supplement via CGRAM.
  ROM pack requirement: LatinROM (Latin-1 ROM), or LatinROM (Latin-1 ROM version B).
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Turkish Unicode code points to Turkish 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// Turkish Latin-1 code points are already mapped in ROM, except these letters:
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x011E,
         {0b00011100, 0b10100010, 0b10101010, 0b10101010, 0b00001100}}, // Ğ
        {0x011F,
         {0b00010000, 0b10101010, 0b10101010, 0b10101010, 0b00111100}}, // ğ
        {0x0130,
         {0b00000000, 0b00100010, 0b10111110, 0b00100010, 0b00000000}}, // İ
        {0x0131,
         {0b00000000, 0b00100000, 0b00111110, 0b00000000, 0b00000000}}, // ı
        {0x015E,
         {0b01100010, 0b10010010, 0b10010011, 0b10010010, 0b10001100}}, // Ş
        {0x015F,
         {0b00010010, 0b00101010, 0b00101011, 0b00101010, 0b00000100}}, // ş
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}},	// € (Euro sign)
        {0x20BA,
         {0b00000000, 0b00101000, 0b11111110, 0b01010010, 0b00000100}}	// ₺ (Lira sign)
};

extern const LanguagePack MissingTurkish = USE_LANGUAGE_PACK(ExternalMap, NULL);