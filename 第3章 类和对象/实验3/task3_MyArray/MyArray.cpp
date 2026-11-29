// ============================================================
//  MyArray.cpp
//  任务三：动态整型数组类 MyArray —— 成员函数的实现
//
//  本文件只负责“把 MyArray.h 中的声明实现出来”，
//  因此第一件事就是 #include "MyArray.h"（拿到类的完整声明）。
//  这个文件会被单独编译成目标文件，与 main.cpp 在链接阶段汇合。
//
//  编译（MSVC）：cl /nologo /EHsc /utf-8 /W4 /std:c++14
//                /Fe:MyArrayDemo.exe MyArray.cpp main.cpp
//  编译（GCC） ：g++ -std=c++11 -Wall -Wextra -o MyArrayDemo MyArray.cpp main.cpp
// ============================================================

#include "MyArray.h"

#include <iostream>

// ------------------------------------------------------------
//  构造函数族
// ------------------------------------------------------------

// 默认构造函数：构造空数组。p 为 nullptr、N 为 0，
// 这样后续的 delete[] p 是安全的（delete[] 允许接收空指针）。
MyArray::MyArray() : p(nullptr), N(0) {
}

// 带默认参数的构造函数：为 n 个元素申请连续的堆空间，并全部初始化为 value。
// n 小于等于 0 时退化为空数组，避免 new int[0] 或 new int[负数] 这种无意义的申请。
MyArray::MyArray(int n, int value) : p(nullptr), N(0) {
    if (n <= 0) {
        if (n < 0)
            std::cout << "Warning: array size must be non-negative, n = " << n
                      << " treated as 0\n";
        return;
    }

    p = new int[n];                 // new[] 申请：空间在堆上，由程序员负责释放
    N = n;
    for (int i = 0; i < N; ++i)
        p[i] = value;               // 全部初始化为同一个初值
}

// 拷贝构造函数：必须实现“深拷贝”。
// 若只写 p = other.p（浅拷贝），两个对象就会指向同一块堆内存：
//   1) 修改一个对象，另一个对象也跟着变——违背“独立对象”的语义；
//   2) 两个对象析构时都会 delete[] 同一个指针——重复释放（double free），程序崩溃。
// 正确做法：按 other.N 重新申请一块同样大的空间，再逐元素复制。
MyArray::MyArray(const MyArray &other) : p(nullptr), N(0) {
    if (other.N <= 0 || other.p == nullptr)
        return;                     // 源对象是空数组，直接保持空状态

    N = other.N;
    p = new int[N];                 // 自己申请一块新的空间（深拷贝的关键）
    for (int i = 0; i < N; ++i)
        p[i] = other.p[i];          // 复制的是“值”，而不是指针
}

// 析构函数：释放动态数组空间，并把指针与长度复位，确保无内存泄漏。
MyArray::~MyArray() {
    delete[] p;                     // 与 new[] 配对，必须用 delete[]，不能用 delete
    p = nullptr;                    // 复位：避免成为“悬空指针”，也便于调试观察
    N = 0;
}

// ------------------------------------------------------------
//  基本操作
// ------------------------------------------------------------

int MyArray::size() {
    return N;
}

bool MyArray::isValidIndex(int index) {
    return index >= 0 && index < N;
}

// 读取元素：越界时给出提示并返回 0（不抛异常，保持接口简单）
int MyArray::get(int index) {
    if (!isValidIndex(index)) {
        std::cout << "Error: index " << index << " out of range [0, " << N
                  << "), get() returns 0\n";
        return 0;
    }
    return p[index];
}

// 写入元素：越界时给出提示并忽略本次操作
void MyArray::set(int index, int value) {
    if (!isValidIndex(index)) {
        std::cout << "Error: index " << index << " out of range [0, " << N
                  << "), set() ignored\n";
        return;
    }
    p[index] = value;
}

// 按 {a, b, c} 格式输出全部元素；空数组输出 {}
void MyArray::display() {
    std::cout << '{';
    for (int i = 0; i < N; ++i) {
        if (i > 0)
            std::cout << ", ";
        std::cout << p[i];
    }
    std::cout << '}';
}

// ------------------------------------------------------------
//  数组合并与四则运算
// ------------------------------------------------------------

// 合并：不受长度限制，本对象元素在前、other 元素在后。
MyArray MyArray::merge(const MyArray &other) {
    MyArray result(N + other.N);    // 结果对象的长度是两个数组长度之和

    int k = 0;
    for (int i = 0; i < N; ++i)
        result.p[k++] = p[i];       // 同类对象之间可以互相访问私有数据成员
    for (int i = 0; i < other.N; ++i)
        result.p[k++] = other.p[i];

    // 返回时先由拷贝构造函数把 result 复制给调用者的对象，result 随即析构。
    // 正因为拷贝构造函数做了深拷贝，两块内存互不干扰，析构时不会重复释放。
    return result;
}

// 长度不一致时按较短的长度计算，并输出提示信息（题目给定的格式）
int MyArray::commonSize(const MyArray &other) {
    if (N != other.N) {
        std::cout << "Warning: different sizes (" << N << " vs " << other.N
                  << "), use the shorter one\n";
    }
    return (N < other.N) ? N : other.N;
}

MyArray MyArray::add(const MyArray &other) {
    const int n = commonSize(other);
    MyArray result(n);
    for (int i = 0; i < n; ++i)
        result.p[i] = p[i] + other.p[i];
    return result;
}

MyArray MyArray::subtract(const MyArray &other) {
    const int n = commonSize(other);
    MyArray result(n);
    for (int i = 0; i < n; ++i)
        result.p[i] = p[i] - other.p[i];
    return result;
}

MyArray MyArray::multiply(const MyArray &other) {
    const int n = commonSize(other);
    MyArray result(n);
    for (int i = 0; i < n; ++i)
        result.p[i] = p[i] * other.p[i];
    return result;
}

// 除法：两个 int 相除是整数除法（如 9 / 4 == 2），商的小数部分被丢弃。
// 除数元素为 0 时该位置结果记为 0，并给出提示（绝不真的去除，否则崩溃）。
MyArray MyArray::divide(const MyArray &other) {
    const int n = commonSize(other);
    MyArray result(n);

    for (int i = 0; i < n; ++i) {
        if (other.p[i] == 0) {
            std::cout << "Warning: divide by zero at index " << i
                      << ", result set to 0\n";
            result.p[i] = 0;
        } else {
            result.p[i] = p[i] / other.p[i];
        }
    }
    return result;
}
