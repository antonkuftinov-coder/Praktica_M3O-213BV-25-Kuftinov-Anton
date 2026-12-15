#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <algorithm>
#include <cmath>
#include <utility>      // ← НОВОЕ (часть 5): std::move

template <typename T>
class DynamicArray {
private:
    T* m_data;
    std::size_t m_size;

public:
    // ---- Конструкторы / деструктор ----
    DynamicArray();
    explicit DynamicArray(std::size_t size);
    ~DynamicArray();

    // ---- Rule of Three / Five ----
    DynamicArray(const DynamicArray& other);                          // copy ctor   (часть 3)
    DynamicArray& operator=(const DynamicArray& other);               // copy assign (часть 5 — улучшен)
    DynamicArray(DynamicArray&& other) noexcept;                      // ← НОВОЕ move ctor   (Задание 2)
    DynamicArray& operator=(DynamicArray&& other) noexcept;           // ← НОВОЕ move assign (Задание 3)

    // ---- Обычные методы ----
    void resize(std::size_t newSize);
    std::size_t getSize() const;
    void set(T peremen, int index);
    T    get(int index);
    void print() const;
    void end_arr(T peremen);
    void sum(const DynamicArray& other);
    void raz(const DynamicArray& other);

    // ================= Задание 1 части 4: Proxy =================
    class Proxy {
    private:
        DynamicArray& parent;
        std::size_t idx;
    public:
        Proxy(DynamicArray& p, std::size_t i) : parent(p), idx(i) {
            if (i >= p.m_size) throw std::out_of_range("Index out of bounds");
        }
        Proxy& operator=(const T& value) {
            parent.set(value, static_cast<int>(idx));
            return *this;
        }
        operator T() const { return parent.m_data[idx]; }
        Proxy& operator+=(const T& v) { return *this = static_cast<T>(*this) + v; }
        Proxy& operator-=(const T& v) { return *this = static_cast<T>(*this) - v; }
    };

    Proxy    operator[](int index);
    const T& operator[](int index) const;

    // ================= Задание 2 части 4: сравнение =================
    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    // ================= Задание 3 части 4: += / -= =================
    DynamicArray& operator+=(const DynamicArray& other);
    DynamicArray& operator-=(const DynamicArray& other);
    DynamicArray& operator+=(const T& scalar);
    DynamicArray& operator-=(const T& scalar);

    // ================= Задание 4 части 4: итераторы =================
    T*       begin()        { return m_data; }
    T*       end()          { return m_data + m_size; }
    const T* begin()  const { return m_data; }
    const T* end()    const { return m_data + m_size; }
    const T* cbegin() const { return m_data; }
    const T* cend()   const { return m_data + m_size; }

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray<U>& arr);
};

/* ==================== РЕАЛИЗАЦИЯ ==================== */

template <typename T> DynamicArray<T>::DynamicArray() : m_data(nullptr), m_size(0) {}

template <typename T>
DynamicArray<T>::DynamicArray(std::size_t size) : m_size(size) {
    if (size > 0) m_data = new T[size]();
    else { m_data = nullptr; m_size = 0; }
}

template <typename T> DynamicArray<T>::~DynamicArray() { delete[] m_data; }

/* ---------- copy ctor (как в части 4, не менялся) ---------- */
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other) : m_size(other.m_size) {
    if (m_size > 0) {
        m_data = new T[m_size];
        std::copy(other.m_data, other.m_data + m_size, m_data);
    } else m_data = nullptr;
}

/* ---------- ЗАДАНИЕ 1 части 5: улучшенный copy assign ----------
   1) защита от самоприсваивания: `if (this == &other) return *this;`
   2) strong exception safety: сначала new + copy, потом delete старого
   3) return *this — цепочки a = b = c                               */
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other) {
    if (this == &other) return *this;                       // (1)

    T* newData = nullptr;
    if (other.m_size > 0) {
        newData = new T[other.m_size];                      // (2) может бросить — свои данные целы
        std::copy(other.m_data, other.m_data + other.m_size, newData);
    }

    delete[] m_data;
    m_data = newData;
    m_size = other.m_size;
    return *this;                                           // (3)
}

/* ---------- ЗАДАНИЕ 2 части 5: move ctor ----------
   перехватываем указатель и размер, источник обнуляем.
   noexcept — критично, иначе std::vector предпочтёт copy  */
template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept
    : m_data(other.m_data), m_size(other.m_size) {
    other.m_data = nullptr;
    other.m_size = 0;
}

/* ---------- ЗАДАНИЕ 3 части 5: move assign ----------
   самоприсваивание → no-op;
   освобождаем своё; перехватываем чужое; источник обнуляем */
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& other) noexcept {
    if (this == &other) return *this;                       // защита a = std::move(a)
    delete[] m_data;                                        // освободили своё
    m_data = other.m_data;                                  // перехватили чужое
    m_size = other.m_size;
    other.m_data = nullptr;                                 // обнулили источник
    other.m_size = 0;
    return *this;
}

