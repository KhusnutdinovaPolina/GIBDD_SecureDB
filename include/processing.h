#pragma once
#include "models.h"
#include <string>
#include <vector>

// поиск по ключу без вспомогательного массива (результат — для отображения)
bool searchByBrand(const std::string& brand, std::vector<CarRecord>& found);
// сортировка в файле (обмен записей через seekp)
bool sortFileByField(int field, bool ascending);
// формирование второго файла
bool createReportFile();
bool readReport(std::vector<std::pair<std::string,std::string>>& out);
// прикладная операция — штраф
bool writeFine(const std::string& plate, double amount, const std::string& reason);
// фильтрация
bool filterByTechAge(int years, std::vector<CarRecord>& out);