# 9-string

第 9 讲：字符串与资源管理（string & resource ownership）。先观察标准库 `std::string` 的值语义，再手写教学版字符序列类，沿“动态存储 → 析构函数与 RAII → 深拷贝 → 移动语义”逐步暴露并修复资源泄漏、浅拷贝与不必要的深拷贝；最后落到 Rule of Five、元素访问的 `const` 重载与复制消除。早期示例的类名为 `TinyString`，综合示例与元素访问示例为 `String`。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `string-value-semantics.cpp` | 2.1 节：`std::string` 的值语义——修改副本首字符后原对象保持不变 | [string-value-semantics](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnRP0MZiWZHDrHbUON0eCfje) |
| 2 | `tiny-string-alloc.cpp` | 3.1 节：用 `char* data_` 与 `std::size_t size_` 持有 `new[]` 分配的字符数组，`c_str()`／`size()` 只读观察；尚无释放（3.3 节泄漏的来源） | [tiny-string-alloc](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJsYsv2j65162op8XzAQuOg) |
| 3 | `tiny-string-dtor.cpp` | 4.1 节：补上析构函数，`delete[]` 与 `new[]` 配对，对象离开作用域即自动释放（RAII） | [tiny-string-dtor](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnalAPUrIVreQb5tLHbd9eve) |
| 4 | `tiny-string-copy.cpp` | 6.1 节：自定义复制构造函数为新对象申请独立存储并复制字符，消除浅拷贝导致的双重释放 | [tiny-string-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnU8j7KxeND8cpi55Q8WtCPe) |
| 5 | `tiny-string-copy-cost.cpp` | 8.2.1 节：`text = TinyString{"delta"}` 把临时对象赋给已有对象，一次赋值包含复制构造、复制赋值与析构三次资源操作 | [tiny-string-copy-cost](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnD1yl0UBBHmbWmXwYHBpksg) |
| 6 | `swap-copy.cpp` | 8.2.2 节：`swap_step_by_step` 与 `std::swap` 两条路径都靠复制实现，输出对照相同 | [swap-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnI9mH5NpD4TyMncM3kqoxeh) |
| 7 | `tiny-string-return.cpp` | 8.2.3 节：`operator+` 按值返回，形态同 libc++ 的 `__concatenate_strings`（一次分配、两次 `memcpy`）；加 `-fno-elide-constructors` 可看到返回时的复制 | [tiny-string-return](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnXgf97QPv7S4UQNI7xcSPSe) |
| 8 | `tiny-string-move-cost.cpp` | 8.3.1 节：同一句赋值引入移动赋值后，不再复制字符而只转交资源所有权 | [tiny-string-move-cost](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnCPXbOVOZhKYqfehMTjKYHh) |
| 9 | `swap-move.cpp` | 8.3.2 节：`swap_by_move`、复制版 `swap_step_by_step` 与 `std::swap` 三方对照 | [swap-move](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnTkiFILSw9C8PntKXF8OXzb) |
| 10 | `tiny-string-return-move.cpp` | 8.3.3 节：具备移动构造后，同一个 `operator+` 按值返回的代价；加 `-fno-elide-constructors` 可对比 | [tiny-string-return-move](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnptLfFVdg346eVIcHOXcBmg) |
| 11 | `tiny-string-move.h` | 9.1 节：Rule of Five 的完整形态，析构、复制构造、复制赋值、移动构造、移动赋值齐备，移动用 `std::exchange` 取走资源并把源对象置空 | [tiny-string-move.h](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnbLXqeiQ7ZetOAmiPzuUNre) |
| 12 | `string-index.cpp` | 11.1 节：`operator[]` 与 `at()` 的 `const`／非 `const` 重载；`[]` 不检查边界，`at()` 抛 `std::out_of_range`，并演示 `-1` 转成 `std::size_t` 的坑 | [string-index](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnTOFnxVUSKiT5nTGlJTR5cd) |
| 13 | `string.cpp` | 综合示例：把 1.1 节的案例收进一个 `String` 类——五个特殊成员函数 + 析构 + `trace` 追踪、私有未初始化缓冲区构造与 `operator+`、`swap`；`main` 按讲次顺序排列各场景（多数以注释保留） | [案例安排](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnbSAezzIAA9TyO4R12nW7nh) |

## 讲义中尚未收录的示例

| 位置 | 文件名 |
|------|--------|
| 7.4 复制赋值 | `tiny-string-assign.cpp` |
| 8.1 按值传参 | `pt-param-copy.cpp` |
| 10.2 Rule of Zero | `chat-message-zero.cpp` |
| 11.2 运算符接口 | `string-assign.cpp`、`string-append.cpp`、`string-stream.cpp`、`tiny-string-stream.cpp`、`string-compare.cpp`、`string-literal.cpp`、`string-literal-overload.cpp`、`tiny-string-literal.cpp` |
| 12 视图 | `field-own.cpp`、`print-text-copy.cpp`、`print-text-ref.cpp`、`print-text-view.cpp`、`field-view.cpp`、`string-view-dangling.cpp` |

11.1 节的元素访问示例在仓库中由 `string-index.cpp` 承担，讲义中的文件名为 `tiny-string-index.cpp`。

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

`tiny-string-move.h` 是被包含的头文件，不单独编译。要观察复制消除前后的差异，给按值返回的两个程序加上 `-fno-elide-constructors`：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -fno-elide-constructors tiny-string-return.cpp -o tiny-string-return
```

## 编译情况

12 个 `.cpp` 中 11 个在 `-std=c++20 -Wall -Wextra -Wpedantic` 下编译通过且零警告。例外是 `string-index.cpp`：`main` 中 `third[0]` 需要 `const` 版本的 `operator[]`，而该重载在当前文件中被注释掉，取消注释后才通过——这是 11.1 节“缺 `const` 重载会怎样”的现场状态。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`--syntax-highlighting=tango`、`-V CJKmainfont="Microsoft YaHei"`），再用 `pdfunite` 合并为 `pdf/9-string.pdf`。头文件与同名 `.cpp` 的 PDF 重名，故头文件的单独 PDF 记为 `tiny-string-move-h.pdf`。

现有 `pdf/` 的 14 个单独 PDF 与合并件是按早期文件集导出的（仍含 `tiny-string-assign.pdf`、`chat-message-zero.pdf`、`print-text-*.pdf` 等已不在仓库的文件），与上表不一致，待按上表重新导出。
