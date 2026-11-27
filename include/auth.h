#pragma once
#include <string>
#include "models.h"

// проверка учётных данных через хеш-функцию
void initUsersIfNeeded();
bool authenticate(const std::string& login, const std::string& password, UserRecord& outUser);
bool addUser(const std::string& login, const std::string& password, Role role);
void listUsers();
std::string sha256(const std::string& input);