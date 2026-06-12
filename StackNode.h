#pragma once
#ifndef STACK_NODE_H
#define STACK_NODE_H

#include <string>

class StackNode { //класс описывает один узел стека
private:
    std::string data; //значение узла
    StackNode* next; //указатель на следующий узел
public:
    StackNode(const std::string& data); //создание узла с заданным значением
    std::string GetData() const; //значение узла
    StackNode* GetNext() const; //указатель на следующий узел
    void SetData(const std::string& data); //изменение значения узла
    void SetNext(StackNode* next); //изменение указателя на следующий узел
};

#endif