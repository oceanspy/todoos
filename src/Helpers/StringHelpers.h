#ifndef TODOOS_STRINGHELPERS_H
#define TODOOS_STRINGHELPERS_H

#include <algorithm>
#include <cwchar>
#include <iomanip>
#include <iterator>
#include <random>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

class StringHelpers
{
  public:
    static std::string randomString(int len = 4);
    static std::string randomAlNumString(int len = 4);
    static std::string randomLettersLowercase(int len = 4);
    static std::wstring stringToWstring(const std::string& str);
    static std::string wstringToString(const std::wstring& str);
    static std::string colorize(const std::string& text, const std::string& color);
    static std::string adjustStringLength(const std::string& str, int length, char fill = ' ');
    static std::string adjustStringLengthWithString(std::string str, int length, const std::string& fill = "");
    // Terminal columns taken by the text, color codes ignored (same as displayWidth)
    static std::size_t countCharsWithoutBashCodes(const std::string& str);
    // ---- terminal width of UTF-8 text, independent of the locale ----
    static std::string stripBashCodes(const std::string& str);
    // User-perceived characters: a base character with its combining marks, variation selectors, skin tones,
    // emoji joined by ZWJ, or a pair of regional indicators (flag)
    static std::vector<std::string> graphemes(const std::string& str);
    // Columns taken by one code point on its own: 0 (combining, joiners, selectors), 1 or 2 (wide, emoji)
    static int codePointWidth(char32_t codePoint);
    // Columns taken by one grapheme: an emoji with a joiner, skin tone or VS16 is 2
    static int graphemeWidth(const std::string& grapheme);
    static std::size_t displayWidth(const std::string& str);
    static bool containsWord(const std::string& str, const std::string& word);
    static bool isBeginningOfWord(const std::string& str, const std::string& word);
    static bool isBeginningOfAnyWords(const std::string& completeWord, const std::string& wordToSearch);
    static bool containsString(const std::string& str, const std::string& word);
    static std::string toUpper(const std::string& str);
    static std::string toLower(const std::string& str);
    static std::string filterAlnumAndSpace(const std::string& str);
    static std::vector<std::string> split(const std::string& basicString, char i);
    static bool isAlnum(const std::string& str);
    static std::string escapeChar(const std::string& str, char charToReplace = ' ');
    static std::string vectorToString(std::vector<std::string> arguments);
};

#endif // TODOOS_STRINGHELPERS_H
