# 实验 3：类和对象编程实验（Date / Triangle / MyArray / Point）

本目录对应 [《第3章 实验任务-题目.md》](../第3章%20实验任务-题目.md)，把实验要求的四个子任务
全部实现、编译并实测通过。每个子任务都包含题目要求的全部功能，并额外完成了对应的
**提高要求（选做）**。

配套的实验报告已按课程模板撰写完成：[Word 版](../计工本2501%20202511160102%20江国正.docx)、
[PDF 版](../计工本2501%20202511160102%20江国正.pdf)（封面信息、实验过程、运行结果分析、
知识梳理总结与完整源码附录均已填写）。运行结果图片放在上层的 `报告素材/` 目录。

## 一、目录结构

```text
实验3/
├── README.md                     // 本文件：工程说明、设计要点、测试记录
├── CMakeLists.txt                // CMake 构建脚本（4 个可执行目标）
├── build_all.bat                 // Windows + MSVC 一键编译（自动定位工具链）
├── run_all.bat                   // 用题目示例输入依次运行四个程序
├── task1_Date/                   // 任务一：日期类 Date
│   ├── Date.cpp                  //   类的声明 + 成员函数实现 + main
│   ├── input1.txt                //   示例输入 2026 11 24
│   └── input2.txt                //   示例输入 2026 1 1
├── task2_Triangle/               // 任务二：三角形类 Triangle
│   ├── Triangle.cpp
│   ├── input1.txt                //   示例输入 3 4 5
│   └── input2.txt                //   示例输入 1 2 5
├── task3_MyArray/                // 任务三：动态数组类 MyArray（多文件工程）
│   ├── MyArray.h                 //   类声明（#ifndef / #define / #endif 防重复包含）
│   ├── MyArray.cpp               //   成员函数实现（#include "MyArray.h"）
│   └── main.cpp                  //   测试主程序（#include "MyArray.h"）
├── task4_Point/                  // 任务四：空间点类 Point（友元函数）
│   ├── Point.cpp
│   └── input1.txt                //   示例输入 0 0 0 / 3 4 12
├── build/                        // 编译输出（可删除，已加入 .gitignore）
└── results/                      // 实测运行输出存档（UTF-8 文本，可作为报告素材）
```

任务一、二、四题目只要求"设计一个类"，实现都集中在一个 `.cpp` 文件中，按"类声明 →
成员函数实现 → 主程序"三段组织；任务三明确要求多文件结构，因此拆成
`.h` / `.cpp` / `main.cpp` 三个文件。

## 二、编译与运行

### 方式 1：命令行一键编译（Windows + MSVC，已实测）

```bat
build_all.bat        :: 编译四个程序到 build\ 目录
run_all.bat          :: 用题目示例输入依次运行
```

`build_all.bat` 通过 `vswhere.exe` 自动定位 Visual Studio 的 C++ 工具链，
不需要先打开"开发者命令提示"。一个手工编译的例子：

```bat
cl /nologo /EHsc /utf-8 /W4 /std:c++14 /Fe:build\Date.exe task1_Date\Date.cpp
```

### 方式 2：CMake（已实测，Visual Studio 18 2026 / MSVC 19.51）

```bash
cmake -S . -B build_cmake -G "Visual Studio 18 2026" -A x64
cmake --build build_cmake --config Release
# 产物：build_cmake\Release\Date.exe / Triangle.exe / MyArrayDemo.exe / Point.exe
```

### 方式 3：g++ / clang++

```bash
g++ -std=c++11 -Wall -Wextra -o Date        task1_Date/Date.cpp
g++ -std=c++11 -Wall -Wextra -o Triangle    task2_Triangle/Triangle.cpp
g++ -std=c++11 -Wall -Wextra -o MyArrayDemo task3_MyArray/main.cpp task3_MyArray/MyArray.cpp
g++ -std=c++11 -Wall -Wextra -o Point       task4_Point/Point.cpp
```

### 方式 4：Visual Studio 图形界面

