#include <iostream>
#include <clocale>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "tasks.h"
#include "Check.h"

int main() { //главная функция программы
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    while (true) {
        std::cout << "Индивидуальный проект\n";
        std::cout << "Динамические структуры данных\n";
        std::cout << "1 - Задача ИКМ (Абстрактная вычислительная машина)\n";
        std::cout << "0 - Выход\n";
        int choice = Check::readIntRange("Ваш выбор: ", 0, 1);
        if (choice == 0) {
            break;
        }
        if (choice == 1) {
            task4();
        }
    }
    std::cout << "Программа завершена.\n";
    return 0;
}