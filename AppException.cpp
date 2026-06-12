#include "AppException.h"

AppException::AppException(const std::string& text) { //конструктор класса сохраняет переданный текст ошибки
    this->text = text;
}
std::string AppException::what() const { //возвращает текст ошибки
    return text;
}