/*
  Internal character set: Some symbols ¥ ÷ α β π ← → ∞ in generic ROM
  (No need to map ASCII characters, as their Unicode code point = Generic ROM code)
  ** Compatible generic ROMs **
  - Hitachi HD44780U - ROM A00
  - Samsung KS0066 - ROM F00, F04
  - Sitronix ST7066U - ROM 0A
  - Sunplus SPLC780D - ROM 01
  - Wuxi AIP31066
  - Jewel Hill SPLC780D1
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Generic symbol internal character map
const ROMCharacter InternalMap[] PROGMEM = {
    {0x00A5, 0x5C}, // ¥ Yen
    {0x00F7, 0xFD}, // ÷ Division

    //{0x03A3, 0xF6}, // Σ sigma (uppercase)
    //{0x03A9, 0xF4}, // Ω omega (uppercase)
    {0x03B1, 0xE0}, // α alpha
    {0x03B2, 0xE2}, // β beta
    //{0x03B4, 0xE5}, // δ delta
    //{0x03B5, 0xE3}, // ε epsilon
    //{0x03B8, 0xF2}, // θ theta
    //{0x03BC, 0xE4}, // μ mu
    {0x03C0, 0xF7}, // π pi
    //{0x03C1, 0xE6}, // ρ rho

    {0x2190, 0x7F}, // ← left arrow
    {0x2192, 0x7E}, // → right arrow

    {0x221A, 0xE8}, // √ sqrt
    {0x221E, 0xF3}, // ∞ infinity
};

extern const ROMPack GenericROM = USE_ROM_PACK(InternalMap);
// No needed to declare it 'extern', but it's a trick for external linkage conversion