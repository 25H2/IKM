#include "StackNode.h"

StackNode::StackNode(const std::string& data) { //конструктор узла стека
    this->data = data; //сохраняет значение data
    next = nullptr; //делает следующий узел пустым
}
std::string StackNode::GetData() const { //возвращает значение, которое хранится в узле
    return data;
}
StackNode* StackNode::GetNext() const { //возвращает указатель на следующий узел
    return next;
}
void StackNode::SetData(const std::string& data) { //изменяет значение узла
    this->data = data;
}
void StackNode::SetNext(StackNode* next) { //изменяет указатель на следующий узел
    this->next = next;
}