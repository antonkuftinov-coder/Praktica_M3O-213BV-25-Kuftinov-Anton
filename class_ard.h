#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <type_traits> 
#include <typeinfo>    
#include <algorithm>   
#include <cmath>       

template <typename T>
class DynamicArray {
private:
    T* m_data;
    std::size_t m_size;

public:
    DynamicArray();
    explicit DynamicArray(std::size_t size);
    ~DynamicArray();
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);

    void resize(std::size_t newSize);
    std::size_t getSize() const;

    T& operator[](int index);
    const T& operator[](int index) const;

    void set(T peremen, int index);
    T get(int index);
    void print() const;
    void end_arr(T peremen);
    void sum(const DynamicArray& other);
    void raz(const DynamicArray& other);

    // Задание 2: операция вывода <<
    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray<U>& arr); // для доступа к приватным данным класса
};



template <typename T>
DynamicArray<T>::DynamicArray() : m_data(nullptr), m_size(0) {}

template <typename T>
DynamicArray<T>::DynamicArray(std::size_t size) : m_size(size) {
    if (size > 0) {
        m_data = new T[size]();
    } else {
        m_data = nullptr;
        m_size = 0;
    }
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] m_data;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other) : m_size(other.m_size) {
    if (m_size > 0) {
        m_data = new T[m_size];
        std::copy(other.m_data, other.m_data + m_size, m_data);
    } else {
        m_data = nullptr;
    }
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other) {
    if (this != &other) {
        delete[] m_data;
        m_size = other.m_size;
        if (m_size > 0) {
            m_data = new T[m_size];
            std::copy(other.m_data, other.m_data + m_size, m_data);
        } else {
            m_data = nullptr;
        }
    }
    return *this;
}

template <typename T>
void DynamicArray<T>::resize(std::size_t newSize) {
    if (newSize == m_size) return;
    if (newSize == 0) {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0;
        return;
    }
    T* newData = new T[newSize]();
    if (m_data != nullptr) {
        std::size_t elementsToCopy = std::min(m_size, newSize);
        std::copy(m_data, m_data + elementsToCopy, newData);
        delete[] m_data;
    }
    m_data = newData;
    m_size = newSize;
}

template <typename T>
std::size_t DynamicArray<T>::getSize() const { return m_size; }

template <typename T>
T& DynamicArray<T>::operator[](int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= m_size)
        throw std::out_of_range("Index out of bounds");
    return m_data[index];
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

// Задание 1: проверка для целочисленных типов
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

// Задание 1: проверка для целочисленных типов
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
            T otherValue = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] += otherValue;
        }
    } else {
        throw std::bad_typeid();
    }
}

template <typename T>
void DynamicArray<T>::raz(const DynamicArray& other) {
    if constexpr (std::is_arithmetic_v<T>) {
        for (std::size_t i = 0; i < m_size; i++) {
            T otherValue = (i < other.m_size) ? other.m_data[i] : T{};
            m_data[i] -= otherValue;
        }
    } else {
        throw std::bad_typeid();
    }
}

// Задание 2: оператор вывода
template <typename U>
std::ostream& operator<<(std::ostream& os, const DynamicArray<U>& arr) {
    os << "{ ";
    for (std::size_t i = 0; i < arr.m_size; i++) os << arr.m_data[i] << " ";
    os << "}";
    return os;
}

// Задание 3: расстояние между массивами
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