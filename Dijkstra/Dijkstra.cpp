#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_V 100       // 最大顶点数
#define INF INT_MAX     // 表示无穷大

// Dijkstra算法核心函数
void dijkstra(int graph[MAX_V][MAX_V], int n, int src) {
    int dist[MAX_V];      // dist[i] 保存源点到顶点 i 的最短距离
    int visited[MAX_V];   // visited[i] 标记顶点 i 是否已求出最短路径

    // 1. 初始化
    for (int i = 0; i < n; i++) {
        dist[i] = graph[src][i];
        visited[i] = 0;
    }
    dist[src] = 0;
    visited[src] = 1;

    // 2. 逐步扩展，共需要确定 n-1 个顶点
    for (int count = 1; count < n - 1; count++) {
        // 寻找未访问顶点中距离最小的顶点 u
        int min_dist = INF;
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] != INF && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }

        // 如果找不到可达的顶点，说明剩余顶点不可达
        if (u == -1) break;

        visited[u] = 1; // 将 u 加入已确定集合

        // 3. 松弛更新 u 的所有邻接顶点
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] != INF && dist[u] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // 4. 打印结果
    printf("顶点 \t 源点到该顶点的最短距离\n");
    for (int i = 0; i < n; i++) {
        printf("%d \t", i);
        if (dist[i] == INF)
            printf("INF\n");
        else
            printf("%d\n", dist[i]);
    }
}

int main() {
    int n = 5; // 顶点数量
    int graph[MAX_V][MAX_V];

    // 初始化邻接矩阵，默认所有顶点之间没有边（INF）
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = INF;
        }
    }

    // 手动构建一个带权有向图
    graph[0][1] = 10;
    graph[0][3] = 5;
    graph[1][2] = 1;
    graph[1][3] = 2;
    graph[2][4] = 4;
    graph[3][1] = 3;
    graph[3][2] = 9;
    graph[3][4] = 2;

    int src = 0; // 设置源点为顶点 0
    printf("从顶点 %d 出发的最短路径：\n", src);
    dijkstra(graph, n, src);

    return 0;
}