1. "创建新项目 → 控制台应用（C++）"，例如命名为 `Date`；
2. 删除自动生成的 `*.cpp`，把对应目录下的源文件"添加 → 现有项"进工程；
   任务三要把 `MyArray.h`、`MyArray.cpp`、`main.cpp` **三个文件**都加进去；
3. 在"项目属性 → C/C++ → 命令行 → 附加选项"中填入 `/utf-8`
   （源文件是 UTF-8 编码；本工程已同时写入 UTF-8 BOM，一般不加也能正确识别）；
4. `F5` 调试运行。运行输入重定向见 `input*.txt`。

### 运行输入说明

任务一、二、四从标准输入读取数据，可以直接键入，也可以重定向：

```bat
build\Date.exe < task1_Date\input1.txt
build\Point.exe < task4_Point\input1.txt
```

任务三的数据在 `main.cpp` 中按题目给出的示例固定给出，不需要输入。

## 三、四个子任务的实现要点

### 任务一：日期类 Date

| 题目要求 | 实现位置 | 说明 |
|---|---|---|
| 私有 `year/month/day` | `Date` 类私有段 | 外部只能经公有接口访问，体现封装 |
| 构造函数 `Date(int y=1900, int m=1, int d=1)` | `Date::Date` | **初始化列表** `: year(y), month(m), day(d)` 完成初始化，函数体内校验 |
| `void Init(int, int, int)` | `Date::Init` | 手工初始化，与构造函数对比 |
| 读接口 `getYear/getMonth/getDay` | 同上 | |
| 写接口 `setYear/setMonth/setDay` | 同上 | 校验**修改后的整个日期**，非法值不写入并提示 |
| `void display()` | `Date::display` | 输出 `YYYY-MM-DD`（`setw` + `setfill('0')`） |
| `int calWeekday()` | `Date::calWeekday` | 基姆拉尔森公式，返回 0~6 |
| 合法性校验 | `isLeap` / `daysInMonth` / `isValid`（私有静态成员函数） | 闰年规则 + 每月天数 |
| 提高要求 `isLeapYear()`、`nextDay()` | 同上 | 处理月末、年末、闰年 2 月进位 |

星期计算的实现：

```cpp
int Date::calWeekday() {
    int y = year, m = month;
    if (m == 1 || m == 2) { m += 12; y -= 1; }        // 1 月→上年 13 月，2 月→上年 14 月
    const int w = (day + 2*m + 3*(m+1)/5 + y + y/4 - y/100 + y/400 + 1) % 7;
    return (w % 7 + 7) % 7;                            // 保证落在 0~6，0 为星期日
}
```

### 任务二：三角形类 Triangle

| 题目要求 | 实现位置 | 说明 |
|---|---|---|
| 私有 `a,b,c` | `Triangle` 私有段 | |
| 构造函数 `Triangle(double=1, double=1, double=1)` | `Triangle::Triangle` | 初始化列表 + 边长正数校验 |
| `Init` | `Triangle::Init` | 用 `this->a = a` 区分同名形参与成员 |
| `bool isTriangle()` | 同上 | 三边为正 **且** 任意两边之和大于第三边 |
| 读写接口 | 同上 | 写接口拒绝非正数并提示 |
| `double perimeter()` | 同上 | `a + b + c` |
| `double area()` | 同上 | 海伦公式；不构成三角形时提示并返回 0 |
| `int typeTriangle()` | 同上 | 先定最长边，再比较 `a²+b²` 与 `c²` |
| `void display()` | 同上 | 边长 / 周长 / 面积 / 类型 |
| 提高要求：等腰、等边与优先级 | `isIsosceles` / `isEquilateral` / `typeName` | 见下表 |

`typeTriangle()` 的返回值约定（**提高要求把等腰 / 等边也纳入返回值**）：

