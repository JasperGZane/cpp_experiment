// ============================================================
//  任务二：三角形类 Triangle
//  第 3 章 类和对象 · 实验任务
//
//  题目：设计一个三角形类 Triangle，由三条边长构造对象，并能判断其是否
//        构成三角形、计算周长、面积与三角形类型。
//
//  本文件包含三个部分：
//      1. Triangle 类的声明；
//      2. Triangle 类成员函数的实现（含海伦公式、浮点数比较、类型判断）；
//      3. main 函数：读入三条边长，输出边长、周长、面积与类型，
//         并演示提高要求中的等腰 / 等边判断与类型优先级。
//
//  编译（MSVC）：cl /nologo /EHsc /utf-8 /W4 /std:c++14
//                /Fe:Triangle.exe Triangle.cpp
//  编译（GCC） ：g++ -std=c++11 -Wall -Wextra -o Triangle Triangle.cpp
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
// 题目给定的接口形参与数据成员同名（如 void setSideA(double a)），
// 函数体内必须写成 this->a 才能访问成员——这正是 this 指针的典型用途。
// MSVC 在 /W4 级别会为此报 C4458（形参隐藏了类成员）警告，
// 属于有意为之，故局部屏蔽。
#  pragma warning(disable : 4458)
#endif

namespace {

// 浮点比较的容差。double 存在精度误差，判断“两个量是否相等”绝不能直接用 ==，
// 而应判断二者之差的绝对值是否小于一个足够小的数。
const double EPS = 1e-6;

// 交换两个 double。题目提示“先交换使最长边为 c”，这里提供一个内部辅助函数，
// 避免直接依赖 <algorithm> 中的 std::swap。
void swapValue(double &lhs, double &rhs) {
    const double temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

} // namespace

// ============================================================
//  一、Triangle 类的声明
// ============================================================
class Triangle {
private:
    double a;      // 边长 a
    double b;      // 边长 b
    double c;      // 边长 c

    // 私有辅助：取两条较短边平方和与最长边平方，用于按角分类。
    // 传入引用，把结果“带回”给调用者，避免返回多个值。
    void twoShortestSquares(double &sumOfSquares, double &longestSquare);

public:
    // 构造函数：三个参数都带默认值 1，因此也可当作默认构造函数使用
    Triangle(double a = 1, double b = 1, double c = 1);

    // 初始化成员函数：手工初始化一个已经存在的对象
    void Init(double a, double b, double c);

    // 构成判断
    bool isTriangle();

    // 读写接口
    double getSideA();
    double getSideB();
    double getSideC();
    void setSideA(double a);
    void setSideB(double b);
    void setSideC(double c);

    // 周长、面积
    double perimeter();
    double area();

    // 类型判断：0 不构成三角形，1 直角三角形，2 锐角三角形，3 钝角三角形
    int typeTriangle();

    // 输出函数
    void display();

