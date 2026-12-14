# DS2026 算法与数据结构实验

中国计量大学信息工程学院人工智能系《算法与数据结构》课程实验（2026）。

本仓库包含四个实验的源码、四份实验报告，以及自编 `mystl` 数据结构库。除 C++ 标准库中的字符串、文件、容器适配和计时等辅助设施外，向量、链表、栈、队列、位图、树、图、查找结构、优先队列和排序算法均为本项目自行实现；图的最短路径等算法实现也未调用第三方算法库。

## 目录结构

```text
DS2026/
├─ README.md
├─ mystl/                         # 自编数据结构与算法库
│  ├─ common.hpp
│  ├─ vector.hpp
│  ├─ list.hpp
│  ├─ stack.hpp
│  ├─ queue.hpp
│  ├─ bitmap.hpp
│  ├─ binary_tree.hpp
│  ├─ graph.hpp
│  ├─ bst.hpp
│  ├─ avl_tree.hpp
│  ├─ splay_tree.hpp
│  ├─ red_black_tree.hpp
│  ├─ b_tree.hpp
│  ├─ hash_table.hpp
│  ├─ skip_list.hpp
│  ├─ priority_queue.hpp          # 完全二叉堆、左式堆
│  ├─ leftist_heap.hpp            # 左式堆的头文件入口
│  └─ sort.hpp
├─ exp/
│  ├─ exp1/
│  │  ├─ main.cpp                 # 表达式计算器
│  │  └─ report.pdf
│  ├─ exp2/
│  │  ├─ main.cpp                 # Huffman 文本编解码
│  │  └─ report.pdf
│  ├─ exp3/
│  │  ├─ main.cpp                 # 中国计量大学校园导航
│  │  └─ report.pdf
│  └─ exp4/
│     ├─ main.cpp                 # 百万条计量检测记录排序
│     └─ report.pdf
└─ tests/
   └─ test_structures.cpp         # 结构与排序验证入口
```

说明：数据包中的示例数据、`benchmark/` 和 `external/` 体积较大，不纳入 Git 跟踪；运行时按任务书把 `DS2026_学生示例数据.zip` 中的 `exp/` 合并到本仓库根目录，保留 `exp/expN/data/` 的目录结构即可。运行输出、编译产物、CSV 统计文件和 `.docx` 中间稿也均不提交。

## 已实现的结构和算法

- 线性结构：`vector`、`list`、`stack`、`queue`、`bitmap`
- 树：`binary_tree`、二叉搜索树、AVL 树、伸展树、红黑树、B 树
- 图：邻接矩阵 `graph`（含 BFS、Dijkstra、封路/恢复）
- 字典与查找：哈希表 `hash_table`、跳表 `skip_list`
- 优先队列：完全二叉堆 `binary_heap`、左式堆 `leftist_heap`
- 排序：直接插入、希尔、快速、归并、堆排序，带比较/移动次数统计

## 编译环境与构建

在 Windows 下使用 GCC/MinGW 测试，编译器版本为 GCC 16.2.0，C++17 标准。若 `g++` 不在 PATH 中，请先把 MinGW 的 `bin` 目录加入 PATH。

从仓库根目录执行（PowerShell）：

```powershell
New-Item -ItemType Directory -Force build | Out-Null

g++ -std=c++17 -O2 -Imystl exp/exp1/main.cpp -o build/exp1.exe
g++ -std=c++17 -O2 -Imystl exp/exp2/main.cpp -o build/exp2.exe
g++ -std=c++17 -O2 -Imystl exp/exp3/main.cpp -o build/exp3.exe
g++ -std=c++17 -O2 -Imystl exp/exp4/main.cpp -o build/exp4.exe
g++ -std=c++17 -O2 -Imystl tests/test_structures.cpp -o build/test_structures.exe
```

Linux/macOS 下把输出文件名改为无 `.exe` 后缀即可。实验程序使用相对路径读取数据，必须从仓库根目录运行。