| 返回值 | 含义 | 说明 |
|:---:|---|---|
| 0 | 不构成三角形 | 优先级最低的判断，最先返回 |
| 1 | 直角三角形 | 三边互不相等且 `a²+b² = c²` |
| 2 | 锐角三角形 | `a²+b² > c²` |
| 3 | 钝角三角形 | `a²+b² < c²` |
| 4 | 等腰直角三角形 | 等腰且为直角 |
| 5 | 等腰锐角三角形 | 等腰且为锐角 |
| 6 | 等腰钝角三角形 | 等腰且为钝角 |
| 7 | 等边三角形 | 三边相等（同时也是等腰、锐角） |

**优先级**：等边(7) > 等腰直角(4) > 等腰锐角(5) > 等腰钝角(6) > 直角(1)/锐角(2)/钝角(3)。
理由：等边必定等腰且为锐角，等腰直角必定等腰且为直角，若不规定优先级，
同一个三角形就会对应多个返回值，调用者无法判断。题目示例 `3 4 5`
三边互不相等，返回 1，输出仍是"直角三角形"，与示例完全一致。

浮点比较一律用 `fabs(lhs - rhs) < eps`，绝不使用 `==`：

```cpp
const double tolerance = EPS * ((rhs > 1.0) ? rhs : 1.0);   // 绝对容差按量级放大
if (std::fabs(lhs - rhs) < tolerance)  angleType = 1;       // 直角
else if (lhs > rhs)                    angleType = 2;       // 锐角
else                                   angleType = 3;       // 钝角
```

### 任务三：动态整型数组类 MyArray（多文件）

| 题目要求 | 实现位置 | 说明 |
|---|---|---|
| `int *p`、`int N` | `MyArray.h` 私有段 | |
| 默认构造 `MyArray()` | `MyArray.cpp` | `p = nullptr, N = 0` |
| `MyArray(int n, int value = 0)` | 同上 | `new int[n]` + 全部初始化为 `value` |
| 拷贝构造 `MyArray(const MyArray &)` | 同上 | **深拷贝**：重新 `new int[N]` 再逐元素复制 |
| 析构 `~MyArray()` | 同上 | `delete[]`，并把 `p` 置 `nullptr`、`N` 置 0 |
| `size / get / set / display` | 同上 | 越界检查；空数组输出 `{}` |
| `merge` | 同上 | 本对象在前、`other` 在后，长度相加 |
| `add / subtract / multiply / divide` | 同上 | 长度不一致按较短者计算并提示；除数为 0 记 0 并提示 |
| 多文件结构 | `MyArray.h` / `MyArray.cpp` / `main.cpp` | 头文件用 `#ifndef` 守卫 |

深拷贝是本题的关键，核心代码：

```cpp
MyArray::MyArray(const MyArray &other) : p(nullptr), N(0) {
    if (other.N <= 0 || other.p == nullptr) return;   // 源对象是空数组
    N = other.N;
    p = new int[N];                                   // 关键：自己申请一块新内存
    for (int i = 0; i < N; ++i) p[i] = other.p[i];    // 复制“值”，而不是指针
}
```

如果把拷贝构造写成 `p = other.p;`（浅拷贝），则 `A.merge(B)`、`A.add(B)` 这类
"返回新对象"的函数一执行完就会崩溃：函数内构造的临时对象析构时 `delete[]` 了一次，
调用者持有的对象析构时又 `delete[]` 同一块内存——重复释放（double free）。

> **注意**：本题按第 3 章的要求只实现了拷贝构造函数，没有实现赋值运算符
> `operator=`（运算符重载属于后续章节内容）。默认的赋值运算符仍然只做浅拷贝，
> 因此测试代码中一律使用**拷贝初始化**（`MyArray m = A.merge(B);`），
> 不使用 `m = A.merge(B);` 这种赋值形式。若要支持赋值，需自行实现深拷贝的
> `operator=`。

### 任务四：空间点类 Point（友元函数）

