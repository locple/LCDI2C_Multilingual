/*
  ** LCDI2C_UTF8 class **
  Base class for printing UTF8 strings (NFC normalized) to I2C LCD
  Author:  Loc P. Le <phuocloc@gmail.com>
  https://github.com/locple/LCDI2C_Multilingual
*/
#pragma once
#include <Arduino.h>
#include "LCDI2C.h"
#include "LCDI2C_Types.h"


class LCDI2C_UTF8 : public LCDI2C {
public:
  // Regular constructor and language ROM-specified constructor
  LCDI2C_UTF8(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows);
  LCDI2C_UTF8(uint8_t lcd_addr, uint8_t lcd_cols, uint8_t lcd_rows, LanguagePack pack);

  // Screen control methods
  void begin(uint8_t cols, uint8_t lines, uint8_t dotsize);
  void clear();                 // Clear LCD screen
  void home();                  // Move cursor to top first position
  void setCursor(uint8_t col, uint8_t row);
  uint8_t getCursorColumn() { return cursorColumn; }
  uint8_t getCursorRow() { return cursorRow; }
  void setLongestWordLength(uint8_t);
  void setAutoNewLine(bool);
  using LCDI2C::write;          // Use the parent's method

  // Print methods: regular, new line at last column, pause with timer, print number, etc.
  // Notes:
  // - print((char) 0xD0) -> print character at address 0xD0 in LCD's ROM
  // - print('Ź') -> print a number (converted from UTF-8 code of Ź). Use print("Ź") instead.
  size_t print(const char[], int pause);
  size_t print(const String &, int pause = 0);
  size_t println(const char[], int pause = 0);
  size_t println(const String &, int pause = 0);
  size_t println(void);
  size_t print(char);               // Print ASCII char (not UTF-8 charracter)
  size_t print(unsigned char, int = DEC);
  size_t print(int, int = DEC);
  size_t print(unsigned int, int = DEC);
  size_t print(long, int = DEC);
  size_t print(unsigned long, int = DEC);
  size_t print(double, int = 2);
  size_t println(char);             // Print ASCII char (not UTF-8 charracter)
  size_t println(unsigned char, int = DEC);
  size_t println(int, int = DEC);
  size_t println(unsigned int, int = DEC);
  size_t println(long, int = DEC);
  size_t println(unsigned long, int = DEC);
  size_t println(double, int = 2);

private:
  uint8_t longestWordLength;
  uint8_t checkNextWordCol;

protected:
  // Table of all internal character code points to their ROM character code
  ROMPack InternalCharset;

  // Table of all external character code points to their 5x8 font bitmap
  LanguagePack ExternalCharset;

  // List marking custom letters used in CGRAM (Note: NOTFOUND = unallocated)
  uint8_t CGRAMCharacterList[CGRAM_SIZE] = {
          NOTFOUND, NOTFOUND, NOTFOUND, NOTFOUND,
          NOTFOUND, NOTFOUND, NOTFOUND, NOTFOUND
  };
  uint8_t CGRAMCharacterNum = 0;

  uint8_t nextWordEndCol;
  uint8_t colNum, rowNum;
  uint8_t cursorColumn, cursorRow;
  bool autoNewLine;

  void newLine();
  uint8_t getUTF8ByteNum(const byte[]);
  uint16_t getCodePoint(const byte[], uint8_t &);

  // Tranpose charmap "src" 5x8 to charmap "dst" 8x5
  void tranpose(const uint8_t src[], uint8_t dst[]);

  // Create new letter having index "idx" in "CGRAMCharacterList"
  uint8_t createCGRAMCharacter(uint8_t idx);

  // Dismiss all custom letters currently used in CGRAM
  void clearCGRAMCharacters();

  // Check the existing of a letter index in CGRAM
  uint8_t getCGRAMCharacterOrder(uint8_t idx);

  // Get index of a letter in "ExternalCharset.map"
  uint8_t getExternalCharacterIndex(uint16_t c);

  uint8_t getExternalCharacter(uint16_t code, uint8_t col, uint8_t row);

  uint8_t getInternalCharacter(uint16_t code);

  virtual uint16_t getCharacter(uint16_t code);

  virtual uint8_t nextWordLength(const byte[], uint16_t, uint16_t);
};