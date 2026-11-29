// ============================================================
//  MyArray.h
//  任务三：动态整型数组类 MyArray —— 类的声明（头文件）
//
//  头文件中只写“声明”：类的数据成员与成员函数的原型，不写函数体。
//  函数的实现放在 MyArray.cpp 中，主程序 main.cpp 通过
//  #include "MyArray.h" 使用该类的接口。
//
//  为什么要防止头文件被重复包含？
//      一个类在同一编译单元里只能被定义一次。若 main.cpp 先 #include "MyArray.h"，
//      又通过别的头文件间接包含了它，编译器就会看到两份类定义而报错
//      （“重复定义”）。#ifndef / #define / #endif 这一对“包含守卫”保证
//      头文件的内容在同一个编译单元里最多只展开一次。
// ============================================================

#ifndef MYARRAY_H          // 若 MYARRAY_H 未定义，则进入下面的内容
#define MYARRAY_H          // 立即定义它，下次再包含时就会被 #ifndef 挡在外面

class MyArray {
public:
    // ---------- 构造函数族与析构函数 ----------
    MyArray();                                      // 默认构造函数：空数组
    MyArray(int n, int value = 0);                  // n 个元素，全部初始化为 value
    MyArray(const MyArray &other);                  // 拷贝构造函数：必须深拷贝
    ~MyArray();                                     // 析构函数：delete[] 释放空间

    // ---------- 基本操作 ----------
    int  size();                                    // 元素个数
    int  get(int index);                            // 读取下标 index 处的元素
    void set(int index, int value);                 // 写入下标 index 处的元素
    void display();                                 // 按 {a, b, c} 格式输出

    // ---------- 数组合并与四则运算（均返回新对象） ----------
    MyArray merge(const MyArray &other);            // 本对象在前，other 在后
    MyArray add(const MyArray &other);              // 按元素相加
    MyArray subtract(const MyArray &other);         // 按元素相减
    MyArray multiply(const MyArray &other);         // 按元素相乘
    MyArray divide(const MyArray &other);           // 按元素相除（整数除法）

private:
    int *p;                                         // 指向动态数组首地址
    int  N;                                         // 元素个数

    // 私有辅助函数：下标是否合法
    bool isValidIndex(int index);

    // 私有辅助函数：返回两个数组长度的较小值；
    // 长度不一致时按题目要求输出提示信息。
    int commonSize(const MyArray &other);
};

#endif // MYARRAY_H
