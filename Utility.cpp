#include "Utility.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

namespace Utility {

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void initializeConsole() {
#ifdef _WIN32
    std::system("color 0F");
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void setColor(ConsoleColor color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole == INVALID_HANDLE_VALUE) {
        return;
    }
    WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    switch (color) {
        case ConsoleColor::Default:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
            break;
        case ConsoleColor::BrightWhite:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Cyan:
            attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Green:
            attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Yellow:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Red:
            attr = FOREGROUND_RED | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Magenta:
            attr = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::Gray:
            attr = FOREGROUND_INTENSITY;
            break;
        case ConsoleColor::DarkCyan:
            attr = FOREGROUND_GREEN | FOREGROUND_BLUE;
            break;
        case ConsoleColor::DarkGreen:
            attr = FOREGROUND_GREEN;
            break;
        case ConsoleColor::DarkYellow:
            attr = FOREGROUND_RED | FOREGROUND_GREEN;
            break;
        case ConsoleColor::DarkRed:
            attr = FOREGROUND_RED;
            break;
    }
    SetConsoleTextAttribute(hConsole, attr);
#else
    switch (color) {
        case ConsoleColor::Default:     std::cout << "\033[0m"; break;
        case ConsoleColor::BrightWhite: std::cout << "\033[1;37m"; break;
        case ConsoleColor::Cyan:        std::cout << "\033[1;36m"; break;
        case ConsoleColor::Green:       std::cout << "\033[1;32m"; break;
        case ConsoleColor::Yellow:      std::cout << "\033[1;33m"; break;
        case ConsoleColor::Red:         std::cout << "\033[1;31m"; break;
        case ConsoleColor::Magenta:     std::cout << "\033[1;35m"; break;
        case ConsoleColor::Gray:        std::cout << "\033[90m"; break;
        case ConsoleColor::DarkCyan:    std::cout << "\033[36m"; break;
        case ConsoleColor::DarkGreen:   std::cout << "\033[32m"; break;
        case ConsoleColor::DarkYellow:  std::cout << "\033[33m"; break;
        case ConsoleColor::DarkRed:     std::cout << "\033[31m"; break;
    }
#endif
}

void resetColor() {
    setColor(ConsoleColor::Default);
}

int getConsoleWidth() {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole != INVALID_HANDLE_VALUE) {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
            int width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
            if (width > 20) {
                return width;
            }
        }
    }
#endif
    return 80;
}

int getLeftMargin(int contentWidth) {
    int consoleWidth = getConsoleWidth();
    int margin = (consoleWidth - contentWidth) / 2;
    return margin > 0 ? margin : 0;
}

void printSpaces(int count) {
    for (int i = 0; i < count; ++i) {
        std::cout << ' ';
    }
}

void printMargin(int contentWidth) {
    printSpaces(getLeftMargin(contentWidth));
}

void printSuccess(const String& message) {
    printMargin(62);
    setColor(ConsoleColor::Green);
    std::cout << "[SUCCESS] " << message << "\n";
    resetColor();
}

void printError(const String& message) {
    printMargin(62);
    setColor(ConsoleColor::Red);
    std::cout << "[ERROR] " << message << "\n";
    resetColor();
}

void printWarning(const String& message) {
    printMargin(62);
    setColor(ConsoleColor::Yellow);
    std::cout << "[WARNING] " << message << "\n";
    resetColor();
}

void printInfo(const String& message) {
    printMargin(62);
    setColor(ConsoleColor::Cyan);
    std::cout << "[INFO] " << message << "\n";
    resetColor();
}

void pauseForEnter() {
    std::cout << "\n";
    printMargin(62);
    setColor(ConsoleColor::Gray);
    std::cout << "Press Enter to continue...";
    resetColor();
    char character;
    while (std::cin.get(character)) {
        if (character == '\n') {
            return;
        }
    }
    throw InputClosed();
}

