// ============================================================
//  任务一：日期类 Date
//  第 3 章 类和对象 · 实验任务
//
//  题目：设计一个日期类 Date，用类对象表示公历日期，并能计算该日期是星期几。
//
//  本文件包含三个部分：
//      1. Date 类的声明：数据成员私有、接口公开 —— 体现“封装”；
//      2. Date 类成员函数的实现：构造函数、合法性校验、读写接口、
//         输出函数与星期计算；
//      3. main 函数：读入一个日期，输出该日期及其对应的星期，
//         并演示提高要求中的 isLeapYear() 与 nextDay()。
//
//  编译（MSVC）：cl /nologo /EHsc /utf-8 /W4 /std:c++14 /Fe:Date.exe Date.cpp
//  编译（GCC） ：g++ -std=c++11 -Wall -Wextra -o Date Date.cpp
// ============================================================

#include <cstdio>      // std::snprintf：把日期格式化成字符串，用于提示信息
#include <iomanip>     // std::setw / std::setfill：格式化为 YYYY-MM-DD
#include <iostream>
#include <string>

#ifdef _WIN32
// windows.h 会把 min / max 定义成宏，与 C++ 标准库的同名函数冲突，故先屏蔽它们
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#endif

// MSVC 默认按系统代码页（中文 Windows 为 GBK）解释窄字符串字面量，而本文件是
// UTF-8 编码，这里强制字面量也按 UTF-8 编码，避免“星期二”等中文显示为乱码；
// GCC / Clang 会忽略该指示。
#if defined(_MSC_VER)
#  pragma execution_character_set("utf-8")
#endif

namespace {

// 星期名称表：下标 0~6 依次对应星期日、星期一、……、星期六
const char *const WEEKDAY_NAMES[7] = {
    "星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六"
};

// 日期范围为公历 1 年 1 月 1 日 ~ 9999 年 12 月 31 日（YYYY-MM-DD 恰好四位年份）
const int MIN_YEAR = 1;
const int MAX_YEAR = 9999;

// 把 (y, m, d) 拼成 "YYYY-MM-DD" 文本，用于错误提示
std::string dateToText(int y, int m, int d) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", y, m, d);
    return std::string(buffer);
}

// Windows 控制台默认代码页是 GBK(936)，而源文件是 UTF-8，
// 这里把输入、输出代码页都切换为 UTF-8；非 Windows 平台终端本身就是 UTF-8。
void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

} // namespace

// ============================================================
//  一、Date 类的声明
// ============================================================
class Date {
private:
    // 私有数据成员：外部无法直接访问，只能通过公有成员函数读写 —— 封装
    int year;      // 年份
    int month;     // 月份 1~12
    int day;       // 日 1~31（随月份、闰年变化）

    // 私有静态成员函数：与具体对象无关的公共校验逻辑，放在类内部复用
    static bool isLeap(int y);                 // 判断 y 年是否为闰年
    static int  daysInMonth(int y, int m);     // 返回 y 年 m 月的天数
    static bool isValid(int y, int m, int d);  // 判断三元组是否为合法日期

    // 私有辅助：校验通过才写入，否则给出提示；返回是否写入成功。
    // field 用于说明是哪一个字段的写入被拒绝。
    bool validateAndSet(int y, int m, int d, const char *field);

    // 私有辅助：把对象置为默认日期 1900-01-01（非法输入时使用）
    void reset();

public:
    // 构造函数：带默认参数，同时充当“默认构造函数”
    Date(int y = 1900, int m = 1, int d = 1);

    // 初始化成员函数：手工初始化一个已经存在的对象
    void Init(int y, int m, int d);

    // 读接口
    int getYear();
    int getMonth();
    int getDay();

    // 写接口：写入前校验合法性，非法值不予写入
    void setYear(int y);
    void setMonth(int m);
    void setDay(int d);

    // 输出函数：按 YYYY-MM-DD 格式输出
    void display();

    // 星期计算：返回 0~6，依次对应星期日、星期一、……、星期六
    int calWeekday();

