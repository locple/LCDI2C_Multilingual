<style>
  table { width: 100% !important; display: table !important; }
  table thead tr th { background-color: #fff3cd !important; color: #000000 !important; }
  /* table tbody tr { background-color: transparent !important; } */
</style>
# LiquidCrystal_I2C_Multilingual
Arduino library for displaying multilingual UTF-8 strings on text-based LCDs (LCD1602, LCD2004, etc.) via I2C (PCF8574).
- Uses the class names prefixed with **LCDI2C**; their methods are similar to those in the well-known *LiquidCrystal_I2C* class.
- Supports display using two types of character sets, depending on the ROM type of your LCD chip:
  - *Internal character set*: utilizes ROM built-in fonts to display UTF-8 text. The LCD module must support your language characters.
  - *External character set*: if the LCD's ROM lacks of some or all of the language's characters, the library will attempt to use LCD's CGRAM to create custom characters for display.
> ⚠️ **Notes**:
> - Unicode strings should be normalized to the NFC form before use to ensure optimal compatibility.
> - Due to limited capacity of the CGRAM, display using external character set allows for a **maximum of 8 distinct custom characters simultaneously**.

## Usage:
- The **LCDI2C prefixed class name** (as well as the header file name) is chosen based on the ROM type of the LCD module. The internal character set is the ROM built-in language.
- Custom language characters can be added by passing the **corresponding language pack** as the final argument to the class constructor. The external character set is the language pack.
- Print UTF-8 strings in a manner similar to the popular *LiquidCrystal_I2C* class.

## LCDI2C prefixed classes
<table style="width: 100%;">
  <tr style="background-color: #fff3cd; color: #000000;">
    <th style="width: 7%;"><i>Classes</i> ►</th>
    <th>LCDI2C_Generic</th>
    <th>LCDI2C_Cyrillic</th>
    <th>LCDI2C_Latin</th>
    <th>LCDI2C_LatinB</th>
    <th>LCDI2C_LatinRussian</th>
    <th>LCDI2C_Katakana</th>
  </tr>
  <tr style="background-color: transparent;" align="center" valign="top">
    <td valign="middle"><strong>ROM types</strong></td>
    <td>Generic ROM</td>
    <td>Cyrillic ROM</td>
    <td>Latin-1 ROM</td>
    <td>Latin-1 ROM<br><small>version B</small></td>
    <td>Latin-1 ROM<br><small>w/ Russian</small></td>
    <td>Katakana ROM</td>
  </tr>
  <tr style="background-color: transparent;" valign="top">
    <td align="center" valign="middle"><strong>Supported chips</strong></td>
    <td><small>Hitachi HD44780U - A00<br>Samsung KS0066 - F00, F04<br>Sitronix ST7066U - 0A<br>Sunplus SPLC780D - 01<br>Wuxi AIP31066</small></td>
    <td><small>Sitronix ST7066U - 0T<br>Sunplus SPLC780D - 02<br>Wuxi AIP31066 - W3</small></td>
    <td><small>Hitachi HD44780U - A02<br>Sitronix ST7066U - 0R</small></td>
    <td><small>Sitronix ST7066 - 0B<br>Wuxi AIP31066 - W2</small></td>
    <td><small>Hitachi HD44780U - A02<br>Sitronix ST7066U - 0R</small></td>
    <td><small>Hitachi HD44780U - A00<br>Samsung KS0066 - F00, F04<br>Sitronix ST7066U - 0A<br>Sunplus SPLC780D - 01<br>Wuxi AIP31066</small></td>
  </tr>
  <tr style="background-color: transparent;" align="center" valign="top">
    <td align="center" valign="middle"><strong>Built-in languages</strong></td>
    <td>English</td>
    <td>English,<br>Russian</td>
    <td>Western European</td>
    <td>Western European</td>
    <td>Western European,<br>Russian</td>
    <td>English,<br>Japanese Katakana</td>
  </tr>
</table>

## Language pack matrix
|     *Language ▼*      | **LCDI2C_Generic**|**LCDI2C_Cyrillic**| **LCDI2C_Latin** |   **LCDI2C_LatinB**  |  **LCDI2C_LatinRussian** |**LCDI2C_Katakana**|
|:---------------------:|:-----------------:|:-----------------:|:----------------:|:--------------------:|:------------------------:|:-----------------:|
|    **Azerbaijani**    |    Azerbaijani    |    Azerbaijani    |MissingAzerbaijani|   MissingAzerbaijani |    MissingAzerbaijani    |    Azerbaijani    |
|    **Belarusian**     |    Belarusian     | MissingBelarusian |    Belarusian    |          ❌         |         Belarusian       |        ❌         |
|     **Bulgarian**     |    Bulgarian      | MissingBulgarian  |    Bulgarian     |          ❌         |         Bulgarian        |        ❌         |
|      **English**      |        ✔️        |        ✔️         |        ✔️       |          ✔️          |            ✔️           |        ✔️         |
|      **French**       |      French       |      French       |  MissingFrench   |     MissingFrench    |       MissingFrench      |      French       |
|      **German**       |      German       |      German       |  MissingGerman   |     MissingGerman    |       MissingGerman      |      German       |
|     **Japanese**      |        ❌        |        ❌         |        ❌        |          ❌         |            ❌           |      ✔️ (Kana)    |
|     **Mongolian**     |    Mongolian      | MissingMongolian  |    Mongolian     |          ❌         |         Mongolian        |        ❌         |
|      **Polish**       |      Polish       |      Polish       |     Polish       |         Polish       |          Polish          |      Polish       |
|      **Russian**      |      Russian      |        ✔️        |     Russian      |          ❌          |      ✔️ (uppercase)     |        ❌         |
|      **Turkish**      |      Turkish      |      Turkish      |  MissingTurkish  |    MissingTurkish    |       MissingTurkish     |      Turkish      |
|     **Ukrainian**     |     Ukrainian     | MissingUkrainian  |    Ukrainian     |          ❌         |         Ukrainian        |        ❌         |
|    **Vietnamese**     |     Vietnamese    |     Vietnamese    |    Vietnamese    |       Vietnamese     |         Vietnamese       |     Vietnamese    |
|  **Western European** |       Latin       |       Latin       |        ✔️       |          ✔️          |            ✔️           |       Latin       |
| Symbols **° € ~ ≈**   |      Symbols      |      Symbols      |      Symbols     |        Symbols       |          Symbols         |      Symbols      |

> ✔️: No need to use a language pack &emsp;&emsp; ❌: Not support the language pack<br>
> **\<Language name\>**: Full language pack<br>
> **Missing\<Language name\>**: Supplement language pack (to the internal character set)

## Examples:
### Print English string to LCD1602
```C++
#include <LCDI2C_Generic.h>       // Generic LCD (English/ASCII)
LCDI2C_Generic lcd(0x27, 16, 2);  // I2C address: 0x27; Display size: 16x2

void setup() {
  lcd.init();                     // Initialize the LCD
  lcd.backlight();                // Turn on the LCD backlight
  lcd.print("Hello World!");      // Print "Hello World!" to the LCD
}
void loop() {}
```

### Print Finnish string to LCD1602
```C++
//#include <LCDI2C_Multilingual.h>      // Include the master header file
#include <LCDI2C_Generic.h>             // or the individual header file
LCDI2C_Generic lcd(0x27, 16, 2, Latin); // Language pack = Latin

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Lämpötila:  25°C");
}
void loop() {}
```

### Print French string to LCD1602 (with Latin-1 ROM)
```C++
//#include <LCDI2C_Multilingual.h>
#include <LCDI2C_Latin.h>                     // Internal charset = LatinROM
LCDI2C_Latin lcd(0x27, 16, 2, MissingFrench); // Language pack = MissingFrench

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.println("Cœur brûlé à 15€");
  lcd.print("Dès Noël, Æther!");
}
void loop() {}
```

### Print a long Russian string to LCD2004 (with Cyrillic ROM)
```C++
#include <LCDI2C_Cyrillic.h>
LCDI2C_Cyrillic lcd(0x27, 20, 4);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Подмосковные вечера - одна из самых популярных советских песен, её исполняли \
известные эстрадные и академические певцы, хоры и оркестры в СССР и за рубежом.", 3); // wait 3s
}
void loop() {}
```

### Print a Vietnamese string to LCD1602
```C++
#include <LCDI2C_Generic.h>
LCDI2C_Generic lcd(0x27, 16, 2, Vietnamese); // Language pack = Vietnamese

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.println("Xin chào");
  lcd.print("Việt Nam!");
}
void loop() {}
```

### Print dual languages to LCD1602 (with Cyrillic ROM)
```C++
#include <LCDI2C_Cyrillic.h>
LCDI2C_Cyrillic lcd(0x27, 16, 2, Turkish); // Language pack = Turkish

void setup() {
  lcd.init(); lcd.backlight();
  lcd.println("Select language:");
  lcd.println("1. English");
  lcd.println("2. Türkçe");
  lcd.println("3. Русский");
}
void loop() {}
```

*See more demos in examples folder.*

## Method print()
- `print(text)`: print UTF-8 text (String or char[]) to LCD
> If no room on current line for the next word, it'll be printed on the next line.
- `print(text, nsec)`: print long text with **nsec** seconds paused
> If no more space on the screen to print, wait for **nsec** seconds to allow the audience time to read it, then clear the screen to display the next part.

## Backward compatibility
- Legacy programs must use the master header file **LCDI2C_Multilingual.h** instead of individual header files.
- Legacy classes:
  - **LCDI2C_Generic**, **LCDI2C_Katakana**: continue to function as expected in the new version.
  - **LCDI2C_Russian**, **LCDI2C_Vietnamese**: still functional, but may be removed in future versions.
  - *LCDI2C_Latin* must be renamed to **LCDI2C_LatinB**
  - *LCDI2C_RussianLatin* must be renamed to **LCDI2C_LatinRussian**
  - Obsolete classes: *LCDI2C_Symbols*, *LCDI2C_Katakana_Symbols*, *LCDI2C_Latin_Symbols*, *LCDI2C_RussianLatin_Symbols*, *LCDI2C_Russian_Symbols*, *LCDI2C_Katakana_Vietnamese*, *LCDI2C_Latin_Vietnamese*, *LCDI2C_RussianLatin_Vietnamese*, *LCDI2C_Russian_Vietnamese*.

## Hardware references
### Hardware Required
*Similar to LiquidCrystal_I2C*
- **MCU dev board**: Arduino /Uno/Mini/Nano/Micro, ESP8266, ESP32, WeMos LOLIN D1 Mini, WeMos LOLIN D32, etc.
- **LCD** (1602, 2004, etc.) using controller:
  Hitachi HD44780U, Samsung KS0066, Sitronix ST7066U, Sunplus SPLC780D, Wuxi AIP31066, etc.

  *For convenience, you can buy LCD with an I2C adapter soldered instead doing it yourself.*
- **I2C adapter** using PCF8574 chip having 1x16-pin or 2x8-pin interface to LCD.

  *Refer to table below to find the I2C adapter having right pin type for the LCD:*

|   LCD  | 0801 | 0802 | 1601 | 1602 | 1604 | 2002 | 2004 | 2402 | 4002 | 4004 |
|:------:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|
|Pin type|2x7 +2|  2x8 | 1x16 | 1x16 | 1x16 | 2x8  | 1x16 |  2x8 |  2x8 |  2x8 |

### I2C Wiring
*Similar to LiquidCrystal_I2C*
- Solder or connect I2C's 1x16 (or 2x8) pins to LCD's 1x16 (or 2x8) pins
- Connect I2C's GND pin to MCU's GND pin
- Connect I2C's VCC pin to MCU's VIN pin
- Connect I2C's **SCL** pin to MCU's SCL pin (*see table below for pin location*)
- Connect I2C's **SDA** pin to MCU's SDA pin (*see table below for pin location*)

|    Pin  | Arduino Uno/Mini/Nano | Arduino Micro | LOLIN D1 Mini | ESP8266 | LOLIN D32 | ESP32 |
|:-------:|:---------------------:|:-------------:|:-------------:|:-------:|:-----:|:-----:|
| **SCL** |           A5          |       3       |        5      |   D1    |  22   |  D22  |
| **SDA** |           A4          |       2       |        4      |   D2    |  21   |  D21  |

### Find Display Size
|  LCD  | 0801 | 0802 | 1601 | 1602 | 1604 | 2002 | 2004 | 2402 | 4002 | 4004 |
|:-----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|:----:|
|columns|   8  |   8  |  16  |  16  |  16  |  20  |  20  |  24  |  40  |  40  |
|  rows |   1  |   2  |   1  |   2  |   4  |   2  |   4  |   2  |   2  |   4  |

### Find I2C Address
See pin A0, A1, A2 on I2C adapter:

For I2C PCF8574 using **TI** (Texas Instruments) chip: *(most likely **0x27**)*

![I2C TI PCF8574](https://lastminuteengineers.com/wp-content/uploads/arduino/I2C-LCD-Address-Selection-Jumper-Table-for-TI.png)

For I2C PCF8574 using **NXP** chip: *(most likely **0x3F**)*

![I2C NXP PCF8574](https://lastminuteengineers.com/wp-content/uploads/arduino/I2C-LCD-Address-Selection-Jumper-Table-for-NXP.png)

Otherwise, use I2C scanning program to detect I2C address:
https://learn.adafruit.com/scanning-i2c-addresses/arduino

⚠️ *Be careful: cheap LCD modules often experience liquid crystal degradation after a long period.*