String readLine(const String& promptText) {
    printMargin(62);
    setColor(ConsoleColor::Yellow);
    std::cout << promptText;
    setColor(ConsoleColor::BrightWhite);
    String enteredLine;
    char character;
    bool sawAnyCharacter = false;
    while (std::cin.get(character)) {
        sawAnyCharacter = true;
        if (character == '\n') {
            break;
        }
        if (character != '\r') {
            enteredLine += character;
        }
    }
    resetColor();
    if (!sawAnyCharacter) {
        throw InputClosed();
    }
    enteredLine = enteredLine.trimmed();
    String cleanedLine;
    for (int index = 0; index < enteredLine.length(); ++index) {
        cleanedLine += enteredLine.charAt(index) == '|' ? ' ' : enteredLine.charAt(index);
    }
    return cleanedLine;
}

String readNonEmptyLine(const String& promptText) {
    while (true) {
        String enteredLine = readLine(promptText);
        if (!enteredLine.isEmpty()) {
            return enteredLine;
        }
        printError("This field cannot be empty.");
    }
}

int readIntInRange(const String& promptText, int minimumValue, int maximumValue) {
    while (true) {
        String enteredText = readLine(promptText);
        int enteredNumber = 0;
        if (enteredText.length() <= 9 && parseInteger(enteredText, enteredNumber) && enteredNumber >= minimumValue &&
            enteredNumber <= maximumValue) {
            return enteredNumber;
        }
        printError("Please enter a number between " + String::fromInteger(minimumValue) + " and " +
                   String::fromInteger(maximumValue) + ".");
    }
}

double readPositiveAmount(const String& promptText) {
    while (true) {
        String enteredText = readLine(promptText);
        double enteredAmount = 0;
        if (parseDecimal(enteredText, enteredAmount) && enteredAmount > 0 && enteredAmount <= 1000000000.0) {
            return roundToTwoDecimals(enteredAmount);
        }
        printError("Please enter a valid positive amount.");
    }
}

String readDigits(const String& promptText, int requiredLength) {
    while (true) {
        String enteredText = readLine(promptText);
        if (enteredText.isDigitsOnly() && enteredText.length() == requiredLength) {
            return enteredText;
        }
        printError("Please enter exactly " + String::fromInteger(requiredLength) + " digits.");
    }
}

bool readYesNo(const String& promptText) {
    while (true) {
        String answer = readLine(promptText + " (y/n): ").toLowerCase();
        if (answer == "y" || answer == "yes") {
            return true;
        }
        if (answer == "n" || answer == "no") {
            return false;
        }
        printError("Please answer y or n.");
    }
}

long long currentTimestamp() {
    return static_cast<long long>(std::time(nullptr));
}

String formatTimestamp(long long timestamp) {
    std::time_t timeValue = static_cast<std::time_t>(timestamp);
    std::tm localTime = *std::localtime(&timeValue);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);
    return String(buffer);
}

int dateKeyFromTimestamp(long long timestamp) {
    std::time_t timeValue = static_cast<std::time_t>(timestamp);
    std::tm localTime = *std::localtime(&timeValue);
    return (localTime.tm_year + 1900) * 10000 + (localTime.tm_mon + 1) * 100 + localTime.tm_mday;
}

bool parseLongInteger(const String& text, long long& parsedValue) {
    int startIndex = (text.length() > 0 && text.charAt(0) == '-') ? 1 : 0;
    if (text.length() - startIndex < 1 || text.length() - startIndex > 18) {
        return false;
    }
    long long result = 0;
    for (int index = startIndex; index < text.length(); ++index) {
        if (text.charAt(index) < '0' || text.charAt(index) > '9') {
            return false;
        }
        result = result * 10 + (text.charAt(index) - '0');
    }
    parsedValue = startIndex == 1 ? -result : result;
    return true;
}

bool parseInteger(const String& text, int& parsedValue) {
    long long longValue = 0;
    if (!parseLongInteger(text, longValue) || longValue > 2147483647LL || longValue < -2147483647LL) {
        return false;
    }
    parsedValue = static_cast<int>(longValue);
    return true;
}

