#include <stdio.h>

#define MAX_NODES 1024
#define INFINITY 1000000000
#define TENTATIVE 0
#define PERMANENT 1


int n = 6;   /* A B C D E F */
int dist[MAX_NODES][MAX_NODES];

/* 根据图片 (a)(b) 初始化 LSDB */
void init_topology()
{
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            dist[i][j] = 0;

    dist[0][1] = dist[1][0] = 4;  /* A-B */
    dist[0][4] = dist[4][0] = 5;  /* A-E */

    dist[1][2] = dist[2][1] = 2;  /* B-C */
    dist[1][5] = dist[5][1] = 6; /* B-F */

    dist[2][3] = dist[3][2] = 3;  /* C-D */
    dist[2][4] = dist[4][2] = 1;  /* C-E */

    dist[3][5] = dist[5][3] = 7;  /* D-F */
    dist[4][5] = dist[5][4] = 8;  /* E-F */
}

/* Dijkstra */
void shortest_path(int s, int t, int path[])
{
    struct state {
        int predecessor;          /* 前驱节点 */
        int length;               /* 当前最短距离 */
        int label;                /* 节点状态 */
    } state[MAX_NODES];

    int i, k, min;

    /* 初始化 */
    for (i = 0; i < n; i++) {
        state[i].predecessor = -1;
        state[i].length = INFINITY;
        state[i].label = TENTATIVE;
    }

    state[t].length = 0;
    state[t].label = PERMANENT;
    k = t;

    do {
        /* 松弛相邻边 */
        for (i = 0; i < n; i++) {
            if (dist[k][i] != 0 && state[i].label == TENTATIVE) {
                if (state[k].length + dist[k][i] < state[i].length) {
                    state[i].length = state[k].length + dist[k][i];
                    state[i].predecessor = k;
                }
            }
        }

        /* 选择 tentative 中距离最小的节点 */
        k = -1;
        min = INFINITY;
        for (i = 0; i < n; i++) {
            if (state[i].label == TENTATIVE && state[i].length < min) {
                min = state[i].length;
                k = i;
            }
        }

        if (k == -1) break;
        state[k].label = PERMANENT;

    } while (k != s);

    /* 回溯路径 */
    i = 0;
    k = s;
    while (k >= 0) {
        path[i++] = k;
        k = state[k].predecessor;
    }
    path[i] = -1;
}

/* 输出 OSPF 路由表 */
void print_routing_table(int self)
{
    int dest, path[MAX_NODES];
    char name[] = { 'A','B','C','D','E','F' };

    printf("\n节点 %c 的路由表\n", name[self]);
    printf("目的节点\t下一跳\t最短路径\n");

    for (dest = 0; dest < n; dest++) {
        if (dest == self) continue;

        shortest_path(self, dest, path);

        printf("   %c\t\t   %c\t\t", 
               name[dest], name[path[1]]);

        for (int i = 0; path[i] != -1; i++)
            printf("%c ", name[path[i]]);
        printf("\n");
    }
}

int main()
{
    init_topology();

    /* 模拟 A 节点运行 OSPF SPF */
    print_routing_table(0);

    return 0;
}
