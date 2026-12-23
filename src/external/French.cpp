/*
  External character set: French via CGRAM
  (max 8 diacritical characters printed at once)
  Requirement: none, using any ROM.
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up French code points to external character maps of French letters
// Note that code points are sorted in ascending order for binary search
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x00C0,
         {0b00001110, 0b10010100, 0b01010100, 0b00010100, 0b00001110}}, // À
        {0x00C2,
         {0b00001110, 0b01010100, 0b10010100, 0b01010100, 0b00001110}}, // Â
        {0x00C6,
         {0b01111110, 0b10010000, 0b11111110, 0b10010010, 0b10010010}}, // Æ
        {0x00C7,
         {0b01110000, 0b10001010, 0b10001010, 0b10001110, 0b10001000}}, // Ç
        {0x00C8,
         {0b00111110, 0b10101010, 0b01101010, 0b00101010, 0b00100010}}, // È
        {0x00C9,
         {0b00111110, 0b00101010, 0b01101010, 0b10101010, 0b00100010}}, // É
        {0x00CA,
         {0b00111110, 0b01101010, 0b10101010, 0b01101010, 0b00100010}}, // Ê
        {0x00CB,
         {0b00111110, 0b10101010, 0b00101010, 0b10101010, 0b00100010}}, // Ë
        {0x00CE,
         {0b00000000, 0b01100010, 0b10111110, 0b01100010, 0b00000000}}, // Î
        {0x00CF,
         {0b00000000, 0b10100010, 0b00111110, 0b10100010, 0b00000000}}, // Ï
        {0x00D4,
         {0b00011100, 0b01100010, 0b10100010, 0b01100010, 0b00011100}}, // Ô
        {0x00D9,
         {0b00111100, 0b10000010, 0b01000010, 0b00000010, 0b00111100}}, // Ù
        {0x00DB,
         {0b00011100, 0b01000010, 0b10000010, 0b01000010, 0b00011100}}, // Û
        {0x00DC,
         {0b00111100, 0b10000010, 0b00000010, 0b10000010, 0b00111100}}, // Ü
        {0x00E0,
         {0b00000100, 0b10101010, 0b01101010, 0b00101010, 0b00011110}}, // à
        {0x00E2,
         {0b00000100, 0b01101010, 0b10101010, 0b01101010, 0b00011110}}, // â
        {0x00E6,
         {0b00100100, 0b00101010, 0b00011110, 0b00101010, 0b00011010}}, // æ
        {0x00E7,
         {0b00110000, 0b01001010, 0b01001010, 0b01001110, 0b01001000}}, // ç
        {0x00E8,
         {0b00011100, 0b10101010, 0b01101010, 0b00101010, 0b00011000}}, // è
        {0x00E9,
         {0b00011100, 0b00101010, 0b01101010, 0b10101010, 0b00011000}}, // é
        {0x00EA,
         {0b00011100, 0b01101010, 0b10101010, 0b01101010, 0b00011000}}, // ê
        {0x00EB,
         {0b00011100, 0b10101010, 0b00101010, 0b10101010, 0b00011000}}, // ë
        {0x00EE,
         {0b00000000, 0b01010010, 0b10011110, 0b01000010, 0b00000000}}, // î
        {0x00EF,
         {0b00000000, 0b01010010, 0b00011110, 0b01000010, 0b00000000}}, // ï
        {0x00F4,
         {0b00011100, 0b01100010, 0b10100010, 0b01100010, 0b00011100}}, // ô
        {0x00F9,
         {0b00011100, 0b10000010, 0b01000010, 0b00000100, 0b00011110}}, // ù
        {0x00FB,
         {0b00011100, 0b01000010, 0b10000010, 0b01000010, 0b00011110}}, // û
        {0x00FC,
         {0b00011100, 0b01000010, 0b00000010, 0b01000100, 0b00011110}}, // ü
        {0x00FF,
         {0b00110000, 0b10001010, 0b00001010, 0b10001010, 0b00111100}}, // ÿ
        {0x0152,
         {0b01111100, 0b10000010, 0b11111110, 0b10010010, 0b10010010}}, // Œ
        {0x0153,
         {0b00011100, 0b00100010, 0b00011100, 0b00101010, 0b00011010}}, // œ
        {0x0178,
         {0b00110000, 0b10001000, 0b00000110, 0b10001000, 0b00110000}},	// Ÿ
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

// Convert a French letter with diacritics into coresponding ASCII letter (without diacritics)
static uint8_t replaceWithASCII(uint16_t c) {
  switch (c) {
    case 0x00C0:	// À
    case 0x00C2:	// Â
    case 0x00C6:	// Æ
      return 'A';
    case 0x00C7:	// Ç
      return 'C';
    case 0x00C8:	// È
    case 0x00C9:	// É
    case 0x00CA:	// Ê
    case 0x00CB:	// Ë
      return 'E';
    case 0x00CE:	// Î
    case 0x00CF:	// Ï
      return 'I';
    case 0x00D4:	// Ô
    case 0x0152:	// Œ
      return 'O';
    case 0x00D9:	// Ù
    case 0x00DB:	// Û
    case 0x00DC:	// Ü
      return 'U';
    case 0x00E0:	// à
    case 0x00E2:	// â
    case 0x00E6:	// æ
      return 'a';      
    case 0x00E7:	// ç
      return 'c';
    case 0x00E8:	// è
    case 0x00E9:	// é
    case 0x00EA:	// ê
    case 0x00EB:	// ë
      return 'e';
    case 0x00EE:	// î
    case 0x00EF:	// ï
      return 'i';
    case 0x00F4:	// ô
    case 0x0153:	// œ
      return 'o';
    case 0x00F9:	// ù
    case 0x00FB:	// û
    case 0x00FC:	// ü
      return 'u';
    case 0x00FF:	// ÿ
      return 'y';
    case 0x0178:	// Ÿ
      return 'Y';
    case 0x00B0:	// degree symbol
      return 0xDF;	// symbol from generic ROM
    case 0x20AC:	// Euro sign
      return 0x45;	// E
    default:		  // Input code point is not French!
      return '*';
  }
}

extern const LanguagePack French = USE_LANGUAGE_PACK(ExternalMap, replaceWithASCII);