    // ---------- 提高要求（选做） ----------
    bool isLeapYear();      // 本日期所在的年份是否为闰年
    void nextDay();         // 把日期推进到“明天”（处理月末、年末、闰年 2 月）
};

// ============================================================
//  二、Date 类成员函数的实现
// ============================================================

// ---------- 私有静态成员函数 ----------

// 闰年判定：能被 4 整除且不能被 100 整除，或者能被 400 整除
bool Date::isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// 返回 y 年 m 月的天数；m 非法时返回 0
int Date::daysInMonth(int y, int m) {
    // 下标 0 占位不用，下标 1~12 对应 1~12 月；2 月先按平年 28 天处理
    static const int DAYS[13] = { 0,
                                  31, 28, 31, 30, 31, 30,
                                  31, 31, 30, 31, 30, 31 };

    if (m < 1 || m > 12)
        return 0;
    if (m == 2 && isLeap(y))
        return 29;          // 闰年 2 月为 29 天
    return DAYS[m];
}

// 日期合法性校验：年、月、日越界，或该月没有这一天，都判为非法
bool Date::isValid(int y, int m, int d) {
    if (y < MIN_YEAR || y > MAX_YEAR)   // 年份越界
        return false;
    if (m < 1 || m > 12)                // 月份越界
        return false;
    if (d < 1 || d > daysInMonth(y, m)) // 日越界（含 2 月 29/30/31 的区分）
        return false;
    return true;
}

// 校验通过才写入；失败时提示是哪个字段未被修改
bool Date::validateAndSet(int y, int m, int d, const char *field) {
    if (!isValid(y, m, d)) {
        std::cout << "Error: " << dateToText(y, m, d)
                  << " is not a valid date, " << field << " unchanged\n";
        return false;
    }
    year  = y;
    month = m;
    day   = d;
    return true;
}

// 置为默认日期，保证对象随后始终处于“合法状态”
void Date::reset() {
    year  = 1900;
    month = 1;
    day   = 1;
}

// ---------- 构造函数与初始化成员函数 ----------

// 构造函数：先用初始化列表初始化三个数据成员，再在函数体内做合法性校验。
// 初始化列表的执行时机早于函数体，属于“真正的初始化”；
// 而函数体里的赋值是“先构造、后赋值”，两者对内置类型差别不大，
// 但对类类型成员（如 string）会多一次默认构造 + 赋值，效率更低。
Date::Date(int y, int m, int d) : year(y), month(m), day(d) {
    if (!isValid(year, month, day)) {
        std::cout << "Error: " << dateToText(year, month, day)
                  << " is not a valid date, reset to 1900-01-01\n";
        reset();
    }
}

// 初始化成员函数：对象在创建时并没有被自动初始化，只能靠手工调用本函数。
// 与构造函数的对比：构造函数由编译器在“创建对象时自动调用”，不可能被漏掉；
// 而 Init 必须由程序员显式调用，一旦忘记，对象里就是未初始化的垃圾值。
void Date::Init(int y, int m, int d) {
    if (!isValid(y, m, d)) {
        std::cout << "Error: " << dateToText(y, m, d)
                  << " is not a valid date, reset to 1900-01-01\n";
        reset();
        return;
    }
    year  = y;
    month = m;
    day   = d;
}

// ---------- 读接口 ----------

int Date::getYear() {
    return year;
}

int Date::getMonth() {
    return month;
}

int Date::getDay() {
    return day;
}

// ---------- 写接口 ----------

// 写入年份时必须整体校验：例如 2024-02-29 改成 2023 年就不再合法，
// 所以不能只判断“年份是否越界”，而要校验修改后的整个日期。
void Date::setYear(int y) {
    validateAndSet(y, month, day, "year");
}

void Date::setMonth(int m) {
    validateAndSet(year, m, day, "month");
}

void Date::setDay(int d) {
    validateAndSet(year, month, d, "day");
}

// ---------- 输出与星期计算 ----------

