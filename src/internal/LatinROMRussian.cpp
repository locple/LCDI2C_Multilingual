/*
  Internal character set for Latin-1 ROM:
  - Russian (uppercase only)
  - Some symbols ← ↑ → ↓ ↵ ≤ ≥ ▲ ▼ ► ◄
  ** Compatible Latin-1 ROMs **
  - Hitachi HD44780U - ROM A02
  - Sitronix ST7066U - ROM 0R
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Latin-1 internal character map containing uppercase Russian letters & symbols
const ROMCharacter InternalMap[] PROGMEM = {
    //{0x03A3, 0x94}, // Σ sigma (uppercase)
    //{0x03A9, 0x9A}, // Ω omega (uppercase)
    {0x03B1, 0x90}, // α alpha
    //{0x03B4, 0x9B}, // δ delta
    //{0x03B5, 0x9E}, // ε epsilon
    //{0x03B8, 0x99}, // θ theta
    {0x03C0, 0x93}, // π pi
    //{0x03C3, 0x95}, // σ sigma

    {0x0401, 0xCB}, // Ё
    {0x0410, 0x41}, // А
    {0x0411, 0x80}, // Б
    {0x0412, 0x42}, // В
    {0x0413, 0x92}, // Г
    {0x0414, 0x81}, // Д
    {0x0415, 0x45}, // Е
    {0x0416, 0x82}, // Ж
    {0x0417, 0x83}, // З
    {0x0418, 0x84}, // И
    {0x0419, 0x85}, // Й
    {0x041A, 0x4B}, // К
    {0x041B, 0x86}, // Л
    {0x041C, 0x4D}, // М
    {0x041D, 0x48}, // Н
    {0x041E, 0x4F}, // О
    {0x041F, 0x87}, // П
    {0x0420, 0x50}, // Р
    {0x0421, 0x43}, // С
    {0x0422, 0x54}, // Т
    {0x0423, 0x88}, // У
    {0x0424, 0xD8}, // Ф
    {0x0425, 0x58}, // Х
    {0x0426, 0x89}, // Ц
    {0x0427, 0x8A}, // Ч
    {0x0428, 0x8B}, // Ш
    {0x0429, 0x8C}, // Щ
    {0x042A, 0x8D}, // Ъ
    {0x042B, 0x8E}, // Ы
    {0x042C, 0x62}, // Ь (b)
    {0x042D, 0x8F}, // Э
    {0x042E, 0xAC}, // Ю
    {0x042F, 0xAD}, // Я

    //{0x201C, 0x12}, // “ left double quotation mark
    //{0x201D, 0x13}, // ” right double quotation mark

    {0x2190, 0x1B}, // ← left arrow
    {0x2191, 0x18}, // ↑ up arrow
    {0x2192, 0x1A}, // → right arrow
    {0x2193, 0x19}, // ↓ down arrow
    {0x21B5, 0x17}, // ↵ enter

    {0x221E, 0x9C}, // ∞ infinity
    {0x2264, 0x1C}, // ≤ LTE
    {0x2265, 0x1D}, // ≥ GTE

    {0x25B2, 0x1E}, // ▲ black up-pointing triangle
    {0x25BC, 0x1F}, // ▼ black down-pointing triangle
    {0x25BA, 0x10}, // ► black right-pointing triangle
    {0x25C4, 0x11}, // ◄ black left-pointing triangle

    //{0x266A, 0x91}, // ♪ music note
    //{0x266B, 0x96}, // ♫ music note
    //{0x2764, 0x9D}  // ❤ heart
};

extern const ROMPack LatinROMRussian = USE_ROM_PACK(InternalMap);
// No needed to declare it 'extern', but it's a trick for external linkage conversion