## 四个演示入口

| 实验 | 默认演示命令 | 说明 |
| --- | --- | --- |
| 实验一 表达式计算器 | `.\build\exp1.exe` | 运行任务书演示用例 |
| 实验二 Huffman 文本编解码 | `.\build\exp2.exe` | 用 `tiny_aaabbc.txt` 演示编码/解码 |
| 实验三 校园导航 | `.\build\exp3.exe` | 运行校园地图演示查询 |
| 实验四 计量检测记录排序 | `.\build\exp4.exe` | 运行 8 条演示记录排序与统计 |

### 实验一

```powershell
# 文件模式，逐行计算表达式
.\build\exp1.exe exp/exp1/data/expressions.txt

# 交互模式，quit 退出
.\build\exp1.exe -i
```

数据：`exp/exp1/data/expressions.txt`。

### 实验二

```powershell
# 默认 aaabbc 演示
.\build\exp2.exe

# 单字母/空语料退化演示
.\build\exp2.exe single
.\build\exp2.exe empty

# 用 Avalon 频数表和 Dream! 构建码表
.\build\exp2.exe avalon

# 自定义语料训练，可再给出待编码文本
.\build\exp2.exe train exp/exp2/data/training_letters.txt
.\build\exp2.exe train exp/exp2/data/training_letters.txt my_text.txt

# 指定频数文件与待编码文本
.\build\exp2.exe freq exp/exp2/data/avalon_frequencies.txt "Dream!"
```

数据：`exp/exp2/data/tiny_aaabbc.txt`、`training_letters.txt`、`avalon_frequencies.txt`。

### 实验三

```powershell
# 默认校园地图演示与不可达地图演示
.\build\exp3.exe
.\build\exp3.exe unreachable

# 指定地图，交互输入 bfs/distance/close/open 查询
.\build\exp3.exe exp/exp3/data/campus_map.txt

# 指定地图和查询文件
.\build\exp3.exe exp/exp3/data/campus_map.txt my_queries.txt
```

数据：`exp/exp3/data/campus_map.txt`、`campus_map_unreachable.txt`；交互查询示例：

```text
bfs 01 08
distance 01 08
distance 01 08 02
close 09 30
distance 01 08
open 09 30
distance 01 08
bfs 02 02
```

### 实验四

```powershell
# 8 条演示记录
.\build\exp4.exe

# 对演示文件排序并写出结果
.\build\exp4.exe sort exp/exp4/data/readings_demo.txt exp/exp4/sorted.txt quick

# 只统计不写输出
.\build\exp4.exe stats exp/exp4/data/readings_demo.txt

# 基准测试；需要 data/benchmark/ 中的三组 1 万/10 万/100 万数据
.\build\exp4.exe benchmark benchmark.csv
```

数据：`exp/exp4/data/readings_demo.txt`、`expected_summary.txt`；基准数据在 `exp/exp4/data/benchmark/`；可选的 1000 万条外部排序数据在 `exp/exp4/data/external/`。基准测试会生成 CSV，排序会生成 `sorted.txt`，二者属于运行输出，不提交。

## 验证入口

```powershell
.\build\test_structures.exe
```

该测试验证自编排序以及二叉搜索树、AVL、伸展树、红黑树、B 树在 100 个键值上的插入/删除/查询结果；四个实验入口分别验证栈与表达式、Huffman 树与位图、图算法、排序统计。预期 `test_structures.exe` 输出：

```text
1 2 3 4 5
structures ok
```

## 实验报告

四份 PDF 报告分别位于：

- `exp/exp1/report.pdf`（3 页）
- `exp/exp2/report.pdf`（3 页）
- `exp/exp3/report.pdf`（2 页）
- `exp/exp4/report.pdf`（3 页）

报告按课程模板撰写，包含实验目的、实验内容、实验环境、数据结构与算法设计、实验数据记录、结果分析、问题与心得体会，均未超过 6 页。首页的班级、学号、姓名请提交前自行填写。