| 题目要求 | 实现位置 | 说明 |
|---|---|---|
| 私有 `x,y,z` | `Point` 私有段 | |
| `Point(double=0, double=0, double=0)` | `Point::Point` | 初始化列表 |
| `Init` / 读写接口 | 同上 | `Init`、`setX` 用 `this->` 区分同名形参 |
| `display()` | 同上 | `(x, y, z)`，各分量两位小数 |
| 成员函数 `distanceTo(const Point&)` | 同上 | 通过 `this` 访问当前点 |
| 友元 `euclideanDistance(a, b)` | 类外定义 | 欧氏距离 |
| 友元 `manhattanDistance(a, b)` | 类外定义 | 曼哈顿距离 |
| 友元 `chebyshevDistance(a, b)` | 类外定义 | 切比雪夫距离 |
| 友元 `midpoint(a, b)` | 类外定义 | 返回新的 `Point` 对象（不可返回局部对象引用） |
| 提高要求：重载 `euclideanDistance(const Point&)` | 类外定义 | 点到原点的距离，与两参数版本构成重载 |

友元函数在类内**只声明**、在类外**定义**，定义时不加 `Point::` 限定：

```cpp
// 类内：friend double euclideanDistance(const Point &a, const Point &b);
double euclideanDistance(const Point &a, const Point &b) {   // 类外，无 Point::
    const double dx = a.x - b.x;      // 直接访问私有成员，靠 friend 授权
    const double dy = a.y - b.y;
    const double dz = a.z - b.z;
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}
```

成员函数与友元函数的对比：

| | 成员函数 `a.distanceTo(b)` | 友元函数 `euclideanDistance(a, b)` |
|---|---|---|
| 是否属于类 | 是 | 不是（普通全局函数） |
| 当前对象 | 由 `this` 隐式传入 | 没有隐式的当前对象 |
| 参数个数 | 只传入另一个点 | 两个点都要传入，地位对等 |
| 访问私有成员 | 直接访问 | 依靠类内的 `friend` 授权 |
| 调用形式 | `a.distanceTo(b)` | `euclideanDistance(a, b)`，更贴近数学表达 |

## 四、运行结果（与题目示例逐行对照）

### 任务一：`2026 11 24`

```text
Input date (year month day): Date: 2026-11-24
Weekday: 星期二

-------- Extended part (optional) --------
2026 is a leap year? No
Next day: 2026-11-25 (星期三)
Try setMonth(13) on a copy:
Error: 2026-13-24 is not a valid date, month unchanged
  Date: 2026-11-24  (month unchanged)
Try setDay(31) on 2026-04-30:
Error: 2026-04-31 is not a valid date, day unchanged
  Date: 2026-04-30  (day unchanged)
```

题目要求的输出 `Date: 2026-11-24` / `Weekday: 星期二` **完全一致**；
`-------- Extended part --------` 之后为选做的提高要求演示。

`2026 1 1` → `Date: 2026-01-01` / `Weekday: 星期四`，同样与示例 2 一致。

### 任务二：`3 4 5`

```text
Input three sides (a b c): Sides: 3.00 4.00 5.00
Perimeter: 12.00
Area: 6.00
Type: 直角三角形
```

`1 2 5`（不构成三角形）：

```text
Input three sides (a b c): Sides: 1.00 2.00 5.00
Error: cannot form a triangle
```

两例均与题目示例完全一致。

### 任务三

```text
A = {6, 8, 9}
B = {3, 2, 4}
A merge B = {6, 8, 9, 3, 2, 4}
A + B = {9, 10, 13}
A - B = {3, 6, 5}
A * B = {18, 16, 36}
A / B = {2, 4, 2}
```

与题目运行示例逐行一致（`9 / 4` 为整数除法，得 2）。长度不一致的示例：

```text
C = {1, 2, 3}
D = {4, 5}
Warning: different sizes (3 vs 2), use the shorter one
C + D = {5, 7}
```

深拷贝验证（`clone = A` 后修改 `clone`，`A` 不受影响）：

```text
clone = A = {6, 8, 9}
After clone.set(0, 100):
  clone = {100, 8, 9}
  A     = {6, 8, 9}
  -> A is unchanged, so the copy is deep
```

