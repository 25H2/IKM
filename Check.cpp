#include <iostream>
#include <string>
#include <cctype>
#include "Check.h"

bool Check::isInteger(const std::string& s) { //является ли строка целым числом
    if (s.empty()) {
        return false;
    }
    if (s.size() == 1 && s[0] == '-') {
        return false;
    }
    for (int i = 0; i < static_cast<int>(s.size()); i++) {
        if (!std::isdigit(static_cast<unsigned char>(s[i])) && !(i == 0 && s[i] == '-')) {
            return false;
        }
    }
    return true;
}

int Check::readInt(const std::string& msg) { //целое число. если не число - ввод повторяется
    while (true) {
        std::string s;
        std::cout << msg;
        std::getline(std::cin, s);
        if (isInteger(s)) {
            return std::stoi(s);
        }
        std::cout << "Ошибка! Введите целое число\n";
    }
}

int Check::readIntRange(const std::string& msg, int minValue, int maxValue) { //число в диапазоне от minValue до maxValue
    while (true) {
        int x = readInt(msg);
        if (x >= minValue && x <= maxValue) {
            return x;
        }
        std::cout << "Ошибка! Введите число от " << minValue << " до " << maxValue << "\n";
    }
}

std::string Check::readString(const std::string& msg) { //непустая строка
    while (true) {
        std::string s;
        std::cout << msg;
        std::getline(std::cin, s);
        if (!s.empty()) {
            return s;
        }
        std::cout << "Ошибка! Строка не должна быть пустой\n";
    }
}