// ============================================================
//  任务四：空间点类 Point（友元函数）
//  第 3 章 类和对象 · 实验任务
//
//  题目：设计一个空间点类 Point，表示三维空间中的一个点，并通过“友元函数”
//        实现任意两点之间的多种距离计算（欧氏距离、曼哈顿距离、切比雪夫距离）
//        以及中点坐标计算。
//
//  友元函数与成员函数的对比：
//      · 成员函数 double distanceTo(const Point &other) 只能“站在一个对象上”
//        调用（a.distanceTo(b)），当前对象由 this 指针隐式传入，
//        另一个点只能作为参数——两个对象地位并不对等；
//      · 友元函数不是类的成员，但它被授予了访问 Point 私有成员的权限，
//        因此可以写成 euclideanDistance(a, b)，两个参数地位完全对等，
//        更贴近数学表达习惯。
//
//  编译（MSVC）：cl /nologo /EHsc /utf-8 /W4 /std:c++14 /Fe:Point.exe Point.cpp
//  编译（GCC） ：g++ -std=c++11 -Wall -Wextra -o Point Point.cpp
// ============================================================

#include <cmath>       // std::sqrt / std::fabs
#include <iomanip>     // std::fixed / std::setprecision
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

#if defined(_MSC_VER)
#  pragma execution_character_set("utf-8")
// 题目给定的接口形参与数据成员同名（如 void setX(double x)），
// 函数体内必须写成 this->x 才能访问成员——这正是 this 指针的典型用途。
// MSVC 在 /W4 级别会为此报 C4458（形参隐藏了类成员）警告，
// 属于有意为之，故局部屏蔽。
#  pragma warning(disable : 4458)
#endif

namespace {

void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

} // namespace

// ============================================================
//  一、Point 类的声明
// ============================================================
class Point {
private:
    double x;      // x 坐标分量
    double y;      // y 坐标分量
    double z;      // z 坐标分量

public:
    // 构造函数：三个分量都带默认值，同时充当默认构造函数
    Point(double x = 0, double y = 0, double z = 0);

    // 初始化成员函数：手工初始化一个已经存在的对象
    void Init(double x, double y, double z);

    // 读接口
    double getX();
    double getY();
    double getZ();

    // 写接口
    void setX(double x);
    void setY(double y);
    void setZ(double z);

    // 输出函数：按 (x, y, z) 格式输出，各分量保留两位小数
    void display();

    // 成员函数版的距离：当前点到 other 的欧氏距离（与下面三个友元函数对照）
    double distanceTo(const Point &other);

    // ---------- 友元函数声明 ----------
    // friend 声明只是“授权”：告诉编译器这几个函数不是成员，
    // 但可以访问本类的私有成员。
    // 真正的函数定义写在类外（本文件下半部分），调用时也不需要任何对象。
    // 三种距离：欧氏距离 / 曼哈顿距离 / 切比雪夫距离
    friend double euclideanDistance(const Point &a, const Point &b);
    friend double manhattanDistance(const Point &a, const Point &b);
    friend double chebyshevDistance(const Point &a, const Point &b);
    friend Point  midpoint(const Point &a, const Point &b);            // 中点

    // ---------- 提高要求（选做）：重载友元函数 ----------
    // 只传一个点时，计算该点到原点的欧氏距离。
    // 这是函数重载：函数名相同、形参表不同，编译器按实参个数完成解析。
    friend double euclideanDistance(const Point &p);
};

// ============================================================
//  二、Point 成员函数的实现
// ============================================================

// 构造函数：初始化列表直接完成初始化。
// 注意形参与成员同名，但初始化列表中的括号内 a(x) 明确表示“用形参 x 初始化成员 x”，
// 不受同名影响；若在函数体内赋值，则必须写成 this->x = x。
Point::Point(double x, double y, double z) : x(x), y(y), z(z) {
}