// 按 YYYY-MM-DD 格式输出（setw 只作用于紧随其后的一个输出项）
void Date::display() {
    std::cout << std::setfill('0')
              << std::setw(4) << year << '-'
              << std::setw(2) << month << '-'
              << std::setw(2) << day
              << std::setfill(' ');      // 恢复默认填充字符，避免影响后续输出
}

// 基姆拉尔森（Kim Larsen）公式：
//   Weekday = (d + 2m + 3(m+1)/5 + y + y/4 - y/100 + y/400 + 1) % 7
// 1 月、2 月分别视为上一年的 13 月、14 月，所以计算前要先做月份转换。
// 公式中的除法是整数除法，结果对 7 取余，0 对应星期日。
int Date::calWeekday() {
    int y = year;
    int m = month;

    if (m == 1 || m == 2) {     // 1 月 → 上年 13 月；2 月 → 上年 14 月
        m += 12;
        y -= 1;
    }

    const int w = (day + 2 * m + 3 * (m + 1) / 5
                   + y + y / 4 - y / 100 + y / 400 + 1) % 7;
    return (w % 7 + 7) % 7;     // 双重取余：保证结果落在 0~6（防止负数）
}

// ---------- 提高要求（选做） ----------

bool Date::isLeapYear() {
    return isLeap(year);
}

// 推算“明日日期”：先判断本月是否还有下一天，
// 再处理“月末 → 下月 1 日”与“年末 → 下一年 1 月 1 日”的进位。
void Date::nextDay() {
    if (!isValid(year, month, day))     // 兜底：对象若处于非法状态，先恢复默认日期
        reset();

    if (day < daysInMonth(year, month)) {
        ++day;                          // 情况 1：还不到月末，日加 1 即可
    } else if (month < 12) {
        day = 1;                        // 情况 2：月末且不是年末，进入下月 1 日
        ++month;
    } else {
        day   = 1;                      // 情况 3：年末，进入下一年 1 月 1 日
        month = 1;
        if (year < MAX_YEAR)
            ++year;
        else
            std::cout << "Warning: 9999-12-31 is the last supported date, "
                         "year not increased\n";
    }
}

// ============================================================
//  三、主程序
// ============================================================
int main() {
    enableUtf8Console();

    int y = 0, m = 0, d = 0;
    std::cout << "Input date (year month day): ";
    if (!(std::cin >> y >> m >> d)) {
        std::cout << "Error: invalid input, three integers expected\n";
        return 1;
    }

    Date date(y, m, d);         // 对象创建 → 构造函数自动调用并完成合法性校验

    // ---------- 题目要求的输出 ----------
    std::cout << "Date: ";
    date.display();
    std::cout << '\n';
    std::cout << "Weekday: " << WEEKDAY_NAMES[date.calWeekday()] << '\n';

    // ---------- 提高要求（选做）演示 ----------
    std::cout << "\n-------- Extended part (optional) --------\n";

    // 1) 闰年判断
    std::cout << date.getYear() << " is a leap year? "
              << (date.isLeapYear() ? "Yes" : "No") << '\n';

    // 2) 明日日期：在副本上推进，不破坏原对象
    Date next = date;           // 拷贝初始化：调用默认的拷贝构造函数
    next.nextDay();
    std::cout << "Next day: ";
    next.display();
    std::cout << " (" << WEEKDAY_NAMES[next.calWeekday()] << ")\n";

    // 3) 写接口的合法性校验：非法值不予写入，并给出提示
    Date copy = date;           // 在副本上演示，保证原对象不被影响
    std::cout << "Try setMonth(13) on a copy:\n";
    copy.setMonth(13);          // 月份越界 → 拒绝写入
    std::cout << "  Date: ";
    copy.display();
    std::cout << "  (month unchanged)\n";

    Date april(2026, 4, 30);    // 4 月只有 30 天，没有 31 日
    std::cout << "Try setDay(31) on 2026-04-30:\n";
    april.setDay(31);           // 该月没有 31 日 → 拒绝写入
    std::cout << "  Date: ";
    april.display();
    std::cout << "  (day unchanged)\n";

    return 0;
}
