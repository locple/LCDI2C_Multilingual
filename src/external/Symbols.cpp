/*
  External character set: Symbols ° € ~ ≈ via CGRAM
  Requirement: none, using any ROM.
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Unicode code points of symbols to external character maps of symbols
// Note that code points are sorted in ascending order for binary search
const CustomCharacter ExternalMap[] PROGMEM = {
    {0x007E,
     {0b00010000, 0b00100000, 0b00010000, 0b00001000, 0b00010000}},	// ~
    {0x00B0,
     {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degreeF symbol)
    {0x20AC,
     {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}},	// € (Euro sign)
    {0x2248,
     {0b00010100, 0b00101000, 0b00101000, 0b00010100, 0b00101000}}	// ≈ almost equal
};

static uint8_t replaceWithASCII(uint16_t c) {
  switch (c) {
    case 0x00B0:	// degree symbol
      return 0xDF;	// symbol from generic ROM
    case 0x20AC:	// Euro sign
      return 0x45;	// E
    default:		  // Input code point is not a symbol!
      return '*';
  }
}

extern const LanguagePack Symbols = USE_LANGUAGE_PACK(ExternalMap, replaceWithASCII);