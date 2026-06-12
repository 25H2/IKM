#include <iostream>
#include <string>
#include <cctype>
#include "CommandGenerator.h"
#include "StringStack.h"
#include "AppException.h"

CommandGenerator::CommandGenerator() { //конструктор класса
    tempCount = 1; //временные переменные начинаются с T1
}
bool CommandGenerator::isLetter(char c) const { //проверяет, является ли символ буквой
    return std::isalpha(static_cast<unsigned char>(c)); //операнды в задании являются однобуквенными
}
bool CommandGenerator::isOperation(char c) const { //является ли символ одной из допустимых операций
    return c == '+' || c == '-' || c == '*' || c == '/';
}
bool CommandGenerator::isTemp(const std::string& s) const { //проверяет, является ли строка временной переменной; Временные переменные имеют вид T1, T2, T3 и т.д.
    if (s.size() < 2) {
        return false;
    }
    if (s[0] != 'T') {
        return false;
    }
    for (int i = 1; i < static_cast<int>(s.size()); i++) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}
int CommandGenerator::countOperations(const std::string& s) const { //считает количество операций в выражении, чтобы понять, какая операция последняя
    int count = 0;
    for (int i = 0; i < static_cast<int>(s.size()); i++) {
        if (isOperation(s[i])) {
            count++;
        }
    }
    return count;
}
void CommandGenerator::checkExpression(const std::string& s) const { //проверка корректности постфиксного выражения
    if (s.empty()) {
        throw AppException("Пустое выражение");
    }
    int balance = 0; //balance показывает, сколько операндов сейчас как будто находится в стеке
    int operationCount = 0;
    bool hasSymbol = false;
    for (int i = 0; i < static_cast<int>(s.size()); i++) {
        char c = s[i];
        if (c == ' ') {
            continue;
        }
        hasSymbol = true;
        if (isLetter(c)) {
            balance++;
        }
        else if (isOperation(c)) {
            operationCount++;
            if (balance < 2) {
                std::string text = "Недостаточно операндов для операции ";
                text += c;
                throw AppException(text);
            }
            balance--; //для одной операции нужны два операнда; а после операции получается один результат
        }
        else {
            std::string text = "Недопустимый символ: ";
            text += c;
            throw AppException(text);
        }
    }
    if (!hasSymbol) {
        throw AppException("Пустое выражение");
    }
    if (operationCount == 0) {
        throw AppException("В выражении нет операций");
    }
    if (balance != 1) {
        throw AppException("После разбора выражения остались лишние операнды");
    }
}
std::string CommandGenerator::getCommand(char c) const { //возвращает команду машины для операции
    if (c == '+') {
        return "AD";
    }
    if (c == '-') {
        return "SB";
    }
    if (c == '*') {
        return "ML";
    }
    if (c == '/') {
        return "DV";
    }
    throw AppException("Неизвестная операция");
}
std::string CommandGenerator::getTempName() { //создает имя новой временной переменной
    std::string name = "T" + std::to_string(tempCount); //например: T1, T2, T3
    tempCount++;
    return name;
}
void CommandGenerator::generate(const std::string& s, std::ostream& out) { //главная функция генерации команд, она идет по выражению слева направо и использует собственный стек
    checkExpression(s);
    tempCount = 1;
    StringStack stack;
    int allOperations = countOperations(s);
    int doneOperations = 0;
    int commandNumber = 1;
    out << "Сгенерированные команды:\n";
    for (int i = 0; i < static_cast<int>(s.size()); i++) {
        char c = s[i];
        if (c == ' ') {
            continue;
        }
        if (isLetter(c)) {
            std::string data = "";
            data += c;
            stack.push(data);
        }
        else if (isOperation(c)) { //сначала достаю правый операнд, потом левый, это важно для операций вычитания и деления
            std::string right = stack.pop();
            std::string left = stack.pop();
            doneOperations++;
            out << commandNumber << ". LD " << left << "\n";
            commandNumber++;
            out << commandNumber << ". " << getCommand(c) << " " << right << "\n";
            commandNumber++;
            if (doneOperations != allOperations) { //Если операция не последняя, результат сохраняется во временную переменную, а если последняя, результат остается в регистре
                std::string temp;
                if (isTemp(left)) { //если один из операндов уже временный, можно сохранить результат туда же
                    temp = left;
                }
                else if (isTemp(right)) {
                    temp = right;
                }
                else {
                    temp = getTempName();
                }
                out << commandNumber << ". ST " << temp << "\n";
                commandNumber++;
                stack.push(temp);
            }
        }
    }
    out << "Результат остается в регистре.\n";
}