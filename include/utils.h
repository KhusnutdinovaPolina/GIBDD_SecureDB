#pragma once
#include <string>
#include "models.h"

// Цвета ANSI
namespace Color {
    const std::string RESET  = "\033[0m";
    const std::string RED    = "\033[31m";
    const std::string GREEN  = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string CYAN   = "\033[36m";
    const std::string BOLD   = "\033[1m";
}

void ensureDataDir();
std::string inputString(const std::string& prompt, size_t maxLen);
int inputInt(const std::string& prompt, int minVal, int maxVal);
std::string inputDate(const std::string& prompt);
std::string inputPlate(const std::string& prompt);
bool isValidDate(const std::string& date);
long daysBetween(const std::string& d1, const std::string& d2);
std::string today();
void clearScreen();
void pause();