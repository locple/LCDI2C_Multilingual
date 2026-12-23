/*
  External character set: Polish via CGRAM
  (max 8 diacritical characters printed at once)
  Requirement: none, using any ROM.
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Polish code points to external character maps of Polish letters
// Note that code points are sorted in ascending order for binary search
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x00D3,
         {0b00011100, 0b00100010, 0b01100010, 0b10100010, 0b00011100}}, // Ó
        {0x00F3,
         {0b00011100, 0b00100010, 0b01100010, 0b10100010, 0b00011100}}, // ó = Ó
        {0x0104,
         {0b00111110, 0b01001000, 0b10001000, 0b01001000, 0b00111111}}, // Ą
        {0x0105,
         {0b00000100, 0b00101010, 0b00101010, 0b00101011, 0b00011110}}, // ą
        {0x0106,
         {0b00011100, 0b00100010, 0b01100010, 0b10100010, 0b00010100}}, // Ć
        {0x0107,
         {0b00011100, 0b00100010, 0b01100010, 0b10100010, 0b00000100}}, // ć
        {0x0118,
         {0b11111110, 0b10010010, 0b10010010, 0b10010011, 0b10000010}}, // Ę
        {0x0119,
         {0b00011100, 0b00101010, 0b00101010, 0b00101011, 0b00011000}}, // ę
        {0x0141,
         {0b11111110, 0b00010010, 0b00100010, 0b00000010, 0b00000010}}, // Ł
        {0x0142,
         {0b00000000, 0b10010010, 0b11111110, 0b00100010, 0b00000000}}, // ł
        {0x0143,
         {0b00111110, 0b00010000, 0b01001000, 0b10000100, 0b00111110}}, // Ń
        {0x0144,
         {0b00111110, 0b00010000, 0b01100000, 0b10100000, 0b00011110}}, // ń
        {0x015A,
         {0b00010010, 0b00101010, 0b01101010, 0b10101010, 0b00000100}}, // Ś
        {0x015B,
         {0b00010010, 0b00101010, 0b01101010, 0b10101010, 0b00000100}}, // ś = Ś
        {0x0179,
         {0b00100010, 0b00100110, 0b01101010, 0b10110010, 0b00100010}}, // Ź
        {0x017A,
         {0b00100010, 0b00100110, 0b01101010, 0b10110010, 0b00100010}}, // ź = Ź
        {0x017B,
         {0b00100010, 0b00100110, 0b10101010, 0b00110010, 0b00100010}}, // Ż
        {0x017C,
         {0b00100010, 0b00100110, 0b10101010, 0b00110010, 0b00100010}}, // ż = Ż
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

// Convert a Polish letter with diacritics into coresponding ASCII letter (without diacritics)
static uint8_t replaceWithASCII(uint16_t c) {
  switch (c) {
    case 0x0104:	// Ą
      return 'A';
    case 0x0106:	// Ć
      return 'C';
    case 0x0118:	// Ę
      return 'E';
    case 0x0141:	// Ł
      return 'L';
    case 0x0143:	// Ń
      return 'N';
    case 0x00D3:	// Ó
      return 'O';
    case 0x015A:	// Ś
      return 'S';
    case 0x0179:	// Ź
      return 'Z';
    case 0x017B:	// Ż
      return 'Z';
    case 0x0105:	// ą
      return 'a';
    case 0x0107:	// ć
      return 'c';
    case 0x0119:	// ę
      return 'e';
    case 0x0142:	// ł
      return 'l';
    case 0x0144:	// ń
      return 'n';
    case 0x00F3:	// ó
      return 'o';
    case 0x015B:	// ś
      return 's';
    case 0x017A:	// ź
      return 'z';
    case 0x017C:	// ż
      return 'z';
    case 0x00B0:	// degree symbol
      return 0xDF;	// symbol from generic ROM
    case 0x20AC:	// Euro sign
      return 0x45;	// E
    default:		  // Input code point is not Polish!
      return '*';
  }
}

extern const LanguagePack Polish = USE_LANGUAGE_PACK(ExternalMap, replaceWithASCII);