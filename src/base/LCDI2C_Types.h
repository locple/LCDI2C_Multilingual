/*
  ** LCDI2C_Types **
  Defines types and constants used in LCDI2C program
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include <stdint.h>


#define CGRAM_SIZE 8      // Max number of customized characters in CGRAM
#define NOTFOUND 255      // Default error code (so ROM last code FF must reserved)

// Function prototype for mapping an unsupported code point to ASCII character
typedef uint8_t (*ASCIIMapperFn)(uint16_t code);

// For mapping an internal character Unicode code point to its ROM character code
struct ROMCharacter {
  uint16_t const code;    // Unicode code point (2 bytes) of the character
  uint8_t const link;     // ROM character order
};

// For mapping an external character Unicode code point to its 5x8 font bitmap
struct CustomCharacter {
  uint16_t const code;    // Unicode code point (2 bytes) of the character
  uint8_t const mapT[5];  // Tranposed bitmap matrix to render (5x8 instead of 8x8 for saving RAM)
};

// Struct for Katakana unicode character with diacritic (dakuten or handakuten)
struct KanaDiacriticCharacter {
  uint16_t const code;     // Character code point
  uint16_t const base;     // Character code point
  uint8_t const diacritic; // Dakuten or Handakuten
};

// For storing internal character sets (mapped to ROM characters)
struct ROMPack {
  const ROMCharacter* map;
  uint8_t num;
};

// For creating specific ROMPack for each language internal character set
#define USE_ROM_PACK(arr) ROMPack{ arr, sizeof(arr) / sizeof(arr[0]) }

// For storing external character sets (mapped to CGRAM customized characters)
struct LanguagePack {
  const CustomCharacter* map;
  uint8_t num;
  ASCIIMapperFn mapper;		// Get fallback form of a letter
};

// For creating specific LanguagePack for each language external character set
#define USE_LANGUAGE_PACK(arr, fn) LanguagePack{ arr, sizeof(arr) / sizeof(arr[0]), fn}

// For storing Cyrillic based external character sets but need mapping some characters to ASCII
struct CyrillicLanguagePack {
  const CustomCharacter* map;
  uint8_t num;
  ASCIIMapperFn mapper;		// Get fallback form of a letter
};

// For creating specific CyrillicLanguagePack for each language external character set
#define USE_CYRILLIC_LANGUAGE_PACK(arr, fn) CyrillicLanguagePack{ arr, sizeof(arr) / sizeof(arr[0]), fn}