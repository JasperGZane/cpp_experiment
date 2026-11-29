// ============================================================
//  main.cpp
//  任务三：动态整型数组类 MyArray —— 测试主程序
//
//  本文件只通过 #include "MyArray.h" 使用类的接口，
//  看不到（也不需要看到）成员函数的具体实现，
//  这正是“声明与实现分离”的多文件工程的价值。
//
//  编译（MSVC）：cl /nologo /EHsc /utf-8 /W4 /std:c++14
//                /Fe:MyArrayDemo.exe MyArray.cpp main.cpp
//  编译（GCC） ：g++ -std=c++11 -Wall -Wextra -o MyArrayDemo MyArray.cpp main.cpp
// ============================================================

#include "MyArray.h"

#include <iostream>

#ifdef _WIN32
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#endif

namespace {

// 按 "label = {a, b, c}" 的格式输出一个数组对象。
// 注意形参必须是引用：若写成值传递 MyArray arr，实参会被“拷贝构造”一份，
// 白白多做一次深拷贝；用引用既不拷贝，也不会修改实参。
void show(const char *label, MyArray &arr) {
    std::cout << label << " = ";
    arr.display();
    std::cout << '\n';
}

void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

} // namespace

int main() {
    enableUtf8Console();

    // ========================================================
    //  一、题目要求的运行示例
    // ========================================================
    MyArray A(3);                   // 带默认参数的构造函数：3 个元素，初值 0
    A.set(0, 6);
    A.set(1, 8);
    A.set(2, 9);

    MyArray B(3);
    B.set(0, 3);
    B.set(1, 2);
    B.set(2, 4);

    show("A", A);
    show("B", B);

    // merge / add 等函数都以“返回新对象”的方式设计：
    // 创建结果对象、函数返回、初始化下面这些变量时都会调用拷贝构造函数，
    // 因此必须深拷贝，否则析构时重复释放会直接崩溃。
    MyArray merged = A.merge(B);
    show("A merge B", merged);

    MyArray sum = A.add(B);
    show("A + B", sum);

    MyArray diff = A.subtract(B);
    show("A - B", diff);

    MyArray product = A.multiply(B);
    show("A * B", product);

    MyArray quotient = A.divide(B);
    show("A / B", quotient);

    // ========================================================
    //  二、深拷贝验证：拷贝出来的对象与原对象互不影响
    //      （即题目提示中的 MyArray C = A;）
    // ========================================================
    std::cout << "\n-------- Deep copy test --------\n";
    MyArray clone = A;              // 拷贝初始化：调用拷贝构造函数
    show("clone = A", clone);

    clone.set(0, 100);              // 修改副本
    std::cout << "After clone.set(0, 100):\n";
    show("  clone", clone);
    show("  A    ", A);
    std::cout << "  -> A is unchanged, so the copy is deep\n";

    // ========================================================
    //  三、长度不一致：按较短的长度计算，并输出提示
    // ========================================================
    std::cout << "\n-------- Different sizes --------\n";
    MyArray C(3);
    C.set(0, 1);
    C.set(1, 2);
    C.set(2, 3);

    MyArray D(2);
    D.set(0, 4);
    D.set(1, 5);

    show("C", C);
    show("D", D);

    MyArray cPlusD = C.add(D);      // 只计算前 2 个元素
    show("C + D", cPlusD);

    // ========================================================
    //  四、除法：除数为 0 的位置结果记为 0，并给出提示
    // ========================================================
    std::cout << "\n-------- Division by zero --------\n";
    MyArray E(3);
    E.set(0, 10);
    E.set(1, 20);
    E.set(2, 30);

    MyArray F(3);
    F.set(0, 2);
    F.set(1, 0);                    // 该位置除数为 0
    F.set(2, 5);

    show("E", E);
    show("F", F);
    MyArray eDivF = E.divide(F);
    show("E / F", eDivF);

    // ========================================================
    //  五、下标越界检查
    // ========================================================
    std::cout << "\n-------- Bounds check --------\n";
    std::cout << "A.size() = " << A.size() << '\n';
    std::cout << "A.get(1) = " << A.get(1) << '\n';
    std::cout << "A.get(5) = " << A.get(5) << '\n';     // 越界：提示后返回 0
    A.set(-1, 7);                                       // 越界：提示后忽略本次写入
    show("A (after the rejected A.set(-1, 7))", A);

    // ========================================================
    //  六、构造函数族的对比
    // ========================================================
    std::cout << "\n-------- Constructors --------\n";
    MyArray empty;                  // 默认构造函数：空数组
    show("empty                 ", empty);

    MyArray fourSevens(4, 7);       // 4 个元素，全部初始化为 7
    show("fourSevens(4, 7)      ", fourSevens);

    MyArray fiveZeros(5);           // value 取默认值 0
    show("fiveZeros(5)          ", fiveZeros);

    // ========================================================
    //  main 返回时，所有局部对象按“后创建先析构”的顺序自动调用析构函数，
    //  每个析构函数都会执行 delete[]，因此不会发生内存泄漏。
    // ========================================================
    std::cout << "\nAll local MyArray objects are destroyed when main returns "
                 "(delete[] is called by the destructor)\n";
    return 0;
}