### 任务四：`A(0 0 0)`、`B(3 4 12)`

```text
A = (0.00, 0.00, 0.00)
B = (3.00, 4.00, 12.00)
Euclidean distance: 13.00
Manhattan distance: 19.00
Chebyshev distance: 12.00
Midpoint: (1.50, 2.00, 6.00)
```

与题目示例完全一致（`sqrt(9+16+144) = 13`，`3+4+12 = 19`，`max(3,4,12) = 12`）。

完整的实测输出存档在 `results/` 目录：

| 文件 | 内容 |
|---|---|
| `results/build_log.txt` | `build_all.bat` 的完整编译输出（四个程序，零警告） |
| `results/task1_sample1.txt` | 任务一示例 1（2026-11-24） |
| `results/task1_sample2.txt` | 任务一示例 2（2026-01-01） |
| `results/task1_invalid.txt` | 任务一非法日期（2026-02-30 → 1900-01-01） |
| `results/task2_sample1.txt` | 任务二示例 1（3 4 5） |
| `results/task2_sample2.txt` | 任务二示例 2（1 2 5） |
| `results/task3_output.txt` | 任务三全部测试输出 |
| `results/task4_sample1.txt` | 任务四示例输出 |

## 五、关键设计与易错点（可直接用于实验报告）

1. **构造函数 vs `Init()`**：构造函数由编译器在**创建对象时自动调用**，不可能被漏掉；
   `Init()` 只是普通的成员函数，必须显式调用，一旦忘记，对象里就是未初始化的垃圾值。
   例如 `Date d;` 一定得到 1900-01-01，而 `Date d; /* 忘记 Init */` 不会。
2. **初始化列表的意义**：`Date::Date(...) : year(y), ...` 是"真正的初始化"；
   若写在函数体里 `year = y;`，对内置类型差别不大，但对类类型成员会多一次
   "默认构造 + 赋值"的开销。
3. **`this` 指针**：形参与数据成员同名时（如 `void setSideA(double a)`），
   函数体内直接写 `a` 用的是形参，必须写 `this->a` 才能访问成员。
   MSVC 在 `/W4` 下会为此报 C4458 警告，本工程用
   `#pragma warning(disable : 4458)` 局部屏蔽并加了说明——这是**有意为之**的写法。
4. **深拷贝与浅拷贝**：见任务三说明。判断标准是"两个对象是否各自持有一块内存"。
   拷贝构造函数必须 `new` 一块新内存再逐值复制，否则析构时重复释放。
5. **友元函数**：`friend` 声明只是"授权"，函数本身仍是全局函数；
   在类外定义时**不能**加 `Point::` 限定，否则会变成另一个（不存在的）成员函数。
6. **浮点比较**：`double` 不能用 `==`；本工程用 `fabs(x - y) < 1e-6`，
   并在 `typeTriangle()` 中按 `c²` 的量级放宽容差，使大边长三角形也能正确判定直角。
7. **流格式状态的保存与恢复**：`display()` 内部会把流改成 `fixed` + 两位小数，
   返回前必须恢复原来的格式标志和精度，否则会"污染"调用者的后续输出。
   （调试时曾出现"距离显示成 13 而不是 13.00"，原因就是流状态没有恢复。）
8. **多文件工程**：头文件只放声明，`.cpp` 放实现；头文件用
   `#ifndef / #define / #endif` 防止重复包含。

## 六、测试用例与结果

