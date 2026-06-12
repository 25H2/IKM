#pragma once
#ifndef COMMAND_GENERATOR_H
#define COMMAND_GENERATOR_H

#include <iostream>
#include <string>

class CommandGenerator { //класс преобразует постфиксное выражение в команды абстрактной вычислительной машины
private:
    int tempCount; //номер временной переменной T1, T2 и т.д.
    bool isLetter(char c) const; //проверка, является ли символ буквой
    bool isOperation(char c) const; //проверка, является ли символ операцией
    bool isTemp(const std::string& s) const; //проверка, является ли строка временной переменной Tn
    int countOperations(const std::string& s) const; //считает количество операций в выражении
    void checkExpression(const std::string& s) const; //проверка корректности постфиксного выражения
    std::string getCommand(char c) const; //возвращает команду машины для операции
    std::string getTempName(); //создает имя новой временной переменной
public:
    CommandGenerator(); //конструктор задает начальный номер временной переменной
    void generate(const std::string& s, std::ostream& out); //главная функция класса - генерирует команды для постфиксного выражения
};

#endif