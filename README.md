# Dijkstra 单源最短路径

用 C11 实现 Dijkstra 算法，计算从起点到各顶点的最短距离，并还原到目标顶点的路径。图使用邻接表存储，所有边权必须非负。

## 运行示例

**Visual Studio 2026** 打开 [Dijkstra.vcxproj](Dijkstra/Dijkstra.vcxproj)，按 `Ctrl + F5` 运行。项目已配置为按 C11 编译 [Dijkstra.cpp](Dijkstra/Dijkstra.cpp)，无需修改扩展名。

**GCC** 在仓库根目录执行以下命令。`-x c` 指定按 C 语言编译。

```bash
gcc -x c -std=c11 -Wall -Wextra -O2 Dijkstra/Dijkstra.cpp -o dijkstra
./dijkstra
```

## 为什么从 A 到 D 只要 4？

示例图写在 `main()` 中，无需输入。直接从 A 到 B 的代价为 4，经 C 到 B 只需 1 + 2 = 3。再从 B 到 D 走一步，总代价为 4。

```mermaid
flowchart LR
    A -->|4| B
    A -->|1| C
    C -->|2| B
    B -->|1| D
    C -->|5| D
```

程序输出

```text
A -> A : 0
A -> B : 3
A -> C : 1
A -> D : 4
A 到 D 的最短路径：A -> C -> B -> D
```

## 算法实现

1. 将起点距离设为 0，其余距离设为 `INT_MAX`。最初只把起点放入二叉最小堆。
2. 每次取出距离最小的记录，跳过已经过期的记录。
3. 遍历当前顶点的出边。若发现更短的路径，就更新距离和前驱，并将新记录入堆。
4. 从目标沿前驱回溯到起点，再逆序输出路径。

想换一张图，可以修改 `main()` 中的 `graph_add_edge(g, A, B, 4)` 等调用。每次调用只添加一条有向边，表示无向边时还需添加反向边。
