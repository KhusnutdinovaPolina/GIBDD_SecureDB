#pragma once
#include "models.h"
#include <string>
#include <vector>

bool ensureDbExists();
bool addRecord(const CarRecord& rec);
bool readAll(std::vector<CarRecord>& out);
long findRecordIndexByPlate(const std::string& plate);
bool deleteRecordByIndex(long index);
bool updateOwnerByPlate(const std::string& plate, const std::string& newFio);
int deleteExpiredTech();
bool getRecordByIndex(long index, CarRecord& out);
long recordCount();