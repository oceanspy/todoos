#include "StringHelpers.h"

static std::mt19937&
getGenerator()
{
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

std::string
StringHelpers::randomString(const int len)
{
    static const char alphanum[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                   "abcdefghijklmnopqrstuvwxyz";
    std::uniform_int_distribution<int> dis(0, sizeof(alphanum) - 2);
    std::string tmp_s;
    tmp_s.reserve(len);

    for (int i = 0; i < len; ++i) {
        tmp_s += alphanum[dis(getGenerator())];
    }

    return tmp_s;
}

std::string
StringHelpers::randomAlNumString(const int len)
{
    static const char alphanum[] = "0123456789"
                                   "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                   "abcdefghijklmnopqrstuvwxyz";
    std::uniform_int_distribution<int> dis(0, sizeof(alphanum) - 2);
    std::string tmp_s;
    tmp_s.reserve(len);

    for (int i = 0; i < len; ++i) {
        tmp_s += alphanum[dis(getGenerator())];
    }

    return tmp_s;
}

std::string
StringHelpers::randomLettersLowercase(const int len)
{
    static const char alphanum[] = "abcdefghijklmnopqrstuvwxyz";
    std::uniform_int_distribution<int> dis(0, sizeof(alphanum) - 2);
    std::string tmp_s;
    tmp_s.reserve(len);

    for (int i = 0; i < len; ++i) {
        tmp_s += alphanum[dis(getGenerator())];
    }

    return tmp_s;
}

std::wstring
StringHelpers::stringToWstring(const std::string& str)
{
    if (str.empty())
        return {};
    const char* src = str.c_str();
    std::mbstate_t state{};
    std::size_t len = std::mbsrtowcs(nullptr, &src, 0, &state);
    if (len == static_cast<std::size_t>(-1))
        return {};
    std::wstring wstr(len, L'\0');
    src = str.c_str();
    state = std::mbstate_t{};
    std::mbsrtowcs(wstr.data(), &src, len, &state);
    return wstr;
}

std::string
StringHelpers::wstringToString(const std::wstring& wstr)
{
    if (wstr.empty())
        return {};
    const wchar_t* src = wstr.c_str();
    std::mbstate_t state{};
    std::size_t len = std::wcsrtombs(nullptr, &src, 0, &state);
    if (len == static_cast<std::size_t>(-1))
        return {};
    std::string str(len, '\0');
    src = wstr.c_str();
    state = std::mbstate_t{};
    std::wcsrtombs(str.data(), &src, len, &state);
    return str;
}

std::string
StringHelpers::colorize(const std::string& text, const std::string& color)
{
    return color + text + "\033[0m";
}

std::string
StringHelpers::adjustStringLength(const std::string& str, int length = 10, const char fill)
{
    const int width = static_cast<int>(displayWidth(str));

    // Pad if the string is shorter than length columns
    if (width < length) {
        return str + std::string(length - width, fill);
    }

    // Exact or truncated: the color codes are removed
    // TODO: implement a way to put back the bash codes
    const std::string plain = stripBashCodes(str);
    if (width == length || length <= 0) {
        return length <= 0 ? "" : plain;
    }

    // Truncate on whole characters (an emoji is never cut), then the marker
    const int kept = length > 5 ? length - 3 : length - 1;
    const std::string marker = length > 5 ? "-  " : " ";
    std::string result;
    int resultWidth = 0;
    for (const std::string& grapheme : graphemes(plain)) {
        const int graphemeColumns = graphemeWidth(grapheme);
        if (resultWidth + graphemeColumns > kept) {
            break;
        }
        result += grapheme;
        resultWidth += graphemeColumns;
    }
    return result + std::string(kept - resultWidth, ' ') + marker;
}

std::string
StringHelpers::adjustStringLengthWithString(std::string str, int length, const std::string& fill)
{
    std::size_t inputLength = countCharsWithoutBashCodes(str);

    if (inputLength >= length) {
        return str;
    }

    // Pad fill string after the input string if the string is shorter than length characters
    int fillLength = length - inputLength;
    for (int i = 0; i < fillLength; i++) {
        str += fill;
    }
    return str;
}

std::size_t
StringHelpers::countCharsWithoutBashCodes(const std::string& str)
{
    return displayWidth(str);
}

std::string
StringHelpers::stripBashCodes(const std::string& str)
{
    static const std::regex ansi_escape_code("\033\\[[0-9;]*m");
    return std::regex_replace(str, ansi_escape_code, "");
}

namespace {

// Decodes the UTF-8 code point at `position` and moves `position` after it. An invalid byte is
// returned as U+FFFD and skipped alone, so a broken string still has a width.
char32_t
decodeUtf8(const std::string& str, std::size_t& position)
{
    const auto byte = [&str](std::size_t at) { return static_cast<unsigned char>(str[at]); };
    const unsigned char first = byte(position);
    int length = first < 0x80 ? 1 : (first >> 5) == 0x6 ? 2 : (first >> 4) == 0xE ? 3 : (first >> 3) == 0x1E ? 4 : 0;
    if (length == 0 || position + length > str.size()) {
        position++;
        return 0xFFFD;
    }
    char32_t codePoint = length == 1 ? first : first & (0xFF >> (length + 1));
    for (int i = 1; i < length; i++) {
        if ((byte(position + i) & 0xC0) != 0x80) {
            position++;
            return 0xFFFD;
        }
        codePoint = (codePoint << 6) | (byte(position + i) & 0x3F);
    }
    position += length;
    return codePoint;
}

bool
inRanges(char32_t codePoint, std::initializer_list<std::pair<char32_t, char32_t>> ranges)
{
    return std::ranges::any_of(
        ranges, [codePoint](const auto& range) { return codePoint >= range.first && codePoint <= range.second; });
}

constexpr char32_t ZERO_WIDTH_JOINER = 0x200D;
constexpr char32_t EMOJI_PRESENTATION = 0xFE0F;

bool
isRegionalIndicator(char32_t codePoint)
{
    return codePoint >= 0x1F1E6 && codePoint <= 0x1F1FF;
}

} // namespace

int
StringHelpers::codePointWidth(char32_t codePoint)
{
    if (codePoint == 0 || codePoint < 0x20 || (codePoint >= 0x7F && codePoint < 0xA0)) {
        return 0;
    }
    // Combining marks, zero-width spaces and joiners, variation selectors, skin tones, tags
    if (inRanges(codePoint,
                 { { 0x0300, 0x036F },
                   { 0x0483, 0x0489 },
                   { 0x0591, 0x05BD },
                   { 0x0610, 0x061A },
                   { 0x064B, 0x065F },
                   { 0x0E31, 0x0E31 },
                   { 0x0E34, 0x0E3A },
                   { 0x1AB0, 0x1AFF },
                   { 0x1DC0, 0x1DFF },
                   { 0x200B, 0x200F },
                   { 0x2028, 0x202E },
                   { 0x2060, 0x2064 },
                   { 0x20D0, 0x20FF },
                   { 0xFE00, 0xFE0F },
                   { 0xFE20, 0xFE2F },
                   { 0x1F3FB, 0x1F3FF },
                   { 0xE0000, 0xE007F },
                   { 0xE0100, 0xE01EF } })) {
        return 0;
    }
    // East Asian wide and fullwidth, and emoji shown as emoji by default
    if (inRanges(codePoint,
                 { { 0x1100, 0x115F },   { 0x231A, 0x231B },   { 0x2329, 0x232A },   { 0x23E9, 0x23EC },
                   { 0x23F0, 0x23F0 },   { 0x23F3, 0x23F3 },   { 0x25FD, 0x25FE },   { 0x2614, 0x2615 },
                   { 0x2648, 0x2653 },   { 0x267F, 0x267F },   { 0x2693, 0x2693 },   { 0x26A1, 0x26A1 },
                   { 0x26AA, 0x26AB },   { 0x26BD, 0x26BE },   { 0x26C4, 0x26C5 },   { 0x26CE, 0x26CE },
                   { 0x26D4, 0x26D4 },   { 0x26EA, 0x26EA },   { 0x26F2, 0x26F3 },   { 0x26F5, 0x26F5 },
                   { 0x26FA, 0x26FA },   { 0x26FD, 0x26FD },   { 0x2705, 0x2705 },   { 0x270A, 0x270B },
                   { 0x2728, 0x2728 },   { 0x274C, 0x274C },   { 0x274E, 0x274E },   { 0x2753, 0x2755 },
                   { 0x2757, 0x2757 },   { 0x2795, 0x2797 },   { 0x27B0, 0x27B0 },   { 0x27BF, 0x27BF },
                   { 0x2B1B, 0x2B1C },   { 0x2B50, 0x2B50 },   { 0x2B55, 0x2B55 },   { 0x2E80, 0x303E },
                   { 0x3041, 0x33FF },   { 0x3400, 0x4DBF },   { 0x4E00, 0x9FFF },   { 0xA000, 0xA4CF },
                   { 0xA960, 0xA97F },   { 0xAC00, 0xD7A3 },   { 0xF900, 0xFAFF },   { 0xFE10, 0xFE19 },
                   { 0xFE30, 0xFE6F },   { 0xFF00, 0xFF60 },   { 0xFFE0, 0xFFE6 },   { 0x16FE0, 0x16FE4 },
                   { 0x17000, 0x18CFF }, { 0x1B000, 0x1B2FF }, { 0x1F004, 0x1F004 }, { 0x1F0CF, 0x1F0CF },
                   { 0x1F18E, 0x1F18E }, { 0x1F191, 0x1F19A }, { 0x1F200, 0x1F2FF }, { 0x1F300, 0x1F320 },
                   { 0x1F32D, 0x1F335 }, { 0x1F337, 0x1F37C }, { 0x1F37E, 0x1F393 }, { 0x1F3A0, 0x1F3CA },
                   { 0x1F3CF, 0x1F3D3 }, { 0x1F3E0, 0x1F3F0 }, { 0x1F3F4, 0x1F3F4 }, { 0x1F3F8, 0x1F43E },
                   { 0x1F440, 0x1F440 }, { 0x1F442, 0x1F4FC }, { 0x1F4FF, 0x1F53D }, { 0x1F54B, 0x1F54E },
                   { 0x1F550, 0x1F567 }, { 0x1F57A, 0x1F57A }, { 0x1F595, 0x1F596 }, { 0x1F5A4, 0x1F5A4 },
                   { 0x1F5FB, 0x1F64F }, { 0x1F680, 0x1F6C5 }, { 0x1F6CC, 0x1F6CC }, { 0x1F6D0, 0x1F6D2 },
                   { 0x1F6D5, 0x1F6D7 }, { 0x1F6DC, 0x1F6DF }, { 0x1F6EB, 0x1F6EC }, { 0x1F6F4, 0x1F6FC },
                   { 0x1F7E0, 0x1F7EB }, { 0x1F7F0, 0x1F7F0 }, { 0x1F90C, 0x1F93A }, { 0x1F93C, 0x1F945 },
                   { 0x1F947, 0x1F9FF }, { 0x1FA70, 0x1FAFF }, { 0x20000, 0x2FFFD }, { 0x30000, 0x3FFFD } })) {
        return 2;
    }
    return 1;
}

std::vector<std::string>
StringHelpers::graphemes(const std::string& str)
{
    std::vector<std::string> result;
    std::size_t position = 0;
    char32_t previous = 0;
    int regionalIndicators = 0;
    while (position < str.size()) {
        const std::size_t start = position;
        const char32_t codePoint = decodeUtf8(str, position);
        const bool extendsPrevious =
            !result.empty() && (previous == ZERO_WIDTH_JOINER || codePoint == ZERO_WIDTH_JOINER ||
                                (codePointWidth(codePoint) == 0 && codePoint >= 0x20) ||
                                (isRegionalIndicator(codePoint) && regionalIndicators == 1));
        if (extendsPrevious) {
            result.back() += str.substr(start, position - start);
        } else {
            result.push_back(str.substr(start, position - start));
            regionalIndicators = 0;
        }
        if (isRegionalIndicator(codePoint)) {
            regionalIndicators++;
        }
        previous = codePoint;
    }
    return result;
}

int
StringHelpers::graphemeWidth(const std::string& grapheme)
{
    std::size_t position = 0;
    if (grapheme.empty()) {
        return 0;
    }
    const char32_t first = decodeUtf8(grapheme, position);
    int width = codePointWidth(first);
    bool joined = false;
    int regionalIndicators = isRegionalIndicator(first) ? 1 : 0;
    while (position < grapheme.size()) {
        const char32_t codePoint = decodeUtf8(grapheme, position);
        if (codePoint == EMOJI_PRESENTATION || (codePoint >= 0x1F3FB && codePoint <= 0x1F3FF)) {
            joined = true; // emoji presentation or skin tone: shown as a (wide) emoji
        } else if (codePoint == ZERO_WIDTH_JOINER) {
            joined = true;
        } else if (isRegionalIndicator(codePoint)) {
            regionalIndicators++;
        }
    }
    if (regionalIndicators == 2 || (joined && width == 1)) {
        return 2;
    }
    return width;
}

std::size_t
StringHelpers::displayWidth(const std::string& str)
{
    std::size_t width = 0;
    for (const std::string& grapheme : graphemes(stripBashCodes(str))) {
        width += graphemeWidth(grapheme);
    }
    return width;
}

bool
StringHelpers::containsWord(const std::string& str, const std::string& word)
{
    std::istringstream iss(str);
    std::vector<std::string> tokens{ std::istream_iterator<std::string>{ iss }, std::istream_iterator<std::string>{} };
    auto it = std::find(tokens.begin(), tokens.end(), word);
    return it != tokens.end();
}

bool
StringHelpers::isBeginningOfWord(const std::string& str, const std::string& word)
{
    return str.find(word) == 0;
}

bool
StringHelpers::isBeginningOfAnyWords(const std::string& sentence, const std::string& wordToSearch)
{
    std::vector<std::string> words = split(sentence, ' ');
    return std::ranges::any_of(words, [&wordToSearch](const std::string& completeWord) {
        return isBeginningOfWord(completeWord, wordToSearch);
    });
}

bool
StringHelpers::containsString(const std::string& str, const std::string& word)
{
    return str.find(word) != std::string::npos;
}

std::string
StringHelpers::toLower(const std::string& str)
{
    std::string lowerStr;
    lowerStr.resize(str.size());
    std::transform(str.begin(), str.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

std::string
StringHelpers::toUpper(const std::string& str)
{
    std::string upperStr;
    upperStr.resize(str.size());
    std::transform(str.begin(), str.end(), upperStr.begin(), ::toupper);
    return upperStr;
}

std::string
StringHelpers::filterAlnumAndSpace(const std::string& str)
{
    std::string result = str;
    result.erase(std::remove_if(result.begin(),
                                result.end(),
                                [](unsigned char c) { return !std::isalnum(c) && !std::isspace(c); }),
                 result.end());
    return result;
}

std::vector<std::string>
StringHelpers::split(const std::string& basicString, char i)
{
    std::vector<std::string> result;
    std::stringstream ss(basicString);
    std::string item;
    while (std::getline(ss, item, i)) {
        result.push_back(item);
    }
    return result;
}

bool
StringHelpers::isAlnum(const std::string& str)
{
    return std::all_of(str.begin(), str.end(), ::isalnum);
}

std::string
StringHelpers::escapeChar(const std::string& str, char charToReplace)
{
    std::string escaped;
    for (char ch : str) {
        if (ch == charToReplace) {
            escaped += "\\";
            escaped += charToReplace;
        } else {
            escaped += ch;
        }
    }
    return escaped;
}

std::string
StringHelpers::vectorToString(std::vector<std::string> arguments)
{
    std::string value;
    for (int i = 0; i < arguments.size(); i++) {
        if (i == 0) {
            value += arguments.at(i);
            continue;
        }
        value += " " + arguments.at(i);
    }
    return value;
}
