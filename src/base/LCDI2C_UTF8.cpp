/*
  ** LCDI2C_UTF8 class implementation **
  Base class implementation for printing UTF8 strings (NFC normalized) to I2C LCD
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#include "LCDI2C_Types.h"
#include "LCDI2C_UTF8.h"
#include <Arduino.h>
#include <stdlib.h>
#include <stdint.h>


LCDI2C_UTF8::LCDI2C_UTF8(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows)
    : LCDI2C(lcd_addr, lcd_cols, lcd_rows), longestWordLength(0),
      nextWordEndCol(0), colNum(lcd_cols), rowNum(lcd_rows), cursorColumn(0),
      cursorRow(0), autoNewLine(true) {
  InternalCharset.map = NULL;
  InternalCharset.num = 0;
  ExternalCharset.map = NULL;
  ExternalCharset.num = 0;
  ExternalCharset.mapper = NULL;
}

LCDI2C_UTF8::LCDI2C_UTF8(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack)
    : LCDI2C(lcd_addr, lcd_cols, lcd_rows), longestWordLength(0),
      nextWordEndCol(0), colNum(lcd_cols), rowNum(lcd_rows), cursorColumn(0),
      cursorRow(0), autoNewLine(true) {
  InternalCharset.map = NULL;
  InternalCharset.num = 0;
  ExternalCharset.map = pack.map;
  ExternalCharset.num = pack.num;
  ExternalCharset.mapper = pack.mapper;
}

void LCDI2C_UTF8::begin(uint8_t cols, uint8_t lines, uint8_t dotsize) {
  colNum = cols;
  rowNum = lines;
  if (longestWordLength == 0 || longestWordLength > colNum)
    checkNextWordCol = 0; // check next word from first column
  else
    checkNextWordCol = colNum - longestWordLength;
  LCDI2C::begin(cols, lines, dotsize);
}

void LCDI2C_UTF8::clear() {
  if (ExternalCharset.map != NULL)
    clearCGRAMCharacters(); // Clear customized characters in CGRAM
  cursorColumn = 0;
  cursorRow = 0;
  nextWordEndCol = checkNextWordCol;
  LCDI2C::clear();
}

void LCDI2C_UTF8::home() {
  cursorColumn = 0;
  cursorRow = 0;
  nextWordEndCol = checkNextWordCol;
  LCDI2C::home();
}

void LCDI2C_UTF8::setCursor(uint8_t col, uint8_t row) {
  if (row >= rowNum)
    row %= rowNum;
  cursorColumn = col;
  cursorRow = row;
  nextWordEndCol = checkNextWordCol;
  LCDI2C::setCursor(col, row);
}

void LCDI2C_UTF8::setLongestWordLength(uint8_t longest_wordlength) {
  longestWordLength = longest_wordlength;
  if (longestWordLength == 0 || longestWordLength > colNum)
    checkNextWordCol = 0; // check next word from first column
  else
    checkNextWordCol = colNum - longestWordLength;
}

// Enable or disable auto new line (default = true)
void LCDI2C_UTF8::setAutoNewLine(bool stat = true) { autoNewLine = stat; }

void LCDI2C_UTF8::newLine() {
  cursorColumn = 0;
  cursorRow = (cursorRow + 1) % rowNum;
  nextWordEndCol = checkNextWordCol;
  LCDI2C::setCursor(cursorColumn, cursorRow);
}

// Get byte number of the UTF8 codes in text reperenting the letter
uint8_t LCDI2C_UTF8::getUTF8ByteNum(const byte text[]) {
  if (text[0] < 0x80)
    return 1;
  else if (text[0] < 0xC2)
    return 0; // Invalid UTF8
  uint8_t byte0 = text[0], num = 1;

  // Scan first byte for UTF8 byte number (= total of first bits in this byte)
  for (int i = 0; i < 4; i++) { // max 4 bytes (presented by 4 first bits)
    byte0 <<= 1;
    if (byte0 & 0x80)
      num++;
    else
      break;
  }

  // Check the total of following bytes
  for (int i = 1; i < num; i++)
    if ((text[i] >> 6) != 0x02)
      return 0; // Invalid UTF8

  return num;
}

// Convert UTF8 codes to code point (UTF-16) reprenting the letter
// Output: nbytes = number of UTF-8 bytes used in convetion
// Most popular UTF-8: 2-byte or 3-byte codes
uint16_t LCDI2C_UTF8::getCodePoint(const byte text[], uint8_t &nbytes) {
  uint16_t result = 0;
  nbytes = 1;
  if (text[0] < 0x80)
    return (uint16_t)text[0];
  else if (text[0] < 0xC2)
    return result;   // Invalid UTF8
  uint16_t units[4]; // Decomposed byte codes, each unit size large enough for
                     // whole code point
  byte byte0 = text[0];

  // Scan first byte for UTF8 byte number (= total of first bits in this byte)
  for (int i = 0; i < 4; i++) { // Max 4 bytes (presented by 4 first bits)
    byte0 <<= 1;                // Cut the next bit in 4 first bits
    if (byte0 & 0x80) {         // Left shift while next bit = 1
      nbytes++;
      units[i + 1] =
          text[i + 1] & 0x7F; // Extract approriate component of the code point
    } else {
      units[0] =
          byte0 >> nbytes; // Right shift to start position without first bits 1
      for (int j = nbytes; j > 0; j--) {   // Collect each next component
        units[j - 1] <<= 6 * (nbytes - j); // Each component of 6-bit
        result += units[j - 1];            // will be joined
      }
      return result;
    }
  }

  return result; // Invalid UTF8
}

// Predict the length of the word to print
uint8_t LCDI2C_UTF8::nextWordLength(const byte text[], uint16_t start,
                                    uint16_t code) {
  uint16_t i = start, nbytes, length = 0;

  while (text[i] != '\0') { // Find first non-letter character from start
    if ((text[i] < 0x30) || // Below '0'
        (text[i] > 0x39 && text[i] < 0x41) || // Between '9' and 'A'
        (text[i] > 0x5A && text[i] < 0x61) || // Between 'Z' and 'a'
        (text[i] > 0x7A &&
         text[i] < 0x80)) { // Between 'z' and first multi-byte UTF8 character
      return length;
    } else { // Go through UTF8 characters
      nbytes = getUTF8ByteNum(&text[i]);
      if (nbytes) {
        length++;
        i += nbytes;
      } else
        i++;
    } // else
  }   // if

  return length;
}

void LCDI2C_UTF8::tranpose(const uint8_t src[], uint8_t dst[]) {
  uint8_t element, mask = 0b10000000;
  memset(dst, 0, 8);
  for (uint8_t i = 0; i < 8; i++) {
    for (uint8_t j = 0; j < 5; j++) {
      element = ((src[j] & mask) << i) >> (j + 3);
      dst[i] |= element;
    }
    mask >>= 1;
  }
}

uint8_t LCDI2C_UTF8::createCGRAMCharacter(uint8_t idx) {
  uint8_t bitmap[8];
  uint8_t placeOrd = CGRAMCharacterNum++;

  // Load character bitmap from PROGMEM (flash on AVR, ESP8266, ESP32) to RAM
  uint8_t compressed[5];
  memcpy_P(compressed, &(ExternalCharset.map[idx].mapT), 5);

  // Create new coresponding letter in CGRAM
  tranpose(compressed, bitmap);
  createChar(placeOrd, bitmap);
  CGRAMCharacterList[placeOrd] = idx;

  return placeOrd;
}

void LCDI2C_UTF8::clearCGRAMCharacters() {
  CGRAMCharacterNum = 0;
  memset(CGRAMCharacterList, NOTFOUND, CGRAM_SIZE);
}

uint8_t LCDI2C_UTF8::getCGRAMCharacterOrder(uint8_t idx) {
  for (uint8_t ord = 0; ord < CGRAMCharacterNum; ord++)
    if (CGRAMCharacterList[ord] == idx)
      return ord;
  return NOTFOUND;
}

// Internal linkage used for getExternalCharacterIndex()
static int cmpExternalCharacter(const void *keyp, const void *entryp) {
  uint16_t code = *(uint16_t *)keyp;
  const CustomCharacter *entry = (const CustomCharacter *)entryp;
  uint16_t entryCode = pgm_read_word(&(entry->code));
  return (code > entryCode) - (code < entryCode);
}

uint8_t LCDI2C_UTF8::getExternalCharacterIndex(uint16_t c) {
  const CustomCharacter *entry = (const CustomCharacter *)bsearch(
      &c, ExternalCharset.map, ExternalCharset.num, sizeof(CustomCharacter),
      cmpExternalCharacter);

  if (entry)
    return entry - ExternalCharset.map;
  else
    return NOTFOUND;
}

uint8_t LCDI2C_UTF8::getExternalCharacter(uint16_t code, uint8_t col, uint8_t row) {
  uint8_t idx, ord;

  idx = getExternalCharacterIndex(code);
  if (idx == NOTFOUND)
    return NOTFOUND;

  // Found this code in the external charset, continue to find it in CGRAM.
  ord = getCGRAMCharacterOrder(idx);
  if (ord == NOTFOUND) {                // None exists in CGRAM
    if (CGRAMCharacterNum < CGRAM_SIZE) { // Run out of CGRAM?
      ord = createCGRAMCharacter(idx);     // No -> Create a new letter in CGRAM
      // Fix wrong cursor moving when creating custom character
      setCursor(col, row);
    } else // Yes -> Replace with surrogate ASCII letter
	  if (ExternalCharset.mapper != NULL)
		ord = (uint8_t)ExternalCharset.mapper(code);
      else
        ord = '*';
  }
  return ord;
}

// Internal linkage used for getInternalCharacter()
static int cmpInternalCharacter(const void *keyp, const void *entryp) {
  uint16_t code = *(uint16_t *)keyp;
  const ROMCharacter *entry = (const ROMCharacter *)entryp;
  uint16_t entryCode = pgm_read_word(&(entry->code));
  return (code > entryCode) - (code < entryCode);
}

uint8_t LCDI2C_UTF8::getInternalCharacter(uint16_t code) {
  const ROMCharacter *entry = (const ROMCharacter *)bsearch(
      &code, InternalCharset.map, InternalCharset.num, sizeof(ROMCharacter), cmpInternalCharacter);

  if (entry)
	// Load character code from PROGMEM (flash on AVR, ESP8266, ESP32) to RAM
    return pgm_read_byte(&(entry->link));
  else
    return NOTFOUND;
}

// Mapping from Code point to one equivalent character on LCD's ROM or CGRAM.
uint16_t LCDI2C_UTF8::getCharacter(uint16_t code) {
  // code is ASCII or Latin-1 character?
  if (code < 0x80) {          // ASCII character ?
    if (code > 0x0F)
      return (uint16_t)code;  // Printable
    else
      return (uint16_t)'*';   // Non-printable
  }

  // Look for Unicode character in external character set first
  uint8_t ord;
  if (ExternalCharset.map != NULL) {
    ord = getExternalCharacter(code, cursorColumn, cursorRow);
    if (ord != NOTFOUND)      // Is character in external charset ?
      return (uint16_t)ord;   // Return CGRAM character address
  }

  // Look for Unicode character in internal character set
  if (InternalCharset.map != NULL) {
    ord = getInternalCharacter(code);
    if (ord != NOTFOUND)      // Is character in internal charset (ROM)?
      return (uint16_t)ord;   // Return ROM character address
  }
  
  if (code < 0x100)           // Latin-1 Supplement character ?
    return (uint16_t)code;    // Printable with Latin-1 ROM
  else
    return (uint16_t)'*';     // Unknown character
}

// Printing char* 'text' that contains multibyte UTF8 letters,
// automatically moving to new line when reaching last column
// 'pause' >= 0: delay 'pause' seconds before printing on next page
size_t LCDI2C_UTF8::print(const char text[], int pause) {
  uint16_t code;
  uint16_t ord;
  uint8_t length, nbytes;
  size_t nletters = 0;
  bool skip_print;

  // Look at each UTF-8 byte in text till the end
  for (uint16_t i = 0; text[i] != '\0'; i += nbytes, nletters++) {
    // Convert to appropriate code point (UTF-16). Out: nbytes = bytes used in
    // the convetion.
    code = getCodePoint((const byte *)&text[i], nbytes);

    // Check for enough spaces to print the whole word
    skip_print = false;
    if (autoNewLine && (cursorColumn > nextWordEndCol)) {
      length = nextWordLength(
          (const byte *)text, i,
          code); // Note that we don't check again on the same word
      if (length)
        nextWordEndCol =
            (length > colNum ? colNum - 1 : cursorColumn + length - 1);
      if (nextWordEndCol >=
          colNum) { // Not enough columns to print the whole word?
        if ((cursorRow + 1) % rowNum) { // Print it if next row exists
          newLine(); // Automatically move to the next row to print the whole
                     // next word
          if (code == 0x20)
            skip_print = true; // Don't print leading space of next word
        } else {               // No row left to print
          if (pause > 0)
            delay(pause * 1000);
          clear(); // Automatically clear LCD and CGRAM for printing the whole
                   // next word
        }
      }
    }

    // Process to print the character 'code'
    if (!skip_print &&
        cursorColumn < colNum) { // The leading space not printed after auto
                                 // moving, and don't move the cursor
      // Retrieve order in LCD's ROM or CGRAM for the character 'code'
      ord = getCharacter(code);
      if (ord < 0x100) // Only one character returned
        write(uint8_t(ord));
      else { // Two character returned (base and diacritic), like in Katakana.
        write(uint8_t(ord & 0x00FF)); // Print base character (low byte)
        write(uint8_t(ord >> 8));     // Print diacritical character (high byte)
        ++cursorColumn; // Move 1 pos cause printing 2 characters at once
                        // (having enough space)
      }

      // Move cursor to next position
      if (++cursorColumn ==
          colNum) { // Check if the cursor exceeds max column of LCD screen?
        if (text[i + nbytes] != '\0') { // Check if the end of 'text'?
          if (autoNewLine) {
            if ((cursorRow + 1) %
                rowNum) { // Check if existing rows left to print?
              newLine();  // Automatically move to the next row if the cursor
                          // exceeds colNum
            } else {
              if (pause >= 0)
                delay(pause * 1000);
              clear(); // Automatically clear LCD and CGRAM if no space left to
                       // print
            }
          } else { // autoNewLine
            cursorColumn =
                colNum; // Keep the cursor staying at the end of LCD screen
          }
        }
      }
    }
  }

  return nletters;
}

// Printing String 'text' that contains multibyte UTF8 letters,
// automatically moving to new line when reaching last column
// 'pause' >= 0: delay 'pause' seconds before printing on next page
size_t LCDI2C_UTF8::print(const String &text, int pause) {
  unsigned int size = text.length() + 1;
  char buff[size];
  text.toCharArray(buff, size);
  return print(buff, pause);
}

// Printing char* 'text' that contains multibyte UTF8 letters + new line,
// automatically moving to new line when reaching last column
// 'pause' >= 0: delay 'pause' seconds before printing on next page
size_t LCDI2C_UTF8::println(const char text[], int pause) {
  size_t len = print(text, pause);
  newLine();
  return len;
}

// Printing String 'text' that contains multibyte UTF8 letters + new line,
// automatically moving to new line when reaching last column
// 'pause' >= 0: delay 'pause' seconds before printing on next page
size_t LCDI2C_UTF8::println(const String &text, int pause) {
  size_t len = print(text, pause);
  newLine();
  return len;
}

size_t LCDI2C_UTF8::println(void) {
  newLine();
  return 0;
}

size_t LCDI2C_UTF8::print(char c) {
#if defined(ARDUINO) && ARDUINO >= 100
  return write(static_cast<uint8_t>(c));
#else
  write(static_cast<uint8_t>(c));
  return 1;
#endif
}

size_t LCDI2C_UTF8::print(unsigned char b, int base) {
  return print((unsigned long)b, base);
}

size_t LCDI2C_UTF8::print(int n, int base) { return print((long)n, base); }

size_t LCDI2C_UTF8::print(unsigned int n, int base) {
  return print((unsigned long)n, base);
}

size_t LCDI2C_UTF8::print(long n, int base) {
  size_t len = Print::print(n, base);
  cursorColumn += len;

  return len;
}

size_t LCDI2C_UTF8::print(unsigned long n, int base) {
  size_t len = Print::print(n, base);
  cursorColumn += len;

  return len;
}

size_t LCDI2C_UTF8::print(double n, int digits) {
  size_t len = Print::print(n, digits);
  cursorColumn += len;

  return len;
}

size_t LCDI2C_UTF8::println(char c) {
  size_t len = print(c);
  newLine();
  return len;
}

size_t LCDI2C_UTF8::println(unsigned char b, int base) {
  return println((unsigned long)b, base);
}

size_t LCDI2C_UTF8::println(int n, int base) { return println((long)n, base); }

size_t LCDI2C_UTF8::println(unsigned int n, int base) {
  return println((unsigned long)n, base);
}

size_t LCDI2C_UTF8::println(long n, int base) {
  size_t len = Print::print(n, base);
  newLine();

  return len;
}

size_t LCDI2C_UTF8::println(unsigned long n, int base) {
  size_t len = Print::print(n, base);
  newLine();

  return len;
}

size_t LCDI2C_UTF8::println(double n, int digits) {
  size_t len = Print::print(n, digits);
  newLine();

  return len;
}