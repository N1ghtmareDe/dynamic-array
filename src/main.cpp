#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "../include/DynamicArray.h"

using namespace std;

using Clock = chrono::steady_clock;

long long microsSince(Clock::time_point start) {
    return chrono::duration_cast<chrono::microseconds>(Clock::now() - start).count();
}

int takeByValue(DynamicArray<int> arr) {
    return arr.getSize();
}

DynamicArray<int> makeArray(int size) {
    DynamicArray<int> result(size);
    int i = 0;
    for (auto& x : result) {
        x = i % 100;
        i++;
    }
    return result;
}

void testAssignment() {
    cout << "=== Задание 1: operator= ===" << endl;

    DynamicArray<int> a(3);
    a[0] = 1;
    a[1] = 2;
    a[2] = 3;
    DynamicArray<int> b(5);
    for (int i = 0; i < 5; i++) {
        b[i] = i * 10;
    }
    cout << "a = " << a << ", b = " << b << endl;

    a = b;
    cout << "a = b: a = " << a << ", размер " << a.getSize() << endl;

    b[0] = 99;
    cout << "b[0] = 99: a = " << a << ", b = " << b << " (a не изменился)" << endl;

    DynamicArray<int> c(2);
    DynamicArray<int> d(2);
    c = d = a;
    cout << "c = d = a: c = " << c << ", d = " << d << endl;

    DynamicArray<int>& ref = a;
    a = ref;
    cout << "Самоприсваивание a = a: " << a << endl;

    DynamicArray<string> s1(2);
    DynamicArray<string> s2(1);
    s1[0] = "привет";
    s1[1] = "мир";
    s2 = s1;
    cout << "string, s2 = s1: " << s2 << endl;
    cout << endl;
}

void testMoveConstructor() {
    cout << "=== Задание 2: move-конструктор ===" << endl;

    DynamicArray<int> a(4);
    for (int i = 0; i < 4; i++) {
        a[i] = (i + 1) * 10;
    }
    const int* before = a.begin();
    cout << "a до move: " << a << ", размер " << a.getSize() << endl;

    DynamicArray<int> b(std::move(a));
    cout << "b после move: " << b << ", размер " << b.getSize() << endl;
    cout << "a после move: " << a << ", размер " << a.getSize() << endl;
    cout << boolalpha << "Указатель перенесён, а не скопирован: " << (b.begin() == before) << endl;
    cout << "У источника указатель nullptr: " << (a.begin() == nullptr) << noboolalpha << endl;
    cout << endl;
}

void testMoveAssignment() {
    cout << "=== Задание 3: move-оператор присваивания ===" << endl;

    DynamicArray<int> a(3);
    DynamicArray<int> b(5);
    for (int i = 0; i < 3; i++) {
        a[i] = i + 1;
    }
    for (int i = 0; i < 5; i++) {
        b[i] = (i + 1) * 10;
    }
    const int* before = b.begin();
    cout << "a = " << a << ", b = " << b << endl;

    a = std::move(b);
    cout << "a = std::move(b): a = " << a << ", размер " << a.getSize() << endl;
    cout << "b после move: " << b << ", размер " << b.getSize() << endl;
    cout << boolalpha << "Указатель перенесён: " << (a.begin() == before) << noboolalpha << endl;

    DynamicArray<int>& ref = a;
    a = std::move(ref);
    cout << "Самоприсваивание через move, a: " << a << endl;

    DynamicArray<string> s1(2);
    DynamicArray<string> s2(1);
    s1[0] = "один";
    s1[1] = "два";
    s2 = std::move(s1);
    cout << "string, s2 = std::move(s1): " << s2 << ", размер s1: " << s1.getSize() << endl;
    cout << endl;
}

void testBeforeAfterMove() {
    cout << "=== Задание 4: до и после move ===" << endl;

    const int n = 10000000;
    DynamicArray<int> big = makeArray(n);

    Clock::time_point start = Clock::now();
    int copied = takeByValue(big);
    long long copyTime = microsSince(start);
    cout << "До move: передача по значению копирует " << copied << " элементов за " << copyTime << " мкс" << endl;
    cout << "big после передачи: размер " << big.getSize() << endl;

    start = Clock::now();
    int moved = takeByValue(std::move(big));
    long long moveTime = microsSince(start);
    cout << "После move: передано " << moved << " элементов переносом указателя за " << moveTime << " мкс" << endl;
    cout << "big после move: размер " << big.getSize() << endl;

    vector<DynamicArray<int>> container;
    container.reserve(2);
    DynamicArray<int> x = makeArray(5);
    DynamicArray<int> y = makeArray(5);
    container.push_back(x);
    container.push_back(std::move(y));
    cout << "push_back(x): x остался, размер " << x.getSize() << endl;
    cout << "push_back(std::move(y)): y опустел, размер " << y.getSize() << endl;
    cout << "В контейнере: " << container[0] << " и " << container[1] << endl;
}

int main() {
    testAssignment();
    testMoveConstructor();
    testMoveAssignment();
    testBeforeAfterMove();
    return 0;
}
