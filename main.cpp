#include "class_ard.h"
#include <iostream>

int main() {
    // ==== Задание 1: конструктор, set, get, print ====
    std::cout << "--- Задание 1 ---\n";
    DynamicArray a(5);
    for (int i = 0; i < 5; i++) {
        try{
            a.set(i*10,i);
        }
        catch(const std::invalid_argument& e){
            std::cerr<<"Invaled argument"<<e.what()<<"\n";

        }
        catch(const std::out_of_range& e){
            std::cerr<<"Out of the range:"<<e.what()<<"\n";
        }
    }
    std::cout << "a = ";
    a.print();
    std::cout << "\n";
    try{
        std::cout << "a.get(2) = " << a.get(2) << "\n\n";
    }catch (const std::out_of_range& e){
        std::cerr<<"Out of the range:"<<e.what()<<"\n";
    }

    // ==== Задание 2: конструктор копирования ====
    std::cout << "--- Задание 2 ---\n";
    DynamicArray b = a;   // вызов конструктора копирования
    std::cout << "b (копия a) = ";
    b.print();
    std::cout << "\n\n";

    // ==== Задание 3: push_back ====
    std::cout << "--- Задание 3 ---\n";
    try {
        a.end_arr(99);
        a.end_arr(500);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "invalid_argument: " << e.what() << "\n";
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "bad_alloc: " << e.what() << "\n";
    }
        
    std::cout << "a после push_back(99) = ";
    a.print();
    std::cout << "\n\n";

    // ==== Задание 4: add / subtract ====
    std::cout << "--- Задание 4 ---\n";
    DynamicArray x(3);
    x.set(1, 0);
    x.set(2, 1);
    x.set(3, 2);

    DynamicArray y(5);
    y.set(1, 0);
    y.set(2, 1);
    y.set(3, 2);
    y.set(4, 3);
    y.set(5, 4);

    std::cout << "x = "; x.print(); std::cout << "\n";
    std::cout << "y = "; y.print(); std::cout << "\n";

    try {
        x.sum(y);
        std::cout << "x.sum(y) = "; x.print(); std::cout << "\n";

        x.raz(y);
        std::cout << "x.raz(y) = "; x.print(); std::cout << "\n";

        // пример out_of_range: попытка вычесть массив меньшего размера
        DynamicArray small(1);
        small.set(5, 0);
        x.raz(small);   // выбросит std::out_of_range
    }
    catch (const std::out_of_range& e) {
        std::cerr << "out_of_range: " << e.what() << "\n";
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "invalid_argument: " << e.what() << "\n";
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "bad_alloc: " << e.what() << "\n";
    }

    // ==== Демонстрация обработки std::bad_alloc (по желанию) ====
    // Например, при попытке выделить огромный массив
    try {
        DynamicArray huge(1000000000);  // может выбросить std::bad_alloc
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "bad_alloc: " << e.what() << "\n";
    }

    return 0;
}