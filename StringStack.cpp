#include "StringStack.h"
#include "AppException.h"

StringStack::StringStack() { //конструктор создает пустой стек
    topNode = nullptr; //верхнего элемента нет
    count = 0; //размер равен 0
}
StringStack::~StringStack() { //деструктор вызывается при уничтожении объекта
    clear(); //очищает стек, чтобы не было утечек памяти
}
void StringStack::push(const std::string& data) { //добавление нового элемента на вершину стека
    StackNode* p = new StackNode(data);
    p->SetNext(topNode);
    topNode = p;
    count++;
}
std::string StringStack::pop() { //достать верхний элемент из стека
    if (isEmpty()) { //если стек пустой, выбрасывается исключение
        throw AppException("Попытка достать элемент из пустого стека");
    }
    StackNode* p = topNode;
    std::string data = p->GetData();
    topNode = topNode->GetNext();
    delete p;
    count--;
    return data;
}
std::string StringStack::top() const { //возвращает верхний элемент стека, но не удаляет его
    if (isEmpty()) { //если стек пустой, выбрасывается исключение
        throw AppException("Попытка посмотреть элемент в пустом стеке");
    }
    return topNode->GetData();
}
bool StringStack::isEmpty() const { //проверка, пустой ли стек
    return topNode == nullptr;
}
int StringStack::size() const { //возвращает количество элементов в стеке
    return count;
}
void StringStack::clear() { //удаление всех элементов стека; вызывается в деструкторе
    while (!isEmpty()) {
        pop();
    }
}