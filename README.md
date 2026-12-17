# cpp-coding-2026

《现代 C++ 程序设计》课程（2026 学年）讲义配套代码仓库。全部示例使用 **C++20**，在 Windows + MSYS2 UCRT64（GCC 16.2.0）与 VSCode 环境下编写并验证。

仓库按讲次分目录：一个 `.cpp` 对应讲义中的一个代码块，文件名与讲义中代码块标题一致；已有 `README.md` 的讲次在其中记录该讲源文件在讲义中的出现顺序与飞书链接，并按同一顺序导出 PDF。

## 目录结构

```text
cpp-coding-2026/
├── .clangd                 # clangd 配置：GCC 16 + -std=c++20
├── .vscode/                # VSCode 工作区配置与构建任务
├── 0-intro/                # 第 0 讲：环境、第一个程序、输入输出
├── 1-types-io/             # 第 1 讲：变量、类型与输入输出
├── 2-if/                   # 第 2 讲：分支与逻辑表达式（README + pdf/）
├── 3-while/                # 第 3 讲：循环与容器入门（README + pdf/）
├── 4-for/                  # 第 4 讲：for 循环语句（README + pdf/）
├── 5-loop/                 # 第 5 讲：循环综合与二维数组（README + pdf/）
├── 6-function/             # 第 6 讲：函数
├── 7-rational/             # 第 7 讲：用户定义类型 Rational
├── 8-pointer/              # 第 8 讲：指针（README + pdf/）
├── 9-string/               # 第 9 讲：字符串与资源管理（README + pdf/）
├── 10-vector/              # 第 10 讲：容器 MiniVector（按章分 ch02…ch08）
├── .gitignore
├── .gitattributes
└── LICENSE
```

`10-vector/` 的讲义各章反复使用同名的 `mini-vector.h`／`mini-vector.cpp`／`main.cpp`，平铺会互相覆盖，因此按章建子目录（`ch02/`…`ch08/`，其中第 7 章拆为 `ch07-iterator/` 与 `ch07-comparison/`），每个子目录可独立编译。

## 各讲概览

| 讲次 | 目录 | 主题 | 源文件数 | 单讲 README |
|------|------|------|----------|-------------|
| 0 | `0-intro/` | 第一个程序、`std::cout`、`std::format` | 2 | — |
| 1 | `1-types-io/` | 变量与类型、格式化输出、`std::cin`、未定义行为 | 8 | — |
| 2 | `2-if/` | `if`／`else`、`if` 初始化器、`switch`／`case`、逻辑表达式 | 15 | ✓ |
| 3 | `3-while/` | `while`／`do-while`、循环三要素、容器入门 | 10 | ✓ |
| 4 | `4-for/` | `for` 语句、数组遍历、双重循环、素数、选择排序 | 11 | ✓ |
| 5 | `5-loop/` | 循环综合应用、`std::vector`、二维数组、排序与五子棋 | 11 | ✓ |
| 6 | `6-function/` | 函数声明与定义、参数传递、默认实参、重载 | 7 | — |
| 7 | `7-rational/` | 用户定义类型 `Rational`：封装、构造函数、成员初始化、运算符重载 | 11 | — |
| 8 | `8-pointer/` | 指针与地址、数组名退化、指针算术、`new[]`／`delete[]` | 8 | ✓ |
| 9 | `9-string/` | 值语义、`TinyString` 演进、复制与移动、返回值优化 | 13 | ✓ |
| 10 | `10-vector/` | 教学版 `MiniVector`：容量与扩容、`push_back` 重载、`emplace_back`、迭代器、类模板 | 35 | — |

> 讲义中的部分示例尚未收录到本仓库：`5-loop/` 4 个、`8-pointer/` 3 个、`9-string/` 18 个，清单见各讲 README 的「讲义中尚未收录的示例」。

## 环境要求

- 编译器：MSYS2 UCRT64 的 GCC 16.2.0（默认已是 `-std=c++20`），或任意支持 C++20 的 GCC 13 及以上
- 编辑器：VSCode，语言服务使用 clangd（`.vscode/settings.json` 已配置 `clangd.path` 与 `--query-driver`，`.clangd` 指定 `-std=c++20`）
- 可选，导出讲义 PDF：`pandoc` + `xelatex`（TeX Live／MiKTeX）、`pdfunite`（poppler）、Python 3

## 编译与运行

单文件示例直接编译：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic 0-intro/hello.cpp -o hello
./hello
```

在 VSCode 中可直接使用任务 `C/C++: g++.exe build active file`（见 `.vscode/tasks.json`），把当前文件编译为同目录下的同名 `.exe`。

多文件示例在 `10-vector/` 下编译，`TinyString` 按讲义安排在章间复用，用 `-I` 指向它所在的章：

```bash
cd 10-vector
g++ -std=c++20 -Wall -Wextra -Wpedantic -I ch03 -o ch04-main.exe ch04/main.cpp ch04/mini-vector.cpp ch03/tiny-string.cpp
```

部分是故意编不过的示例（如 `10-vector/ch05/fail-push.cpp`、`10-vector/ch07-iterator/sort-fail.cpp`、`10-vector/ch08/bad-main.cpp`），用来演示讲义中的编译或链接错误，不参与运行。

## 代码约定

- 始终使用 C++20（`-std=c++20`），并开启 `-Wall -Wextra -Wpedantic`
- 统一初始化：`int x{42};`；所有变量必须初始化，避免未定义行为
- 优先使用 `std::format` 做格式化输出
- 头文件使用 `#ifndef`／`#define`／`#endif` 包含守卫
- 命名：类型 `CamelCase`，函数与变量 `snake_case`，数据成员尾下划线 `name_`，常量全大写 `PI`
- 函数声明集中在 `main` 之前、定义之后，便于按声明顺序阅读
- 讲义中的错误示例保留原样，文件名或注释标注 WRONG／编译失败，不进入正常运行路径

## 讲义 PDF 导出

每讲的 `.cpp`／`.h` 按 `README.md` 表格中的顺序逐个导出为带语法高亮的 PDF，再用 `pdfunite` 合并为 `<讲次>.pdf`，统一存放在该讲的 `pdf/` 子目录。导出脚本见 `2-if/`、`3-while/`、`4-for/`、`5-loop/` 下的 `export_pdf.py`，核心参数为：

```bash
pandoc input.md -o output.pdf \
  --syntax-highlighting=tango \
  --pdf-engine=xelatex \
  -V CJKmainfont="Microsoft YaHei" \
  -V geometry:margin=1in -V fontsize=11pt
pdfunite <逐个 PDF> <讲次>.pdf
```

已导出 PDF 的讲次：`2-if`、`3-while`、`4-for`、`5-loop`、`8-pointer`、`9-string`，全部存放在各讲的 `pdf/` 子目录。其中 `2-if/`、`9-string/` 的 PDF 仍按早期文件集导出（其中含 `declare-outside.pdf`、`print-text-*.pdf` 等已更名的示例），待按各讲 README 的最新顺序重新导出。

## 版本控制约定

- 提交：源文件、头文件、各讲 `README.md`、导出脚本与导出的 PDF
- 不提交：可执行文件（`*.exe`）、目标文件（`*.o`）、构建目录（`build/`）、clangd 缓存（`.cache/`）等生成物，完整规则见 `.gitignore`
- 提交信息使用英文，动词开头，简短且精准，例如 `Add 10-vector MiniVector sources`、`Export 9-string PDFs and merge`

## 许可

MIT License，见 [LICENSE](LICENSE)。