bool parseDecimal(const String& text, double& parsedValue) {
    int startIndex = (text.length() > 0 && text.charAt(0) == '-') ? 1 : 0;
    long long mantissa = 0;
    int digitCount = 0;
    int fractionDigitCount = 0;
    bool seenDecimalPoint = false;
    for (int index = startIndex; index < text.length(); ++index) {
        char character = text.charAt(index);
        if (character == '.' && !seenDecimalPoint) {
            seenDecimalPoint = true;
        } else if (character >= '0' && character <= '9') {
            if (++digitCount > 17) {
                return false;
            }
            mantissa = mantissa * 10 + (character - '0');
            if (seenDecimalPoint) {
                ++fractionDigitCount;
            }
        } else {
            return false;
        }
    }
    if (digitCount == 0) {
        return false;
    }
    double result = static_cast<double>(mantissa);
    for (int step = 0; step < fractionDigitCount; ++step) {
        result /= 10.0;
    }
    parsedValue = startIndex == 1 ? -result : result;
    return true;
}

String formatMoney(double amount) {
    long long totalPaisa = std::llround(amount * 100.0);
    bool isNegative = totalPaisa < 0;
    if (isNegative) {
        totalPaisa = -totalPaisa;
    }
    long long wholePart = totalPaisa / 100;
    long long fractionPart = totalPaisa % 100;
    String text = isNegative ? String("-") : String("");
    text += String::fromInteger(wholePart);
    text += ".";
    text += fractionPart < 10 ? String("0") : String("");
    text += String::fromInteger(fractionPart);
    return text;
}

double roundToTwoDecimals(double amount) {
    return std::round(amount * 100.0) / 100.0;
}

double maximumOf(double firstValue, double secondValue) {
    return firstValue > secondValue ? firstValue : secondValue;
}

String hashSecret(const String& plainText) {
    String saltedText = plainText + "bank-system-salt";
    unsigned long long hashValue = 1469598103934665603ULL;
    for (int index = 0; index < saltedText.length(); ++index) {
        hashValue ^= static_cast<unsigned char>(saltedText.charAt(index));
        hashValue *= 1099511628211ULL;
    }
    return String::fromUnsigned(hashValue);
}

DynamicArray<String> splitString(const String& text, char delimiter) {
    DynamicArray<String> fields;
    String currentField;
    for (int index = 0; index < text.length(); ++index) {
        if (text.charAt(index) == delimiter) {
            fields.add(currentField);
            currentField = "";
        } else {
            currentField += text.charAt(index);
        }
    }
    fields.add(currentField);
    return fields;
}

String padRight(const String& text, int width) {
    String paddedText = text;
    while (paddedText.length() < width) {
        paddedText += ' ';
    }
    return paddedText;
}

String padLeft(const String& text, int width) {
    String paddedText;
    for (int count = text.length(); count < width; ++count) {
        paddedText += ' ';
    }
    paddedText += text;
    return paddedText;
}

void printHeader(const String& title) {
    int margin = getLeftMargin(62);
    std::cout << "\n";
    printSpaces(margin);
    setColor(ConsoleColor::Cyan);
    std::cout << "==============================================================\n";

    printSpaces(margin);
    setColor(ConsoleColor::BrightWhite);
    int titleLen = title.length();
    int padLeft = (62 - titleLen) / 2;
    if (padLeft < 0) padLeft = 0;
    int padRight = 62 - titleLen - padLeft;
    if (padRight < 0) padRight = 0;
    for (int i = 0; i < padLeft; ++i) std::cout << ' ';
    std::cout << title;
    for (int i = 0; i < padRight; ++i) std::cout << ' ';
    std::cout << "\n";

    printSpaces(margin);
    setColor(ConsoleColor::Cyan);
    std::cout << "==============================================================\n";
    resetColor();
}

void printSeparator() {
    int margin = getLeftMargin(62);
    printSpaces(margin);
    setColor(ConsoleColor::Cyan);
    std::cout << "--------------------------------------------------------------\n";
    resetColor();
}

}