// 初始化成员函数：这里故意用 this 指针来区分形参与数据成员。
// this 是编译器在每个非静态成员函数中隐含传入的指针，指向本次调用的对象。
void Point::Init(double x, double y, double z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

double Point::getX() {
    return x;
}

double Point::getY() {
    return y;
}

double Point::getZ() {
    return z;
}

void Point::setX(double x) {
    this->x = x;               // this->x 是成员，右侧的 x 是形参
}

void Point::setY(double y) {
    this->y = y;
}

void Point::setZ(double z) {
    this->z = z;
}

// 按 (x, y, z) 输出，各分量保留两位小数。
// 输出格式属于“流的状态”，用完必须恢复原状，
// 否则会把 fixed 等设置遗留给调用者，影响后续输出的格式。
void Point::display() {
    const std::ios::fmtflags oldFlags = std::cout.flags();
    const std::streamsize oldPrecision = std::cout.precision();

    std::cout << std::fixed << std::setprecision(2)
              << '(' << x << ", " << y << ", " << z << ')';

    std::cout.flags(oldFlags);              // 恢复原来的格式标志
    std::cout.precision(oldPrecision);      // 恢复原来的精度
}

// 成员函数版：this 指向当前点，另一个点由参数 other 传入。
// 函数体内直接写 x 等价于 this->x；为了强调这一点，这里显式写出 this->。
double Point::distanceTo(const Point &other) {
    const double dx = this->x - other.x;
    const double dy = this->y - other.y;
    const double dz = this->z - other.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// ============================================================
//  三、友元函数的定义（在类外，且不加 Point:: 限定）
// ============================================================

// 欧氏距离（直线距离）：dE = sqrt(dx² + dy² + dz²)
// 该函数不是 Point 的成员，却可以直接写 a.x、b.x，因为类内已用 friend 授权。
double euclideanDistance(const Point &a, const Point &b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    const double dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 曼哈顿距离（城市街区距离）：dM = |dx| + |dy| + |dz|
double manhattanDistance(const Point &a, const Point &b) {
    return std::fabs(a.x - b.x) + std::fabs(a.y - b.y) + std::fabs(a.z - b.z);
}

// 切比雪夫距离（棋盘距离）：dC = max(|dx|, |dy|, |dz|)
double chebyshevDistance(const Point &a, const Point &b) {
    double d = std::fabs(a.x - b.x);

    const double dy = std::fabs(a.y - b.y);
    if (dy > d)
        d = dy;

    const double dz = std::fabs(a.z - b.z);
    if (dz > d)
        d = dz;

    return d;
}

// 中点：返回一个新的 Point 对象。
// 返回类型是值而不是引用/指针——因为结果对象在函数内创建，
// 若返回局部对象的引用或指针，函数结束后它就被销毁了，调用者拿到的是野引用。
Point midpoint(const Point &a, const Point &b) {
    return Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0, (a.z + b.z) / 2.0);
}

// 提高要求：重载的友元函数，一个参数 —— 点到原点的欧氏距离
double euclideanDistance(const Point &p) {
    return std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
}

// ============================================================
//  四、主程序
// ============================================================
int main() {
    enableUtf8Console();

    double x1 = 0.0, y1 = 0.0, z1 = 0.0;
    double x2 = 0.0, y2 = 0.0, z2 = 0.0;

    std::cout << "Input point A (x y z): ";
    if (!(std::cin >> x1 >> y1 >> z1)) {
        std::cout << "Error: invalid input, three numbers expected\n";
        return 1;
    }
    std::cout << "Input point B (x y z): ";
    if (!(std::cin >> x2 >> y2 >> z2)) {
        std::cout << "Error: invalid input, three numbers expected\n";
        return 1;
    }

    Point a(x1, y1, z1);        // 对象创建 → 构造函数自动初始化
    Point b(x2, y2, z2);

    // ---------- 题目要求的输出 ----------
    std::cout << "A = ";
    a.display();
    std::cout << '\n';

    std::cout << "B = ";
    b.display();
    std::cout << '\n';

    // 统一按两位小数的定点格式输出
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Euclidean distance: " << euclideanDistance(a, b) << '\n';
    std::cout << "Manhattan distance: " << manhattanDistance(a, b) << '\n';
    std::cout << "Chebyshev distance: " << chebyshevDistance(a, b) << '\n';

    Point m = midpoint(a, b);   // 友元函数返回新的 Point 对象
    std::cout << "Midpoint: ";
    m.display();
    std::cout << '\n';

    // ---------- 对比：成员函数版距离 ----------
    std::cout << "\n-------- Member function vs friend function --------\n";
    std::cout << "a.distanceTo(b)          = " << a.distanceTo(b)
              << "   (member function, uses this)\n";
    std::cout << "euclideanDistance(a, b)  = " << euclideanDistance(a, b)
              << "   (friend function, two equal parameters)\n";

    // ---------- 提高要求（选做）：验证重载的解析结果 ----------
    std::cout << "\n-------- Overloaded friend function --------\n";
    std::cout << "euclideanDistance(b)     = " << euclideanDistance(b)
              << "   (1 argument  -> distance to the origin)\n";
    std::cout << "euclideanDistance(a)     = " << euclideanDistance(a)
              << "   (1 argument  -> distance to the origin)\n";

    // ---------- 读写接口与初始化成员函数 ----------
    std::cout << "\n-------- Getters, setters and Init --------\n";
    Point c;
    c.Init(1.0, 2.0, 3.0);      // 手工初始化已有对象
    std::cout << "c after Init(1, 2, 3): ";
    c.display();
    std::cout << '\n';

    c.setX(4.0);                // 写接口：this->x = 4.0
    std::cout << "c after setX(4.0):     ";
    c.display();
    std::cout << "   getX() = " << c.getX()
              << ", getY() = " << c.getY()
              << ", getZ() = " << c.getZ() << '\n';

    std::cout.unsetf(std::ios::floatfield);
    return 0;
}
