# 8-pointer

第 8 讲：指针（pointer）。以课堂上的七句话为主线：前四句借助 `pointer.cpp` 讲清变量三要素、左值/右值、指针与解引用，后三句讲清数组名退化、指针算术与“数组名不是变量”；再以选择排序为统一案例，从栈上数组演进到 `new[]`/`delete[]` 与手动管理的代价。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `pointer.cpp` | 变量三要素、左值/右值、取址与解引用、改绑与经指针写入、二级指针 | [pointer](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnN3tbrQFZpixCNQ3aq0blDd) |
| 2 | `swap-pointer.cpp` | 按值传参交换失败的对照，以及指针参数交换成功的版本 | [swap-pointer](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnfMLYCOefAPxaBydVF7MJNf) |
| 3 | `rational-this.cpp` | `this` 是成员函数的隐式指针参数，`return *this` 支持链式调用 | [rational-this](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnRPDITODaA9KafWJJvoomsg) |
| 4 | `pointer-array.cpp` | 数组名退化为首元素地址、`arr[i]` 与 `*(arr+i)` 等价、数组名不可改绑 | [pointer-array](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnPxwUvgO8VqevExasGVif5c) |
| 5 | `selection-sort.cpp` | 数组形参即指针：选择排序全程用地址运算，`const int*` 表达只读 | [selection-sort](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnBuuDFjXUB0ljAvlt67qHDd) |
| 6 | `pointer-const.cpp` | `const` 与 `*` 的四种组合，保留编译错误的注释 | [pointer-const](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnNudsPOQjLqSWzx9ZPhjxbc) |
| 7 | `selection-sort-new.cpp` | 运行时读入长度，`new int[len]` 与 `delete[]` 配对使用 | [selection-sort-new](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnNuyvPbOhGMCfO5hzf0s36b) |
| 8 | `selection-sort-leak.cpp` | 错误示例：提前 `return` 跳过 `delete[]`，造成内存泄漏 | [selection-sort-leak](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnYJs1JTBBA0hNlDxfwwjBhe) |

## 讲义中尚未收录的示例

| 位置 | 文件名 | 内容 |
|------|--------|------|
| 2.7.3 | `arrow-overload.cpp` | 只重载 `operator->` 时 `p->m` 可用而 `(*p).m` 失败，说明 `operator->` 的内建语义不可省略 |
| 4.1.1 | `selection-sort-c-array-function.cpp` | 数组作为函数参数时的栈帧与地址传递 |
| 4.1.1 | `lifetime-scope.cpp` | 自动存储期对象的生命周期与作用域不是一回事 |

## 编译与运行

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

`pointer.cpp`、`pointer-const.cpp`、`selection-sort.cpp` 会报 `-Wunused-variable`：这些变量只用于展示地址、`const` 组合与二级指针，不参与计算，属预期警告。

## 编译情况

8 个源文件在 MinGW-w64 UCRT 的 GCC 16.2.0、`-std=c++20 -Wall -Wextra -Wpedantic` 下均编译通过。`selection-sort-leak.cpp` 运行时不报错，泄漏只在退出时被系统回收，需要 AddressSanitizer 或 Valgrind 才能观察到。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`--syntax-highlighting=tango`、`-V CJKmainfont="Microsoft YaHei"`），再用 `pdfunite` 合并，统一存放在 `pdf/`。

| 顺序 | 文件名 | 单独 PDF |
|------|--------|----------|
| 1 | `pointer.cpp` | `pdf/pointer.pdf` |
| 2 | `swap-pointer.cpp` | `pdf/swap-pointer.pdf` |
| 3 | `rational-this.cpp` | `pdf/rational-this.pdf` |
| 4 | `pointer-array.cpp` | `pdf/pointer-array.pdf` |
| 5 | `selection-sort.cpp` | `pdf/selection-sort.pdf` |
| 6 | `pointer-const.cpp` | `pdf/pointer-const.pdf` |
| 7 | `selection-sort-new.cpp` | `pdf/selection-sort-new.pdf` |
| 8 | `selection-sort-leak.cpp` | `pdf/selection-sort-leak.pdf` |

合并文件当前名为 `pdf/8-pointer-template.pdf`。
