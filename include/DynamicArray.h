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
    DynamicArray(int size);
    DynamicArray(const DynamicArray& other);
    ~DynamicArray();

    int getSize() const;

    void set(int index, const T& value);
    T get(int index) const;
    void push_back(const T& value);

    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);

    
    double distance(const DynamicArray& other) const;
};


template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr);

#include "../src/DynamicArray.cpp"

#endif
