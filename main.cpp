#include "class_ard.h"
#include <iostream>
#include <string>
#include <utility>    
#include <vector>    

// Задание 4 части 5: приём по значению
void consume(DynamicArray<int> arr) {
    std::cout << "    inside consume: size = " << arr.getSize()
              << ", " << arr << "\n";
}

int main() {
    // ==================== часть 3: базовое ====================
    std::cout << "=== int (part 3) ===\n";
    DynamicArray<int> a(3);
    a.set(10, 0); a.set(20, 1); a.set(30, 2);
    std::cout << "a = " << a << "\n";
    try { a.set(200, 0); }
    catch (const std::invalid_argument& e) { std::cout << "set err: " << e.what() << "\n"; }

    DynamicArray<int> b(3);
    b.set(1, 0); b.set(2, 1); b.set(3, 2);
    try { std::cout << "distance(a,b) = " << distance(a, b) << "\n"; }
    catch (const std::exception& e) { std::cout << "distance err: " << e.what() << "\n"; }

    std::cout << "\n=== std::string (part 3) ===\n";
    DynamicArray<std::string> s(2);
    s.set("Hello", 0); s.set("World", 1);
    std::cout << "s = " << s << "\n";
    try { s.sum(s); } catch (const std::bad_typeid& e) { std::cout << "sum err: " << e.what() << "\n"; }
    try { distance(s, s); } catch (const std::bad_typeid& e) { std::cout << "distance err: " << e.what() << "\n"; }

    // ==================== часть 4: операторы ====================
    std::cout << "\n=== part 4: operators ===\n";
    DynamicArray<int> c(3);
    c[0] = 10; c[1] = 20; c[2] = 30;         // ← Proxy
    std::cout << "c = " << c << "\n";
    try { c[0] = 500; }                       // ← invalid_argument
    catch (const std::invalid_argument& e) { std::cout << "range set err: " << e.what() << "\n"; }
    try { c[5]; }                             // ← out_of_range
    catch (const std::out_of_range& e) { std::cout << "range err: " << e.what() << "\n"; }

    std::cout << "a == c: " << (a == c) << ", a != c: " << (a != c) << "\n";

    DynamicArray<int> d(5);
    d[0]=1; d[1]=2; d[2]=3; d[3]=4; d[4]=5;
    c += d;  std::cout << "c += d: " << c << "\n";
    c -= d;  std::cout << "c -= d: " << c << "\n";
    c += 100; std::cout << "c += 100: " << c << "\n";
    c -= 100; std::cout << "c -= 100: " << c << "\n";

    std::cout << "range-for read: ";
    for (const auto& v : c) std::cout << v << " ";
    std::cout << "\n";
    for (auto& v : c) v *= 2;
    std::cout << "after *2: " << c << "\n";

    // ==================== часть 5: Rule of Five ====================
    std::cout << "\n=== PART 5: Rule of Five ===\n";

    // ---- Задание 1: copy assign + самоприсваивание ----
    std::cout << "\n-- copy assign / self-assign --\n";
    DynamicArray<int> e(2);
    e[0] = 7; e[1] = 8;
    std::cout << "e before = " << e << "\n";
    e = a;                                   // copy assign
    std::cout << "e = a →    " << e << "\n";

    DynamicArray<int>& e_ref = e;            // избегаем -Wself-assign, но смысл тот же
    e = e_ref;                                // самоприсваивание — не должно падать
    std::cout << "e = e →    " << e << "\n";

    // ---- Задание 2: move ctor ----
    std::cout << "\n-- move ctor --\n";
    DynamicArray<int> src(4);
    src[0]=1; src[1]=2; src[2]=3; src[3]=4;
    std::cout << "src before = " << src
              << ", size = " << src.getSize() << "\n";
    DynamicArray<int> dst(std::move(src));    // move ctor
    std::cout << "dst after  = " << dst
              << ", size = " << dst.getSize() << "\n";
    std::cout << "src after  = size = " << src.getSize() << " (empty)\n";

    // ---- Задание 3: move assign + самоприсваивание ----
    std::cout << "\n-- move assign / self-move --\n";
    DynamicArray<int> t(2);
    t[0] = 99; t[1] = 99;
    std::cout << "t before = " << t << "\n";
    t = std::move(dst);                        // move assign
    std::cout << "t = std::move(dst) → " << t
              << ", size = " << t.getSize() << "\n";
    std::cout << "dst after: size = " << dst.getSize() << "\n";

    DynamicArray<int> u(3);
    u[0]=5; u[1]=6; u[2]=7;
    std::cout << "u before self-move = " << u << "\n";
    DynamicArray<int>& u_ref = u;
    u = std::move(u_ref);                      // self-move через reference
    std::cout << "u after  self-move = " << u << " (не должно падать)\n";

    // ---- Задание 4: pass by value — copy vs move ----
    std::cout << "\n-- pass by value: copy vs move --\n";
    DynamicArray<int> v(5);
    v[0]=1; v[1]=2; v[2]=3; v[3]=4; v[4]=5;

    std::cout << "consume(v)  — lvalue → COPY\n";
    consume(v);
    std::cout << "  v.size after = " << v.getSize() << " (не изменился)\n";

    std::cout << "consume(std::move(v)) — rvalue → MOVE\n";
    consume(std::move(v));
    std::cout << "  v.size after = " << v.getSize() << " (0 = move сработал)\n";

    // ---- move внутри std::vector ----
    std::cout << "\n-- push_back into std::vector --\n";
    std::vector<DynamicArray<int>> vec;
    vec.push_back(DynamicArray<int>(3));       // rvalue → move ctor (если noexcept)
    vec[0][0] = 42;                             // запись через Proxy
    std::cout << "vec[0] = " << vec[0] << "\n";

    return 0;
}
