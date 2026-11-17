#include "class_ard.h"
#include <iostream>
#include <string>

int main() {
    // класс чисто их int
    std::cout << "int works\n";
    DynamicArray<int> a(3);
    a.set(10, 0);
    a.set(20, 1);
    a.set(30, 2);
    std::cout << "a = " << a << "\n"; // Задание 2

    // Проверка диапазона
    try { a.set(200, 0); }
    catch (const std::invalid_argument& e) {
        std::cout << "Error set: " << e.what() << "\n";
    }

    // Проверка distance
    DynamicArray<int> b(3);
    b.set(1, 0); b.set(2, 1); b.set(3, 2);
    std::cout << "b = " << b << "\n";
    try {
        std::cout << "distance(a, b) = " << distance(a, b) << "\n";
    } catch (const std::exception& e) {
        std::cout << " Error distance: " << e.what() << "\n";
    }

    // проверка работы на строках 
    std::cout << "work std::string \n";
    DynamicArray<std::string> s(2);
    s.set("Hello", 0);
    s.set("World", 1);
    std::cout << "s = " << s << "\n"; // Задание 2

    // Проверка, что sum/raz не работают
    try {
        s.sum(s);
    } catch (const std::bad_typeid& e) {
        std::cout << "Error sum string: " << e.what() << "\n";
    }

    // Проверка distance для строк
    try {
        distance(s, s);
    } catch (const std::bad_typeid& e) {
        std::cout << "Error distance string: " << e.what() << "\n";
    }

    return 0;
}