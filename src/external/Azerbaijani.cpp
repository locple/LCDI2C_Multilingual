/*
  External character set: Azerbaijani via CGRAM
  (max 8 diacritical characters printed at once)
  Requirement: none, using any ROM.
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Azerbaijani code points to external character maps of Azerbaijani letters
// Note that code points are sorted in ascending order for binary search
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x00C7,
         {0b01111100, 0b10000010, 0b10000011, 0b10000010, 0b01000100}}, // Ç
        {0x00D6,
         {0b00011100, 0b10100010, 0b00100010, 0b10100010, 0b00011100}}, // Ö
        {0x00DC,
         {0b00111100, 0b10000010, 0b00000010, 0b10000010, 0b00111100}}, // Ü
        {0x00E7,
         {0b00011100, 0b00100010, 0b00100011, 0b00100010, 0b00000100}}, // ç
        {0x00F6,
         {0b00001100, 0b01010010, 0b00010010, 0b01010010, 0b00001100}}, // ö
        {0x00FC,
         {0b00011100, 0b01000010, 0b00000010, 0b01000010, 0b00011100}}, // ü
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
        {0x018F,
         {0b10011100, 0b10010010, 0b10010010, 0b10010010, 0b01111100}}, // Ə
        {0x0259,
         {0b00101100, 0b00101010, 0b00101010, 0b00101010, 0b00011100}}, // ə
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}},	// € (Euro sign)
        {0x20BC,
         {0b00011110, 0b00100000, 0b11111110, 0b00100000, 0b00011110}}	// ₼ (Manat sign)
};

// Convert Latin-1 letter with diacritics into coresponding ASCII letter (without diacritics)
static uint8_t replaceWithASCII(uint16_t c) {
  switch (c) {
    case 0x00C7:	// Ç
      return 'C';
    case 0x00D6:	// Ö
      return 'O';
    case 0x00DC:	// Ü
      return 'U';
    case 0x00E7:	// ç
      return 'c';
    case 0x00F6:	// ö
      return 'o';
    case 0x00FC:	// ü
      return 'u';
    case 0x011E:	// Ğ
      return 'G';
    case 0x011F:	// ğ
      return 'g';
    case 0x0130:	// İ
      return 'I';
    case 0x0131:	// ı
      return 'i';
    case 0x015E:	// Ş
      return 'S';
    case 0x015F:	// ş
      return 's';
    case 0x018F:	// Ə
      return 'E';
    case 0x0259:	// ə
      return 'e';
    case 0x00B0:	// degree symbol
      return 0xDF;	// symbol from generic ROM
    case 0x20AC:	// Euro sign
      return 0x45;	// E
    case 0x20BC:	// Manat sign
      return 0x6D;	// m
    default:      // Input code point is not Azerbaijani!
      return '*';
  }
}

extern const LanguagePack Azerbaijani = USE_LANGUAGE_PACK(ExternalMap, replaceWithASCII);