template <typename T>
void DynamicArray<T>::resize(std::size_t newSize) {
    if (newSize == m_size) return;
    if (newSize == 0) { delete[] m_data; m_data = nullptr; m_size = 0; return; }
    T* newData = new T[newSize]();
    if (m_data) {
        std::size_t n = std::min(m_size, newSize);
        std::copy(m_data, m_data + n, newData);
        delete[] m_data;
    }
    m_data = newData;
    m_size = newSize;
}

template <typename T> std::size_t DynamicArray<T>::getSize() const { return m_size; }

/* ---- Задание 1 части 4: operator[] через Proxy ---- */
template <typename T>
typename DynamicArray<T>::Proxy DynamicArray<T>::operator[](int index) {
    if (index < 0) throw std::out_of_range("Index out of bounds");
    return Proxy(*this, static_cast<std::size_t>(index));
}

template <typename T>
const T& DynamicArray<T>::operator[](int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= m_size)
        throw std::out_of_range("Index out of bounds");
    return m_data[index];
}

template <typename T>
void DynamicArray<T>::print() const {
    std::cout << "{ ";
    for (std::size_t i = 0; i < m_size; i++) std::cout << m_data[i] << " ";
    std::cout << "}";
}

template <typename T>
void DynamicArray<T>::set(T peremen, int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= m_size)
        throw std::out_of_range("Index out of bounds");
    if constexpr (std::is_integral_v<T>) {
        if (peremen > 100 || peremen < -100)
            throw std::invalid_argument("Value out of range [-100;100]");
    }
    m_data[index] = peremen;
}

template <typename T>
T DynamicArray<T>::get(int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= m_size)
        throw std::out_of_range("Index out of bounds");
    return m_data[index];
}

template <typename T>
void DynamicArray<T>::end_arr(T value) {
    if constexpr (std::is_integral_v<T>) {
        if (value > 100 || value < -100)
            throw std::invalid_argument("Value out of range [-100;100]");
    }
    T* newData = new T[m_size + 1];
    for (std::size_t i = 0; i < m_size; i++) newData[i] = m_data[i];
    newData[m_size] = value;
    delete[] m_data;
    m_data = newData;
    m_size++;
}

template <typename T>
void DynamicArray<T>::sum(const DynamicArray& other) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) {
            T ov = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] += ov;
        }
    } else throw std::bad_typeid();
}

template <typename T>
void DynamicArray<T>::raz(const DynamicArray& other) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) {
            T ov = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] -= ov;
        }
    } else throw std::bad_typeid();
}

/* ---- Задание 2 части 4: == и != ---- */
template <typename T>
bool DynamicArray<T>::operator==(const DynamicArray& other) const {
    if (m_size != other.m_size) return false;
    for (std::size_t i = 0; i < m_size; i++)
        if (!(m_data[i] == other.m_data[i])) return false;
    return true;
}

template <typename T>
bool DynamicArray<T>::operator!=(const DynamicArray& other) const { return !(*this == other); }

/* ---- Задание 3 части 4: += и -= (массив) ---- */
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& other) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) {
            T ov = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] += ov;
        }
    } else throw std::bad_typeid();
    return *this;
}
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const DynamicArray& other) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) {
            T ov = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] -= ov;
        }
    } else throw std::bad_typeid();
    return *this;
}

/* ---- Задание 3 части 4: += и -= (скаляр) ---- */
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& scalar) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) m_data[i] += scalar;
    } else throw std::bad_typeid();
    return *this;
}
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const T& scalar) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) m_data[i] -= scalar;
    } else throw std::bad_typeid();
    return *this;
}

/* ---- из части 3: вывод ---- */
template <typename U>
std::ostream& operator<<(std::ostream& os, const DynamicArray<U>& arr) {
    os << "{ ";
    for (std::size_t i = 0; i < arr.m_size; i++) os << arr.m_data[i] << " ";
    os << "}";
    return os;
}

/* ---- из части 3: distance ---- */
template <typename U>
double distance(const DynamicArray<U>& a, const DynamicArray<U>& b) {
    if constexpr (!std::is_arithmetic_v<U>) {
        throw std::bad_typeid();
    } else {
        if (a.getSize() != b.getSize())
            throw std::invalid_argument("Array sizes must be equal");
        double s = 0.0;
        for (std::size_t i = 0; i < a.getSize(); i++) {
            double d = static_cast<double>(a[i]) - static_cast<double>(b[i]);
            s += d * d;
        }
        return std::sqrt(s);
    }
}

#endif // DYNAMIC_ARRAY_H