    // ---------- 提高要求（选做） ----------
    bool isIsosceles();                     // 是否为等腰三角形
    bool isEquilateral();                   // 是否为等边三角形
    const char *typeName();                 // 类型的中文名称（供 display 使用）
};

// ============================================================
//  二、Triangle 类成员函数的实现
// ============================================================

// 构造函数：初始化列表完成初始化，函数体内只做数据校验。
// 边长必须为正数；非法值仍然存入对象
// （这样 isTriangle() 才能如实报告“不构成三角形”），
// 但会给出提示，方便定位错误的输入。
Triangle::Triangle(double a, double b, double c) : a(a), b(b), c(c) {
    if (a <= 0.0 || b <= 0.0 || c <= 0.0)
        std::cout << "Warning: side lengths must be positive\n";
}

void Triangle::Init(double a, double b, double c) {
    // 形参与数据成员同名，用 this 指针显式指明“给本对象的成员赋值”
    this->a = a;
    this->b = b;
    this->c = c;

    if (a <= 0.0 || b <= 0.0 || c <= 0.0)
        std::cout << "Warning: side lengths must be positive\n";
}

// 三条边均为正数，且任意两边之和大于第三边
bool Triangle::isTriangle() {
    if (a <= 0.0 || b <= 0.0 || c <= 0.0)
        return false;
    if (a + b <= c)
        return false;
    if (a + c <= b)
        return false;
    if (b + c <= a)
        return false;
    return true;
}

// ---------- 读写接口 ----------

double Triangle::getSideA() {
    return a;
}

double Triangle::getSideB() {
    return b;
}

double Triangle::getSideC() {
    return c;
}

// 写入前校验：边长必须为正数，非法值不予写入并给出提示
void Triangle::setSideA(double a) {
    if (a <= 0.0) {
        std::cout << "Error: side length must be positive, "
                  << "setSideA(" << a << ") ignored\n";
        return;
    }
    this->a = a;                 // 形参与成员同名，用 this 区分
}

void Triangle::setSideB(double b) {
    if (b <= 0.0) {
        std::cout << "Error: side length must be positive, "
                  << "setSideB(" << b << ") ignored\n";
        return;
    }
    this->b = b;
}

void Triangle::setSideC(double c) {
    if (c <= 0.0) {
        std::cout << "Error: side length must be positive, "
                  << "setSideC(" << c << ") ignored\n";
        return;
    }
    this->c = c;
}

// ---------- 周长与面积 ----------

// 周长：三边之和（只有构成三角形时才有几何意义，display 会先做判断）
double Triangle::perimeter() {
    return a + b + c;
}

// 面积：海伦公式 S = sqrt(p(p-a)(p-b)(p-c))，其中 p 为半周长。
// 若不构成三角形，提示错误并返回 0。
double Triangle::area() {
    if (!isTriangle()) {
        std::cout << "Error: cannot form a triangle\n";
        return 0.0;
    }

    const double p = (a + b + c) / 2.0;
    const double s = p * (p - a) * (p - b) * (p - c);

    // 极端情况下（例如三边几乎共线）s 可能因舍入误差变成极小的负数，
    // 此时 sqrt 会返回 NaN，故先把负数修正为 0。
    return (s > 0.0) ? std::sqrt(s) : 0.0;
}

// 取出“两条较短边的平方和”与“最长边的平方”。
// 题目提示：先确定最长边，再比较 a²+b² 与 c²，因此这里保证 c 是三者中最大的。
void Triangle::twoShortestSquares(double &sumOfSquares, double &longestSquare) {
    double x = a;      // 三个副本，排序时不会影响对象本身的数据
    double y = b;
    double z = c;

    if (x > z)
        swapValue(x, z);         // 保证 z 不小于 x
    if (y > z)
        swapValue(y, z);         // 再保证 z 不小于 y，此时 z 就是最长边

    sumOfSquares  = x * x + y * y;
    longestSquare = z * z;
}

// 类型判断的返回值约定：
//      0 不构成三角形      1 直角三角形
//      2 锐角三角形        3 钝角三角形
//   —— 提高要求扩展的取值 ——
//      4 等腰直角三角形    5 等腰锐角三角形
//      6 等腰钝角三角形    7 等边三角形
//
// 优先级（当类型重叠时，返回值取优先级高者）：
//      等边(7) > 等腰直角(4) > 等腰锐角(5) > 等腰钝角(6)
//              > 直角(1) / 锐角(2) / 钝角(3)
// 这样处理的理由：等边必定等腰且为锐角，等腰直角必定等腰且为直角，
// 若不规定优先级，同一个三角形就会对应多个返回值，调用者无法判断。
int Triangle::typeTriangle() {
    if (!isTriangle())
        return 0;                        // 优先级 0：根本不构成三角形

    double lhs = 0.0;                    // 两条较短边的平方和
    double rhs = 0.0;                    // 最长边的平方
    twoShortestSquares(lhs, rhs);

    // 按角分类：lhs > rhs 为锐角，lhs == rhs 为直角，lhs < rhs 为钝角。
    // 浮点数不能用 == 判断相等，题目提示改写为 |lhs - rhs| < 1e-6。
    // 为了让判断在边长较大时同样可靠，容差随 rhs 一起放大（相对误差思想）。
    const double tolerance = EPS * ((rhs > 1.0) ? rhs : 1.0);

    int angleType = 0;                   // 1 直角，2 锐角，3 钝角
    if (std::fabs(lhs - rhs) < tolerance)
        angleType = 1;
    else if (lhs > rhs)
        angleType = 2;
    else
        angleType = 3;

    // 提高要求：先判断更“特殊”的边长关系，再回落到按角分类
    if (isEquilateral())
        return 7;
    if (isIsosceles()) {
        if (angleType == 1)
            return 4;                    // 等腰直角三角形
        if (angleType == 2)
            return 5;                    // 等腰锐角三角形
        return 6;                        // 等腰钝角三角形
    }
    return angleType;
}

// 是否为等腰三角形：任意两边长度相等（用容差比较浮点数）
bool Triangle::isIsosceles() {
    if (!isTriangle())
        return false;
    return std::fabs(a - b) < EPS || std::fabs(b - c) < EPS
        || std::fabs(a - c) < EPS;
}

// 是否为等边三角形：三边长度都相等
bool Triangle::isEquilateral() {
    if (!isTriangle())
        return false;
    return std::fabs(a - b) < EPS && std::fabs(b - c) < EPS;
}

// 类型的中文名称，与 typeTriangle() 的返回值一一对应
const char *Triangle::typeName() {
    switch (typeTriangle()) {
        case 1:  return "直角三角形";
        case 2:  return "锐角三角形";
        case 3:  return "钝角三角形";
        case 4:  return "等腰直角三角形";
        case 5:  return "等腰锐角三角形";
        case 6:  return "等腰钝角三角形";
        case 7:  return "等边三角形";
        default: return "不构成三角形";
    }
}

// 按题目要求的格式输出：边长、周长、面积与类型。
// 不构成三角形时只输出边长与错误提示。
void Triangle::display() {
    // 保存并设置输出格式：定点记数、保留两位小数
    const std::ios::fmtflags oldFlags = std::cout.flags();
    const std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Sides: " << a << ' ' << b << ' ' << c << '\n';

    if (!isTriangle()) {
        std::cout << "Error: cannot form a triangle\n";
    } else {
        std::cout << "Perimeter: " << perimeter() << '\n';
        // 此处一定构成三角形，area() 不会再打印错误信息
        std::cout << "Area: " << area() << '\n';
        std::cout << "Type: " << typeName() << '\n';
    }

    // 恢复原来的格式，避免影响调用者在 display 之后的输出
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

// ============================================================
//  三、主程序
// ============================================================
int main() {
    enableUtf8Console();

    double a = 0.0, b = 0.0, c = 0.0;
    std::cout << "Input three sides (a b c): ";
    if (!(std::cin >> a >> b >> c)) {
        std::cout << "Error: invalid input, three numbers expected\n";
        return 1;
    }

    Triangle tri(a, b, c);       // 对象创建 → 构造函数自动完成初始化与校验

    // ---------- 题目要求的输出 ----------
    tri.display();

    // ---------- 提高要求（选做）演示 ----------
    std::cout << "\n-------- Extended part (optional) --------\n";
    std::cout << "Type code of the input triangle: " << tri.typeTriangle() << '\n';
    std::cout << "isIsosceles() = " << (tri.isIsosceles() ? "Yes" : "No")
              << ", isEquilateral() = "
              << (tri.isEquilateral() ? "Yes" : "No") << '\n';

    // 用一组典型数据验证类型判断的优先级：
    // 等边 > 等腰直角 > 等腰（锐角/钝角）> 按角分类
    std::cout << "\nMore samples "
                 "(type priority: equilateral > isosceles > angle type):\n";

    Triangle equilateral(2.0, 2.0, 2.0);           // 等边（同时是锐角、等腰）
    Triangle isoRight(1.0, 1.0, 1.4142135623730951);  // 等腰直角 1²+1²=(√2)²
    Triangle isoAcute(5.0, 5.0, 6.0);                       // 等腰锐角
    Triangle isoObtuse(3.0, 3.0, 5.0);                      // 等腰钝角
    Triangle obtuse(2.0, 3.0, 4.0);                         // 一般钝角
    Triangle right(3.0, 4.0, 5.0);                          // 一般直角

    Triangle *samples[6] = { &equilateral, &isoRight, &isoAcute,
                             &isoObtuse, &obtuse, &right };
    const char *labels[6] = { "equilateral", "isosceles right", "isosceles acute",
                              "isosceles obtuse", "obtuse", "right" };

    for (int i = 0; i < 6; ++i) {
        std::cout << "  " << std::fixed << std::setprecision(2)
                  << samples[i]->getSideA() << ' '
                  << samples[i]->getSideB() << ' '
                  << samples[i]->getSideC() << "  --> "
                  << std::setw(16) << labels[i] << " : "
                  << samples[i]->typeName()
                  << " (type " << samples[i]->typeTriangle() << ")\n";
    }
    std::cout.unsetf(std::ios::floatfield);

    // 写接口的合法性校验：非法值不予写入
    std::cout << "Try setSideA(-3.0):\n";
    Triangle test = tri;         // 在副本上演示
    test.setSideA(-3.0);
    std::cout << "  ";
    test.display();
    std::cout << "  (side A unchanged)\n";

    return 0;
}
