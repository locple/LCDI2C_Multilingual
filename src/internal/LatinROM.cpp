/*
  Internal character set: Some symbols “ ” ← ↑ → ↓ ↵ ≤ ≥ ▲ ▼ ► ◄ in Latin-1 ROM
  (No need to map Latin-1 letters, as their Unicode code point = Latin-1 ROM code)
  ** Compatible Latin-1 ROMs **
  - Hitachi HD44780U - ROM A02
  - Sitronix ST7066U - ROM 0R
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include <Arduino.h>
#include "../base/LCDI2C_Types.h"


// Latin symbol internal character map
const ROMCharacter InternalMap[] PROGMEM = {
    //{0x03A3, 0x94}, // Σ sigma (uppercase)
    //{0x03A9, 0x9A}, // Ω omega (uppercase)
    {0x03B1, 0x90}, // α alpha
    //{0x03B4, 0x9B}, // δ delta
    //{0x03B5, 0x9E}, // ε epsilon
    //{0x03B8, 0x99}, // θ theta
    {0x03C0, 0x93}, // π pi
    //{0x03C3, 0x95}, // σ sigma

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

extern const ROMPack LatinROM = USE_ROM_PACK(InternalMap);
// No needed to declare it 'extern', but it's a trick for external linkage conversion