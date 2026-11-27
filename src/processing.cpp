#include "../include/processing.h"
#include "../include/database.h"
#include "../include/utils.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <filesystem>

bool searchByBrand(const std::string& brand, std::vector<CarRecord>& found) {
    found.clear();
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    CarRecord r;
    std::string target = brand;
    std::transform(target.begin(), target.end(), target.begin(), ::tolower);
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        std::string b = r.brand;
        std::transform(b.begin(), b.end(), b.begin(), ::tolower);
        if (b == target) found.push_back(r);
    }
    return true;
}

//  сортировка записей в файле (без вспомогательного массива)
bool sortFileByField(int field, bool ascending) {
    long count = recordCount();
    if (count <= 1) return true;
    std::fstream file(DB_FILE, std::ios::binary | std::ios::in | std::ios::out);
    if (!file) return false;

    for (long i = 0; i < count - 1; ++i) {
        for (long j = 0; j < count - i - 1; ++j) {
            CarRecord a, b;
            file.seekg(j * sizeof(CarRecord));
            file.read(reinterpret_cast<char*>(&a), sizeof(a));
            file.seekg((j+1) * sizeof(CarRecord));
            file.read(reinterpret_cast<char*>(&b), sizeof(b));
            if (!file) return false;

            auto getKey = [field](const CarRecord& r) -> std::string {
                switch (field) {
                    case 0: return r.fio;
                    case 1: return r.brand;
                    case 2: return r.plate;
                    case 3: return r.issueDate;
                    case 4: return r.lastTechDate;
                    default: return "";
                }
            };
            std::string ka = getKey(a), kb = getKey(b);
            bool needSwap = ascending ? (ka > kb) : (ka < kb);
            if (needSwap) {
                file.seekp(j * sizeof(CarRecord));
                file.write(reinterpret_cast<const char*>(&b), sizeof(b));
                file.seekp((j+1) * sizeof(CarRecord));
                file.write(reinterpret_cast<const char*>(&a), sizeof(a));
                if (!file) return false;
            }
        }
    }
    return true;
}

//  формирование второго файла (ФИО + дата ТО)
bool createReportFile() {
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    std::ofstream out(REPORT_FILE, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    CarRecord r;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        struct ReportRec {
            char fio[64];
            char techDate[11];
        } rep;
        std::memset(&rep, 0, sizeof(rep));
        std::strncpy(rep.fio, r.fio, sizeof(rep.fio) - 1);
        std::strncpy(rep.techDate, r.lastTechDate, sizeof(rep.techDate) - 1);
        out.write(reinterpret_cast<const char*>(&rep), sizeof(rep));
    }
    return out.good();
}

bool readReport(std::vector<std::pair<std::string,std::string>>& out) {
    out.clear();
    std::ifstream in(REPORT_FILE, std::ios::binary);
    if (!in) return false;
    struct ReportRec {
        char fio[64];
        char techDate[11];
    } rep;
    while (in.read(reinterpret_cast<char*>(&rep), sizeof(rep))) {
        out.emplace_back(rep.fio, rep.techDate);
    }
    return true;
}

//  прикладная операция (штраф) — запись в текстовый журнал
bool writeFine(const std::string& plate, double amount, const std::string& reason) {
    std::ofstream out(FINES_FILE, std::ios::app);
    if (!out) return false;
    out << today() << " | " << plate << " | " << amount << " руб. | " << reason << "\n";
    return out.good();
}

// фильтрация по условию (ТО старше N лет)
bool filterByTechAge(int years, std::vector<CarRecord>& out) {
    out.clear();
    std::ifstream in(DB_FILE, std::ios::binary);
    if (!in) return false;
    std::string now = today();
    CarRecord r;
    while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        long days = daysBetween(now, r.lastTechDate);
        if (days > years * 365) out.push_back(r);
    }
    return true;
}