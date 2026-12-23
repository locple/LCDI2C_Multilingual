/*
  External character set: Ukrainian supplement to
  Cyrillic internal character set via CGRAM.  
  ROM pack requirement: CyrillicROM (Cyrillic/Russian ROM)
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Ukrainian Unicode code points to Ukrainian 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// Ukrainian characters І і ’ are already mapped in ASCIICyrillic internal character set
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x0404,
         {0b01111100, 0b10010010, 0b10010010, 0b10010010, 0b01000100}},	// Є
        {0x0407,
         {0b00000000, 0b10100010, 0b00111110, 0b10100010, 0b00000000}}, // Ї
        {0x0454,
         {0b00011100, 0b00101010, 0b00101010, 0b00101010, 0b00000000}}, // є
        {0x0457,
         {0b00000000, 0b10100010, 0b00111110, 0b10000010, 0b00000000}}, // ї
        {0x0490,
         {0b01111110, 0b01000000, 0b01000000, 0b01000000, 0b11000000}}, // Ґ
        {0x0491,
         {0b00111110, 0b00100000, 0b00100000, 0b00100000, 0b01100000}}, // ґ
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}},	// € (Euro sign)
        {0x20B4,
         {0b01010100, 0b10010110, 0b10011101, 0b10110101, 0b01010101}}	// ₴ (Hryvnia sign)
};

extern const LanguagePack MissingUkrainian = USE_LANGUAGE_PACK(ExternalMap, NULL);