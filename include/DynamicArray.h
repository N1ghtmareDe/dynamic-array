#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    void checkIndex(int index) const;
    static void checkValue(const T& value);

public:
    class ElementRef {
    private:
        DynamicArray& owner;
        int position;

    public:
        ElementRef(DynamicArray& owner, int position);
        ElementRef(const ElementRef& other) = default;

        ElementRef& operator=(const T& value);
        ElementRef& operator=(const ElementRef& other);
        ElementRef& operator+=(const T& value);
        ElementRef& operator-=(const T& value);
        operator T() const;

        friend std::ostream& operator<<(std::ostream& out, const ElementRef& ref) {
            return out << static_cast<T>(ref);
        }
    };

    explicit DynamicArray(int size);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    ~DynamicArray();

    int getSize() const;

    void set(int index, const T& value);
    T get(int index) const;
    void push_back(const T& value);

    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);
    double distance(const DynamicArray& other) const;

    ElementRef operator[](int index);
    const T& operator[](int index) const;

    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    DynamicArray& operator+=(const DynamicArray& other);
    DynamicArray& operator-=(const DynamicArray& other);
    DynamicArray& operator+=(const T& value);
    DynamicArray& operator-=(const T& value);

    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr);

#include "../src/DynamicArray.cpp"

#endif
