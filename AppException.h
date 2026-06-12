#pragma once
#ifndef APP_EXCEPTION_H
#define APP_EXCEPTION_H

#include <string>

class AppException { //класс хранит текст ошибки, нужен, чтобы в программе можно было выбрасывать свои исключения
private:
    std::string text; //текст ошибки
public:
    AppException(const std::string& text); //конструктор получает текст ошибки и сохраняет его в поле text
    std::string what() const; //функция возвращает текст ошибки
};

#endif