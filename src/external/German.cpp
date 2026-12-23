/*
  External character set: German via CGRAM
  (max 8 diacritical characters printed at once)
  Requirement: none, using any ROM.
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up German code points to external character maps of German letters
// Note that code points are sorted in ascending order for binary search
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x00C4,
         {0b00011110, 0b10101000, 0b00101000, 0b10101000, 0b00011110}},	// Ä
        {0x00D6,
         {0b00011100, 0b10100010, 0b00100010, 0b10100010, 0b00011100}},	// Ö
        {0x00DC,
         {0b00111100, 0b10000010, 0b00000010, 0b10000010, 0b00111100}},	// Ü
        {0x00DF,
         {0b01111111, 0b10000000, 0b10100100, 0b01010010, 0b00001100}}, // ß
        {0x00E4,
         {0b00000100, 0b10101010, 0b00101010, 0b10101010, 0b00011110}},	// ä
        {0x00F6,
         {0b00011100, 0b10100010, 0b00100010, 0b10100010, 0b00011100}},	// ö
        {0x00FC,
         {0b00011100, 0b01000010, 0b00000010, 0b01000100, 0b00011110}},	// ü
        {0x1E9E,
         {0b01111111, 0b10000000, 0b10010010, 0b10110010, 0b01001100}}, // ẞ
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

// Convert a German letter with diacritics into coresponding ASCII letter (without diacritics)
static uint8_t replaceWithASCII(uint16_t c) {
  switch (c) {
    case 0x00C4:	// Ä
      return 'A';
    case 0x00D6:	// Ö
      return 'O';
    case 0x00DC:	// Ü
      return 'U';
    case 0x00DF:	// ß
      return 's';
    case 0x00E4:	// ä
      return 'a';
    case 0x00F6:	// ö
      return 'o';
    case 0x00FC:	// ü
      return 'u';
    case 0x1E9E:	// ẞ
      return 'S';
    case 0x00B0:	// degree symbol
      return 0xDF;	// symbol from generic ROM
    case 0x20AC:	// Euro sign
      return 0x45;	// E
    default:		  // Input code point is not German!
      return '*';
  }
}

extern const LanguagePack German = USE_LANGUAGE_PACK(ExternalMap, replaceWithASCII);