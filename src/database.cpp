#include "../include/database.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <filesystem>
#include "../include/utils.h"

bool ensureDbExists() {
    std::ifstream check(DB_FILE, std::ios::binary);
    if (check.good()) return true;
    check.close();
    std::ofstream create(DB_FILE, std::ios::binary);
    return create.good();
}

bool addRecord(const CarRecord& rec) {
    std::ofstream out(DB_FILE, std::ios::binary | std::ios::app);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(&rec), sizeof(rec));
    return out.good();
}

// чтение и отображение
bool readAll(std::vector<CarRecord>& out) {
    out.clear();
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    CarRecord r;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        out.push_back(r);
    }
    if (!in.eof() && in.fail()) return false;
    return true;
}

long recordCount() {
    std::ifstream in(DB_FILE, std::ios::binary | std::ios::ate);
    if (!in) return -1;
    std::streamsize size = in.tellg();
    if (size < 0 || size % sizeof(CarRecord) != 0) return -1;
    return size / sizeof(CarRecord);
}

bool getRecordByIndex(long index, CarRecord& out) {
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    in.seekg(index * sizeof(CarRecord));
    in.read(reinterpret_cast<char*>(&out), sizeof(out));
    return in.good();
}

// поиск по ключу без вспомогательного массива
long findRecordIndexByPlate(const std::string& plate) {
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return -1;
    CarRecord r;
    long idx = 0;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (plate == r.plate) return idx;
        ++idx;
    }
    return -1;
}

// удаление через временный файл
// Все записи, кроме удаляемой, записываются во временный файл,
// затем временный файл атомарно заменяет исходный
bool deleteRecordByIndex(long index) {
    long count = recordCount();
    if (count <= 0 || index < 0 || index >= count) return false;

    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    std::ofstream tmp(DB_TEMP, std::ios::binary | std::ios::trunc);
    if (!tmp) return false;

    CarRecord r;
    long idx = 0;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (idx != index) {
            tmp.write(reinterpret_cast<const char*>(&r), sizeof(r));
            if (!tmp) return false;
        }
        ++idx;
    }
    in.close();
    tmp.close();

    std::error_code ec;
    std::filesystem::rename(DB_TEMP, DB_FILE, ec);
    return !ec;
}

// изменение поля на месте
bool updateOwnerByPlate(const std::string& plate, const std::string& newFio) {
    long idx = findRecordIndexByPlate(plate);
    if (idx < 0) return false;
    std::fstream file(DB_FILE, std::ios::binary | std::ios::in | std::ios::out);
    if (!file) return false;
    CarRecord r;
    file.seekg(idx * sizeof(CarRecord));
    file.read(reinterpret_cast<char*>(&r), sizeof(r));
    if (!file) return false;
    std::memset(r.fio, 0, sizeof(r.fio));
    std::strncpy(r.fio, newFio.c_str(), sizeof(r.fio) - 1);
    file.seekp(idx * sizeof(CarRecord));
    file.write(reinterpret_cast<const char*>(&r), sizeof(r));
    return file.good();
}

// прикладная обработка — удаление записей с просроченным ТО (> 3 лет).
// Использует временный файл , исходный файл заменяется после успешной записи.
int deleteExpiredTech() {
    long count = recordCount();
    if (count <= 0) return 0;
    std::string now = today();

    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return 0;
    std::ofstream tmp(DB_TEMP, std::ios::binary | std::ios::trunc);
    if (!tmp) return 0;

    int deleted = 0;
    CarRecord r;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        long days = daysBetween(now, r.lastTechDate);
        if (days > 3 * 365) {
            ++deleted;
        } else {
            tmp.write(reinterpret_cast<const char*>(&r), sizeof(r));
            if (!tmp) return 0;
        }
    }
    in.close();
    tmp.close();

    std::error_code ec;
    std::filesystem::rename(DB_TEMP, DB_FILE, ec);
    return ec ? 0 : deleted;
}