| 编号 | 任务 | 输入 / 操作 | 预期 | 实测 |
|:---:|---|---|---|---|
| 1 | 一 | `2026 11 24` | `Date: 2026-11-24`、`星期二` | 通过 |
| 2 | 一 | `2026 1 1` | `Date: 2026-01-01`、`星期四` | 通过 |
| 3 | 一 | `2024 2 29` | 闰日合法，`星期四`；明日 `2024-03-01` | 通过 |
| 4 | 一 | `2023 2 29` | 非法 → 重置为 `1900-01-01` | 通过 |
| 5 | 一 | `2026 2 30` | 非法 → 重置为 `1900-01-01` | 通过 |
| 6 | 一 | `2026 12 31` | 明日 `2027-01-01`（跨年进位） | 通过 |
| 7 | 一 | `setMonth(13)` / 对 4 月 `setDay(31)` | 拒绝写入并提示，原值不变 | 通过 |
| 8 | 二 | `3 4 5` | 周长 12、面积 6、直角三角形 | 通过 |
| 9 | 二 | `1 2 5` | `Error: cannot form a triangle` | 通过 |
| 10 | 二 | `2 2 2` | 等边三角形（type 7） | 通过 |
| 11 | 二 | `1 1 √2` | 等腰直角三角形（type 4） | 通过 |
| 12 | 二 | `5 5 6` / `3 3 5` | 等腰锐角(5) / 等腰钝角(6) | 通过 |
| 13 | 二 | `0 1 1` | 提示边长必须为正，并判为不构成三角形 | 通过 |
| 14 | 三 | 示例 A、B | 合并与四则运算与示例一致 | 通过 |
| 15 | 三 | `clone = A` 后 `clone.set(0, 100)` | A 仍为 `{6, 8, 9}`（深拷贝） | 通过 |
| 16 | 三 | C(3) 与 D(2) 相加 | 提示长度不同，按 2 个元素计算 | 通过 |
| 17 | 三 | 除数为 0 | 该位置记 0 并提示 | 通过 |
| 18 | 三 | `get(5)`、`set(-1, 7)` | 提示越界并忽略 | 通过 |
| 19 | 三 | `MyArray empty;` / `MyArray(4, 7)` / `MyArray(5)` | `{}` / `{7, 7, 7, 7}` / `{0, 0, 0, 0, 0}` | 通过 |
| 20 | 四 | `A(0,0,0)`、`B(3,4,12)` | 13.00 / 19.00 / 12.00 / 中点 (1.50, 2.00, 6.00) | 通过 |
| 21 | 四 | `A(-1,-1,-1)`、`B(1,1,1)` | 3.46 / 6.00 / 2.00 / 中点 (0,0,0) | 通过 |
| 22 | 四 | `euclideanDistance(B)` | 13.00（到原点），与两参数版本构成重载 | 通过 |

星期计算另外用 .NET `DateTime.DayOfWeek` 交叉验证了 12 个日期
（含 1900-03-01、2000-02-29、公元 1 年、9999-12-31 等边界），结果全部一致。

## 七、编码与可移植性

1. 源文件均为 **UTF-8（带 BOM）**，并含 `#pragma execution_character_set("utf-8")`
   （MSVC 专用，其他编译器忽略），配合编译选项 `/utf-8`，中文提示不会乱码。
2. 程序启动时调用 `enableUtf8Console()`，用 `SetConsoleOutputCP(CP_UTF8)` /
   `SetConsoleCP(CP_UTF8)` 把 Windows 控制台的输入输出代码页切到 UTF-8；
   非 Windows 平台该函数为空实现（终端本身就是 UTF-8）。
3. 包含 `windows.h` 前定义了 `NOMINMAX` 与 `WIN32_LEAN_AND_MEAN`，
   避免其 `min` / `max` 宏与标准库冲突。
4. 代码为标准 **C++11**（使用 `nullptr`、`static_cast` 等），
   MSVC 下以 `/std:c++14` 编译（MSVC 没有 `/std:c++11` 选项，默认语言级别向下兼容 C++11）。
5. 编译警告：`build_all.bat` 使用 `/W4` 编译四个程序，**零警告**通过。

## 八、命名说明

任务三的文件名、类名与题目要求一致（`MyArray.h` / `MyArray.cpp` / `main.cpp`）。
任务一、二、四为单文件程序，文件名取类名（`Date.cpp` / `Triangle.cpp` / `Point.cpp`），
可执行文件统一输出到 `build/` 目录，避免污染源码目录。
