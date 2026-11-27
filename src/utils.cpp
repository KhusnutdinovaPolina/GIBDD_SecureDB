#include "../include/utils.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <filesystem>
#include <algorithm>
#include <cctype>

// Создание рабочего каталога
void ensureDataDir() {
    std::error_code ec;
    std::filesystem::create_directories(DATA_DIR, ec);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

// Ввод строки с проверкой длины (проверка введённых значений)
std::string inputString(const std::string& prompt, size_t maxLen) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        s.erase(0, s.find_first_not_of(" \t"));
        s.erase(s.find_last_not_of(" \t") + 1);
        if (s.empty()) {
            std::cout << Color::RED << "  [ОШИБКА] Поле не может быть пустым.\n" << Color::RESET;
            continue;
        }
        if (s.size() > maxLen) {
            std::cout << Color::RED << "  [ОШИБКА] Слишком длинная строка (макс " << maxLen << ").\n" << Color::RESET;
            continue;
        }
        return s;
    }
}

// Ввод целого числа с проверкой диапазона (без аварийного завершения)
int inputInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        try {
            size_t pos;
            int v = std::stoi(line, &pos);
            if (pos != line.size()) throw std::invalid_argument("trailing");
            if (v < minVal || v > maxVal) {
                std::cout << Color::RED << "  [ОШИБКА] Число должно быть от " << minVal << " до " << maxVal << ".\n" << Color::RESET;
                continue;
            }
            return v;
        } catch (...) {
            std::cout << Color::RED << "  [ОШИБКА] Некорректный ввод. Введите число.\n" << Color::RESET;
        }
    }
}

// Проверка даты (проверка каждой записи по правилам варианта)
bool isValidDate(const std::string& date) {
    if (date.size() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;
    for (int i : {0,1,2,3,5,6,8,9})
        if (!isdigit(date[i])) return false;
    int y = std::stoi(date.substr(0,4));
    int m = std::stoi(date.substr(5,2));
    int d = std::stoi(date.substr(8,2));
    // Было: if (y < 1900 || y > 2100) return false;
    int currentYear = std::stoi(today().substr(0, 4)); // Берем текущий год из функции today()
    if (y < 1900 || y > currentYear) return false;
    if (m < 1 || m > 12) return false;
    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (y%4==0 && y%100!=0) || (y%400==0);
    if (leap) daysInMonth[1] = 29;
    if (d < 1 || d > daysInMonth[m-1]) return false;
    return true;
}

std::string inputDate(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);
        if (isValidDate(s)) return s;
        std::cout << Color::RED << "  [ОШИБКА] Некорректная дата. Формат: ГГГГ-ММ-ДД.\n" << Color::RESET;
    }
}

// Проверка формата номера машины (ключ поиска)
std::string inputPlate(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);
        bool ok = s.size() >= 8 && s.size() <= 9;
        if (ok) {
            if (!isalpha((unsigned char)s[0])) ok = false;
            for (int i = 1; i <= 3 && ok; ++i) if (!isdigit((unsigned char)s[i])) ok = false;
            if (ok) {
                if (!isalpha((unsigned char)s[4]) || !isalpha((unsigned char)s[5])) ok = false;
            }
            for (size_t i = 6; i < s.size() && ok; ++i)
                if (!isdigit((unsigned char)s[i])) ok = false;
        }
        if (ok) {
            for (auto& c : s) c = toupper((unsigned char)c);
            return s;
        }
        std::cout << Color::RED << "  [ОШИБКА] Некорректный номер. Пример: А123ВС77\n" << Color::RESET;
    }
}

// Разница дат в днях (для прикладной обработки)
long daysBetween(const std::string& d1, const std::string& d2) {
    std::tm t1{}, t2{};
    std::istringstream ss1(d1), ss2(d2);
    ss1 >> std::get_time(&t1, "%Y-%m-%d");
    ss2 >> std::get_time(&t2, "%Y-%m-%d");
    std::time_t time1 = std::mktime(&t1);
    std::time_t time2 = std::mktime(&t2);
    return static_cast<long>(std::difftime(time1, time2) / (60*60*24));
}

std::string today() {
    std::time_t t = std::time(nullptr);
    std::tm* tm = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d");
    return oss.str();
}