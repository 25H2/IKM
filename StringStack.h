#pragma once
#ifndef STRING_STACK_H
#define STRING_STACK_H

#include <string>
#include "StackNode.h"

class StringStack { //класс реализует собственный стек строк; стек сделан на основе односвязного списка
private:
    StackNode* topNode; //верхний элемент стека
    int count; //количество элементов в стеке
public:
    StringStack(); //создание пустого стека
    ~StringStack(); //деструктор
    void push(const std::string& data); //добавление элемента в стек
    std::string pop(); //достать верхний элемент из стека
    std::string top() const; //возвращает верхний элемент, но не удаляет его
    bool isEmpty() const; //проверка, пустой ли стек
    int size() const; //озвращает количество элементов в стеке
    void clear(); //очистка
    StringStack(const StringStack& other) = delete; //копирование запрещено, чтобы случайно не сломать указатели
    StringStack& operator=(const StringStack& other) = delete; //присваивание запрещено, чтобы случайно не сломать указатели
};

#endif