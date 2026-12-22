#include <iostream>
#include <string>
#include <stdexcept>
#include "../include/DynamicArray.h"

using namespace std;

void testIndexOperator() {
    cout << "=== Задание 1: operator[] ===" << endl;

    DynamicArray<int> a(4);
    a[0] = 10;
    a[1] = 20;
    a[2] = 30;
    a[3] = 40;
    cout << "После записи через []: " << a << endl;

    a[1] = a[0];
    cout << "a[1] = a[0]: " << a << endl;
    cout << "Чтение a[2] = " << a[2] << endl;

    a[0] += 5;
    a[3] -= 15;
    cout << "a[0] += 5, a[3] -= 15: " << a << endl;

    try {
        a[10] = 5;
    } catch (const out_of_range& e) {
        cout << "int, индекс 10: поймано out_of_range: " << e.what() << endl;
    }

    try {
        a[0] = 500;
    } catch (const invalid_argument& e) {
        cout << "int, значение 500: поймано invalid_argument: " << e.what() << endl;
    }

    DynamicArray<double> d(2);
    d[0] = 500.5;
    d[1] = -250.25;
    cout << "double без проверки диапазона: " << d << endl;

    DynamicArray<string> s(2);
    s[0] = "привет";
    s[1] = "мир";
    cout << "string: " << s[0] << " " << s[1] << endl;

    const DynamicArray<int>& ca = a;
    cout << "Константный массив, ca[1] = " << ca[1] << endl;
    try {
        cout << ca[9] << endl;
    } catch (const out_of_range& e) {
        cout << "Константный массив, индекс 9: поймано out_of_range: " << e.what() << endl;
    }
    cout << endl;
}

void testComparison() {
    cout << "=== Задание 2: operator== и operator!= ===" << endl;
    cout << boolalpha;

    DynamicArray<int> x(3);
    DynamicArray<int> y(3);
    for (int i = 0; i < 3; i++) {
        x[i] = i + 1;
        y[i] = i + 1;
    }
    cout << "x = " << x << ", y = " << y << endl;
    cout << "x == y: " << (x == y) << endl;
    cout << "x != y: " << (x != y) << endl;

    y[2] = 99;
    cout << "y = " << y << endl;
    cout << "x == y: " << (x == y) << endl;
    cout << "x != y: " << (x != y) << endl;

    DynamicArray<int> z(4);
    for (int i = 0; i < 3; i++) {
        z[i] = i + 1;
    }
    cout << "z = " << z << endl;
    cout << "x == z (разные размеры): " << (x == z) << endl;
    cout << "x != z (разные размеры): " << (x != z) << endl;

    DynamicArray<string> s1(2);
    DynamicArray<string> s2(2);
    s1[0] = "a";
    s2[0] = "a";
    cout << "string, s1 == s2: " << (s1 == s2) << endl;
    s2[1] = "b";
    cout << "string, s1 == s2: " << (s1 == s2) << endl;
    cout << noboolalpha << endl;
}

void testCompoundOperators() {
    cout << "=== Задание 3: operator+= и operator-= ===" << endl;

    DynamicArray<int> a(4);
    DynamicArray<int> b(4);
    for (int i = 0; i < 4; i++) {
        a[i] = (i + 1) * 10;
        b[i] = i + 1;
    }
    cout << "a = " << a << ", b = " << b << endl;
    a += b;
    cout << "a += b: " << a << endl;
    a -= b;
    cout << "a -= b: " << a << endl;

    DynamicArray<int> shortArr(2);
    shortArr[0] = 1;
    shortArr[1] = 2;
    a += shortArr;
    cout << "a += {1, 2} (недостающие = 0): " << a << ", размер " << a.getSize() << endl;

    DynamicArray<int> small(2);
    small[0] = 5;
    small[1] = 6;
    small += a;
    cout << "small += a (a длиннее, размер не растёт): " << small << ", размер " << small.getSize() << endl;

    a += 5;
    cout << "a += 5: " << a << endl;
    a -= 3;
    cout << "a -= 3: " << a << endl;

    try {
        a += 500;
    } catch (const invalid_argument& e) {
        cout << "a += 500: поймано invalid_argument: " << e.what() << endl;
    }

    DynamicArray<double> d(3);
    d[0] = 1.5;
    d[1] = 2.5;
    d[2] = 3.5;
    d += 0.25;
    cout << "double, += 0.25: " << d << endl;
    d -= 1000.0;
    cout << "double, -= 1000: " << d << endl;
    cout << endl;
}

void testIterators() {
    cout << "=== Задание 4: итераторы begin() и end() ===" << endl;

    DynamicArray<int> arr(5);
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }

    cout << "for (const auto& x : arr): ";
    for (const auto& x : arr) {
        cout << x << " ";
    }
    cout << endl;

    for (auto& x : arr) {
        x += 1;
    }
    cout << "После for (auto& x : arr) { x += 1; }: " << arr << endl;

    const DynamicArray<int>& carr = arr;
    cout << "Константный массив: ";
    for (const auto& x : carr) {
        cout << x << " ";
    }
    cout << endl;

    DynamicArray<string> words(3);
    words[0] = "один";
    words[1] = "два";
    words[2] = "три";
    cout << "string: ";
    for (const auto& w : words) {
        cout << w << " ";
    }
    cout << endl;

    DynamicArray<int> empty(0);
    int count = 0;
    for (const auto& x : empty) {
        (void)x;
        count++;
    }
    cout << "Пустой массив, итераций: " << count << endl;
}

int main() {
    testIndexOperator();
    testComparison();
    testCompoundOperators();
    testIterators();
    return 0;
}
