#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "tasks.h"
#include "Check.h"
#include "CommandGenerator.h"
#include "StringStack.h"
#include "AppException.h"

std::string readExpressionFromFile() { //читает постфиксное выражение из файла; если файл не открылся или пустой, выбрасывается исключение
    std::string filename = Check::readString("Введите имя файла: ");
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        throw AppException("Ошибка открытия файла");
    }
    std::string s;
    std::getline(fin, s);
    if (s.empty()) {
        throw AppException("Файл пустой");
    }
    return s;
}
char getRandomOperation() { //возвращает случайную операцию; возможные операции: +, -, *, /
    int x = std::rand() % 4;
    if (x == 0) {
        return '+';
    }
    if (x == 1) {
        return '-';
    }
    if (x == 2) {
        return '*';
    }
    return '/';
}
std::string generateRandomExpression() { //создает случайное корректное постфиксное выражение; выражение строится так, чтобы оно всегда было правильным
    int n = Check::readIntRange("Введите количество операндов от 2 до 10: ", 2, 10);
    std::string s = "";
    //сначала добавляю 2 первых операнда и одну операцию (например AB+)
    s += 'A';
    s += 'B';
    s += getRandomOperation();
    //потом добавляю следующий операнд и операцию (например AB+C*D-)
    for (int i = 2; i < n; i++) {
        char letter = static_cast<char>('A' + i);
        s += letter;
        s += getRandomOperation();
    }
    return s;
}
void solveExpression(const std::string& s) { //решает задачу для одного выражения; создает генератор команд и запускает преобразование
    CommandGenerator gen;
    std::cout << "Исходное выражение:\n";
    std::cout << s << "\n";
    gen.generate(s, std::cout);
}
void testStack() { //проверяет собственный стек; показывает push, pop, top и исключение при pop из пустого стека
    std::cout << "Проверка собственного стека\n";
    try {
        StringStack st;
        std::cout << "Создан пустой стек\n";
        std::cout << "Размер: " << st.size() << "\n";
        std::cout << "Кладем элементы A, B, C\n";
        st.push("A");
        st.push("B");
        st.push("C");
        std::cout << "Размер: " << st.size() << "\n";
        std::cout << "Верхний элемент: " << st.top() << "\n";
        std::cout << "Достаем элементы:\n";
        std::cout << st.pop() << "\n";
        std::cout << st.pop() << "\n";
        std::cout << st.pop() << "\n";
        std::cout << "Размер после извлечения: " << st.size() << "\n";
        std::cout << "Пробуем достать элемент из пустого стека:\n";
        std::cout << st.pop() << "\n";
    }
    catch (const AppException& e) {
        std::cout << "Исключение обработано: " << e.what() << "\n";
    }
}
void task4() { //функция самой задачи
    while (true) {
        std::cout << "1 - Ввести выражение с клавиатуры\n";
        std::cout << "2 - Сгенерировать случайное выражение\n";
        std::cout << "3 - Прочитать выражение из файла\n";
        std::cout << "4 - Пример из условия\n";
        std::cout << "5 - Проверка собственного стека\n";
        std::cout << "0 - Назад\n";
        int choice = Check::readIntRange("Ваш выбор: ", 0, 5);
        if (choice == 0) {
            return;
        }
        try {
            std::string s;
            if (choice == 1) {
                s = Check::readString("Введите постфиксное выражение: ");
                solveExpression(s);
            }
            else if (choice == 2) {
                s = generateRandomExpression();
                std::cout << "Случайное выражение сгенерировано\n";
                solveExpression(s);
            }
            else if (choice == 3) {
                s = readExpressionFromFile();
                solveExpression(s);
            }
            else if (choice == 4) {
                s = "ABC*+DE-/";
                std::cout << "Будет использован пример из условия\n";
                solveExpression(s);
            }
            else if (choice == 5) {
                testStack();
            }
        }
        catch (const AppException& e) {
            std::cout << "\nОшибка: " << e.what() << "\n";
        }
    }
}