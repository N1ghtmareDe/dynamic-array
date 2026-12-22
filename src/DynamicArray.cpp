#ifndef DYNAMIC_ARRAY_CPP
#define DYNAMIC_ARRAY_CPP

#include "../include/DynamicArray.h"

#include <cmath>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <typeinfo>

template <typename T>
void DynamicArray<T>::checkIndex(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Индекс " + std::to_string(index) + " выходит за границы массива");
    }
}

template <typename T>
void DynamicArray<T>::checkValue(const T& value) {
    if constexpr (std::is_integral_v<T>) {
        if (value > 100 || value < -100) {
            throw std::invalid_argument("Значение " + std::to_string(value) + " не входит в промежуток от -100 до 100");
        }
    }
}

template <typename T>
DynamicArray<T>::ElementRef::ElementRef(DynamicArray& owner, int position)
    : owner(owner), position(position) {}

template <typename T>
typename DynamicArray<T>::ElementRef& DynamicArray<T>::ElementRef::operator=(const T& value) {
    owner.set(position, value);
    return *this;
}

template <typename T>
typename DynamicArray<T>::ElementRef& DynamicArray<T>::ElementRef::operator=(const ElementRef& other) {
    owner.set(position, static_cast<T>(other));
    return *this;
}

template <typename T>
typename DynamicArray<T>::ElementRef& DynamicArray<T>::ElementRef::operator+=(const T& value) {
    owner.set(position, owner.get(position) + value);
    return *this;
}

template <typename T>
typename DynamicArray<T>::ElementRef& DynamicArray<T>::ElementRef::operator-=(const T& value) {
    owner.set(position, owner.get(position) - value);
    return *this;
}

template <typename T>
DynamicArray<T>::ElementRef::operator T() const {
    return owner.get(position);
}

template <typename T>
DynamicArray<T>::DynamicArray(int size) {
    if (size < 0) {
        throw std::invalid_argument("Размер массива не может быть отрицательным");
    }
    this->size = size;
    this->data = new T[size];
    for (int i = 0; i < size; i++) {
        data[i] = T();
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other) {
    this->size = other.size;
    this->data = new T[size];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept
    : data(other.data), size(other.size) {
    other.data = nullptr;
    other.size = 0;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }
    T* newData = new T[other.size];
    for (int i = 0; i < other.size; i++) {
        newData[i] = other.data[i];
    }
    delete[] data;
    data = newData;
    size = other.size;
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] data;
    data = other.data;
    size = other.size;
    other.data = nullptr;
    other.size = 0;
    return *this;
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] data;
}

template <typename T>
int DynamicArray<T>::getSize() const {
    return size;
}

template <typename T>
void DynamicArray<T>::set(int index, const T& value) {
    checkIndex(index);
    checkValue(value);
    data[index] = value;
}

template <typename T>
T DynamicArray<T>::get(int index) const {
    checkIndex(index);
    return data[index];
}

template <typename T>
void DynamicArray<T>::push_back(const T& value) {
    checkValue(value);

    T* newData = new T[size + 1];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    newData[size] = value;

    delete[] data;
    data = newData;
    size++;
}

template <typename T>
void DynamicArray<T>::add(const DynamicArray& other) {
    for (int i = 0; i < size; i++) {
        T otherValue = T();
        if (i < other.size) {
            otherValue = other.data[i];
        }
        data[i] = data[i] + otherValue;
    }
}

template <typename T>
void DynamicArray<T>::subtract(const DynamicArray& other) {
    for (int i = 0; i < size; i++) {
        T otherValue = T();
        if (i < other.size) {
            otherValue = other.data[i];
        }
        data[i] = data[i] - otherValue;
    }
}

template <typename T>
double DynamicArray<T>::distance(const DynamicArray& other) const {
    if constexpr (std::is_arithmetic_v<T>) {
        if (size != other.size) {
            throw std::invalid_argument("Размеры массивов должны быть одинаковыми");
        }
        double sum = 0;
        for (int i = 0; i < size; i++) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other.data[i]);
            sum = sum + diff * diff;
        }
        return std::sqrt(sum);
    } else {
        throw std::bad_typeid();
    }
}

template <typename T>
typename DynamicArray<T>::ElementRef DynamicArray<T>::operator[](int index) {
    checkIndex(index);
    return ElementRef(*this, index);
}

template <typename T>
const T& DynamicArray<T>::operator[](int index) const {
    checkIndex(index);
    return data[index];
}

template <typename T>
bool DynamicArray<T>::operator==(const DynamicArray& other) const {
    if (size != other.size) {
        return false;
    }
    for (int i = 0; i < size; i++) {
        if (!(data[i] == other.data[i])) {
            return false;
        }
    }
    return true;
}

template <typename T>
bool DynamicArray<T>::operator!=(const DynamicArray& other) const {
    return !(*this == other);
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& other) {
    add(other);
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const DynamicArray& other) {
    subtract(other);
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& value) {
    checkValue(value);
    for (int i = 0; i < size; i++) {
        data[i] = data[i] + value;
    }
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const T& value) {
    checkValue(value);
    for (int i = 0; i < size; i++) {
        data[i] = data[i] - value;
    }
    return *this;
}

template <typename T>
T* DynamicArray<T>::begin() {
    return data;
}

template <typename T>
T* DynamicArray<T>::end() {
    return data + size;
}

template <typename T>
const T* DynamicArray<T>::begin() const {
    return data;
}

template <typename T>
const T* DynamicArray<T>::end() const {
    return data + size;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr) {
    out << "[";
    for (int i = 0; i < arr.getSize(); i++) {
        out << arr.get(i);
        if (i < arr.getSize() - 1) {
            out << ", ";
        }
    }
    out << "]";
    return out;
}

#endif
