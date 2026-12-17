# 2-if

第 2 讲：分支/选择结构（`if`/`else`、嵌套 `if-else`、`else if` 链、`switch`/`case`）与逻辑表达式；`if`／`switch` 带初始化器（C++17）与变量作用域。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `min-of-two.cpp` | 求两个整数的最小值；`if-else` 基本结构，`min` 在有值时声明 | [min-of-two](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnw3yGTQi2n7EskGb4LbgKBg) |
| 2 | `min-of-three.cpp` | 求三个整数的最小值；嵌套 `if-else` | [min-of-three](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcndDrDAEmeExv5lRwF7vXHiV) |
| 3 | `adult-outside.cpp` | 写法一：变量声明在 `if` 外部，作用域过大导致后续误用 | [adult-outside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#Wh8yd1tOBoBmGbx9dpIcFx25nKg) |
| 4 | `adult-inside.cpp` | 写法二：变量声明在分支内部，无泄漏但分支之间无法共享、代码重复 | [adult-inside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#JIeOdgMV0o29sRxOuHtcB6cInMg) |
| 5 | `adult-if-init.cpp` | 写法三：`if` 带初始化器（C++17），作用域覆盖整个 `if-else` | [adult-if-init](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#KfPMdNWrNoSfZJxV4FncbVu9ntg) |
| 6 | `leap-if-else.cpp` | 按流程图写嵌套 `if-else` 判断闰年，引入 `bool` 标志变量 | [leap-if-else](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnbaLAI7VJHkI4Lu88rp6dyg) |
| 7 | `leap-else-if.cpp` | 同一逻辑改写成 `else` 中层层嵌套的 `if`，缩进逐层加深 | [leap-else-if](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnw7Vn57TCT0BEGIy31M1RFb) |
| 8 | `leap-elseif.cpp` | 改写成 `else if` 链，判断层次更浅 | [leap-elseif](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnLDiMT7ym0644IoJTisRx7d) |
| 9 | `leap.cpp` | 用逻辑表达式 `&&`／`||` 判断闰年；短路求值、求值顺序与 `[[unlikely]]` | [leap](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnUoNqEhyaMcCiwDir9cOoOj) |
| 10 | `next-day.cpp` | 综合示例：输入年月日，输出下一天的日期 | [next-day](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#doxcnA5kq4ml2Jx6dvzQ32sD4Rb) |
| 11 | `days-of-month-verbose.cpp` | `switch` 逐月列举天数；`case` 分支重复且 `leap` 作用域过大 | [days-of-month-verbose](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#ZzJtdnqoGow4xnxooKFcfhe8nWb) |
| 12 | `days-of-month-fallthrough.cpp` | 聚合相同分支：`case` 分组、`[[fallthrough]]` 与 `default` | [days-of-month-fallthrough](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#HwjQdZH3PobXiexRVHCcauxKnGO) |
| 13 | `days-of-month.cpp` | 为 `case 2` 单独建块作用域，把 `leap` 限制在分支内 | [days-of-month](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#EUMidZBcWon7YcxvMJyc2BZBnzb) |
| 14 | `temperature-control-outside.cpp` | `switch` 前声明 `temperature`，中间变量留在外层作用域 | [temperature-control-outside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#Wb1adXPXZofqsKxxycFclCKUnge) |
| 15 | `temperature-control.cpp` | `switch` 带初始化器（C++17），把 `temperature` 限定在 `switch` 内 | [temperature-control](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh#HMERdLb2jorhcOxzMc5cf1HJn5b) |

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`--syntax-highlighting=tango`、`-V CJKmainfont="Microsoft YaHei"`），再用 `pdfunite` 合并为 `pdf/2-if.pdf`。

现有 `pdf/` 是按早期文件集导出的结果（仍含 `declare-outside.pdf`、`leap-nested.pdf` 等已更名的文件），与上表不一致，待按上表重新导出。
