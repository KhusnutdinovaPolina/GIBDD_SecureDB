#pragma once
#include <string>
#include <cstdint>

// Роли пользователей
enum class Role : uint8_t {
    ADMIN = 0,
    MRTO = 1,   // Инспектор МРЭО (регистрация, права)
    DPS = 2     // Инспектор ДПС (штрафы)
};

// Структура записи (поля, типы, ключ поиска)
// Фиксированный размер — обязательное условие для бинарного файла
struct CarRecord {
    char fio[64];          // Ф.И.О. владельца
    char brand[32];        // Марка машины
    char plate[16];        // № машины (ключ поиска)
    char issueDate[11];    // Дата выпуска (ГГГГ-ММ-ДД)
    char lastTechDate[11]; // Дата последнего техосмотра

    CarRecord() {
        fio[0] = brand[0] = plate[0] = issueDate[0] = lastTechDate[0] = '\0';
    }
};

// Файл учётных данных ( пароль не хранится в открытом виде)
struct UserRecord {
    char login[32];
    char salt[33];       // 32 символа соли
    char hash[65];       // SHA-256 hex
    uint8_t role;        // Role

    UserRecord() {
        login[0] = salt[0] = hash[0] = '\0';
        role = 0;
    }
};

// Пути фиксированы (пользователь не может изменить путь)
constexpr const char* DATA_DIR = "data";
constexpr const char* DB_FILE = "data/gibdd.bin";
constexpr const char* DB_TEMP = "data/gibdd.tmp";
constexpr const char* REPORT_FILE = "data/report.bin";
constexpr const char* USERS_FILE = "data/users.dat";
constexpr const char* FINES_FILE = "data/fines.log";