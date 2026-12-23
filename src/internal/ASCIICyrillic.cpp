/*
  Internal character set: ASCII looked-like letters used by Cyrillic languages with any ROM
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Cyrillic-to-ASCII internal character map
const ROMCharacter InternalMap[] PROGMEM = {
    {0x02BC, 0x27},	// ʼ (Belarusian)
    {0x0406, 0x49},	// І (Ukrainian, Belarusian)
    {0x0410, 0x41}, // А
    {0x0412, 0x42}, // В
    {0x0415, 0x45}, // Е
    {0x041A, 0x4B}, // К
    {0x041C, 0x4D}, // М
    {0x041D, 0x48}, // Н
    {0x041E, 0x4F}, // О
    {0x0420, 0x50}, // Р
    {0x0421, 0x43}, // С
    {0x0422, 0x54}, // Т
    {0x0423, 0xA9}, // У
    {0x0425, 0x58}, // Х
    {0x042C, 0x62}, // Ь (b)
    {0x0430, 0x61}, // а
    {0x0432, 0xB3}, // в
    {0x0435, 0x65}, // е
    {0x043E, 0x6F}, // о
    {0x0440, 0x70}, // р
    {0x0441, 0x63}, // с
    {0x0443, 0x79}, // у
    {0x0445, 0x78}, // х
    {0x0456, 0x69},	// і (Ukrainian, Belarusian)
	{0x2019, 0x27}	// ’ apostrophe (Ukrainian)
};

extern const ROMPack ASCIICyrillic = USE_ROM_PACK(InternalMap);
// No needed to declare it 'extern', but it's a trick for external linkage conversion