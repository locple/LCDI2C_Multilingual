/*
  External character set: Belarusian supplement to
  Cyrillic internal character set via CGRAM  
  ROM pack requirement: CyrillicROM (Cyrillic/Russian ROM)
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Dictionary for looking up Belarusian Unicode code points to Belarusian 5x8 character maps
// Note that code points are sorted in ascending order for binary search
// Belarusian characters І і ’ are already mapped in ASCIICyrillic internal character set
const CustomCharacter ExternalMap[] PROGMEM = {
        {0x00B0,
         {0b00000000, 0b01100000, 0b10010000, 0b10010000, 0b01100000}},	// ° (degree symbol)
        {0x040E,
         {0b00110001, 0b10001010, 0b01000100, 0b10001000, 0b00110000}}, // Ў
        {0x045E,
         {0b00110000, 0b10001010, 0b01001010, 0b10001010, 0b00111100}}, // ў
        {0x20AC,
         {0b00101000, 0b01111100, 0b10101010, 0b10101010, 0b10000010}}	// € (Euro sign)
};

extern const LanguagePack MissingBelarusian = USE_LANGUAGE_PACK(ExternalMap, NULL);