/*
  External character set: Mongolian supplement to
  Cyrillic internal character set via CGRAM.
  ROM pack requirement: CyrillicROM (Cyrillic/Russian ROM)
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Mongolian Unicode code points to Mongolian 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// Mongolian characters І і ’ are already mapped in ASCIICyrillic internal character set
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x04AE,
         {0b11000000, 0b00100000, 0b00011110, 0b00100000, 0b11000000}}, // Ү
        {0x04AF,
         {0b00110000, 0b00001000, 0b00000110, 0b00001000, 0b00110000}}, // ү
        {0x04E8,
         {0b01111100, 0b10010010, 0b10010010, 0b10010010, 0b01111100}}, // Ө
        {0x04E9,
         {0b00011100, 0b00101010, 0b00101010, 0b00101010, 0b00011100}}, // ө
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}},	// € (Euro sign)
        {0x20AE,
         {0b10000000, 0b10010100, 0b11111110, 0b10101000, 0b10000000}} // ₮ (Tugrik sign)
};

extern const LanguagePack MissingMongolian = USE_LANGUAGE_PACK(ExternalMap, NULL);