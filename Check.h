#pragma once
#ifndef CHECK_H
#define CHECK_H

#include <string>

class Check { //для безопасного ввода данных
public:
    static bool isInteger(const std::string& s); //является ли строка целым числом
    static int readInt(const std::string& msg); //целое ли число с клавиатуры
    static int readIntRange(const std::string& msg, int minValue, int maxValue); //число в заданном диапазоне
    static std::string readString(const std::string& msg); //непустая строка
};

#endif