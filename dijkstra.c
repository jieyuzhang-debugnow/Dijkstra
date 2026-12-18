/*
 * Dijkstra 算法实现（C11）
 *
 * 使用邻接表存图 + 二叉最小堆优化，
 * 计算单源最短路径，并还原到目标节点的最短路径。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -O2 dijkstra.c -o dijkstra
 * 运行：./dijkstra
 *
 * 注意：Dijkstra 只适用于边权非负的图。
 */

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* ---------- 图（邻接表） ---------- */

typedef struct Edge {
    int to;
    int weight;
    struct Edge *next;
} Edge;

typedef struct {
    int vertex_count;
    Edge **adj; /* adj[u] 是从 u 出发的边链表 */
} Graph;

static Graph *graph_create(int vertex_count) {
    Graph *g = malloc(sizeof *g);
    if (!g) return NULL;
    g->vertex_count = vertex_count;
    g->adj = calloc((size_t)vertex_count, sizeof *g->adj);
    if (!g->adj) {
        free(g);
        return NULL;
    }
    return g;
}

/* 添加一条有向边 u -> v，权重 weight（必须非负）。成功返回 true。 */
static bool graph_add_edge(Graph *g, int u, int v, int weight) {
    if (!g || u < 0 || u >= g->vertex_count ||
        v < 0 || v >= g->vertex_count || weight < 0) {
        return false;
    }
    Edge *e = malloc(sizeof *e);
    if (!e) return false;
    e->to = v;
    e->weight = weight;
    e->next = g->adj[u];
    g->adj[u] = e;
    return true;
}

static void graph_free(Graph *g) {
    if (!g) return;
    for (int i = 0; i < g->vertex_count; i++) {
        Edge *e = g->adj[i];
        while (e) {
            Edge *next = e->next;
            free(e);
            e = next;
        }
    }
    free(g->adj);
    free(g);
}

/* ---------- 二叉最小堆 ---------- */

typedef struct {
    int dist;
    int vertex;
} HeapNode;

typedef struct {
    HeapNode *data;
    size_t size;
    size_t capacity;
} MinHeap;

static bool heap_push(MinHeap *h, int dist, int vertex) {
    if (h->size == h->capacity) {
        size_t new_cap = h->capacity ? h->capacity * 2 : 16;
        HeapNode *new_data = realloc(h->data, new_cap * sizeof *new_data);
        if (!new_data) return false;
        h->data = new_data;
        h->capacity = new_cap;
    }
    size_t i = h->size++;
    h->data[i] = (HeapNode){dist, vertex};
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (h->data[parent].dist <= h->data[i].dist) break;
        HeapNode tmp = h->data[parent];
        h->data[parent] = h->data[i];
        h->data[i] = tmp;
        i = parent;
    }
    return true;
}

/* 调用前保证堆非空。 */
static HeapNode heap_pop(MinHeap *h) {
    HeapNode top = h->data[0];
    h->data[0] = h->data[--h->size];
    size_t i = 0;
    for (;;) {
        size_t left = 2 * i + 1, right = 2 * i + 2, smallest = i;
        if (left < h->size && h->data[left].dist < h->data[smallest].dist)
            smallest = left;
        if (right < h->size && h->data[right].dist < h->data[smallest].dist)
            smallest = right;
        if (smallest == i) break;
        HeapNode tmp = h->data[smallest];
        h->data[smallest] = h->data[i];
        h->data[i] = tmp;
        i = smallest;
    }
    return top;
}

/* ---------- Dijkstra ---------- */

/*
 * 计算从 start 到所有节点的最短距离。
 * dist[i]：最短距离，不可达为 INT_MAX；
 * prev[i]：最短路径上 i 的前驱，起点和不可达节点为 -1。
 * dist / prev 由调用者分配，长度为 g->vertex_count。
 * 成功返回 true，内存不足返回 false。
 */
static bool dijkstra(const Graph *g, int start, int *dist, int *prev) {
    for (int i = 0; i < g->vertex_count; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }
    dist[start] = 0;

    MinHeap heap = {0};
    if (!heap_push(&heap, 0, start)) return false;

    while (heap.size > 0) {
        HeapNode cur = heap_pop(&heap);
        int u = cur.vertex;
        if (cur.dist != dist[u]) continue; /* 过期条目，跳过 */

        for (Edge *e = g->adj[u]; e; e = e->next) {
            /* 防止 dist[u] + weight 溢出 */
            if (dist[u] > INT_MAX - e->weight) continue;
            int nd = dist[u] + e->weight;
            if (nd < dist[e->to]) {
                dist[e->to] = nd;
                prev[e->to] = u;
                if (!heap_push(&heap, nd, e->to)) {
                    free(heap.data);
                    return false;
                }
            }
        }
    }
    free(heap.data);
    return true;
}

/* 打印 start -> target 的最短路径（节点编号用字母 A、B、C... 表示）。 */
static void print_path(const int *prev, int start, int target) {
    if (target != start && prev[target] == -1) {
        printf("不可达\n");
        return;
    }
    /* 先沿 prev 倒着收集，再正着打印 */
    int stack[1024];
    int n = 0;
    for (int cur = target; cur != -1 && n < 1024; cur = prev[cur]) {
        stack[n++] = cur;
        if (cur == start) break;
    }
    for (int i = n - 1; i >= 0; i--) {
        printf("%c%s", 'A' + stack[i], i > 0 ? " -> " : "\n");
    }
}

int main(void) {
    /* 示例图（有向）：
     *   A --4--> B --1--> D
     *   A --1--> C --2--> B
     *            C --5--> D
     * A 到 D 的最短路径是 A -> C -> B -> D，总距离 4。
     */
    enum { A, B, C, D, N };
    Graph *g = graph_create(N);
    if (!g) return EXIT_FAILURE;

    graph_add_edge(g, A, B, 4);
    graph_add_edge(g, A, C, 1);
    graph_add_edge(g, B, D, 1);
    graph_add_edge(g, C, B, 2);
    graph_add_edge(g, C, D, 5);

    int dist[N], prev[N];
    if (!dijkstra(g, A, dist, prev)) {
        fprintf(stderr, "内存不足\n");
        graph_free(g);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < N; i++) {
        if (dist[i] == INT_MAX)
            printf("A -> %c : 不可达\n", 'A' + i);
        else
            printf("A -> %c : %d\n", 'A' + i, dist[i]);
    }
    printf("A 到 D 的最短路径：");
    print_path(prev, A, D);

    graph_free(g);
    return EXIT_SUCCESS;
}
