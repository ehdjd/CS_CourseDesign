#include <stdio.h>
#include <stdbool.h>

#define N 5 // 最大进程数
#define M 3 // 最大资源种类数

int Available[M];           // 系统可用资源数
int Max[N][M];              // 最大需求矩阵
int Allocation[N][M];       // 已分配资源矩阵
int Need[N][M];             // 需求矩阵（Max - Allocation）

// 函数声明
void input();               // 初始化资源信息
bool requestResources(int); // 请求资源
bool isSafe();              // 安全性检查
void printState();          // 打印当前资源分配状态

int n = 3, m = 3; // 进程数、资源种类数

int main() {
    input();
    printState();

    int pid;
    char choice;
    do {
        printf("\n输入要请求资源的进程号(0-%d): ", n - 1);
        scanf("%d", &pid);
        if (pid < 0 || pid >= n) {
            printf("进程号非法。\n");
            continue;
        }

        if (requestResources(pid)) {
            printf("资源分配成功！\n");
        } else {
            printf("资源分配失败，系统将进入不安全状态！\n");
        }

        printState();

        printf("是否继续请求？(y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    return 0;
}

void input() {
    printf("输入资源种类数量（m）: ");
    scanf("%d", &m);
    printf("输入进程数量（n）: ");
    scanf("%d", &n);

    printf("输入各类资源的总数（Available）:\n");
    for (int j = 0; j < m; j++) {
        printf("资源 %d: ", j);
        scanf("%d", &Available[j]);
    }

    printf("输入每个进程的最大资源需求（Max）:\n");
    for (int i = 0; i < n; i++) {
        printf("进程 %d:\n", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &Max[i][j]);
        }
    }

    printf("输入每个进程当前已分配的资源（Allocation）:\n");
    for (int i = 0; i < n; i++) {
        printf("进程 %d:\n", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &Allocation[i][j]);
            Need[i][j] = Max[i][j] - Allocation[i][j];
            Available[j] -= Allocation[i][j];
        }
    }
}

bool requestResources(int pid) {
    int request[M];
    printf("输入进程 %d 的请求资源 Request[%d]:\n", pid, pid);
    for (int j = 0; j < m; j++) {
        scanf("%d", &request[j]);
        if (request[j] > Need[pid][j]) {
            printf("错误：请求超过最大需求！\n");
            return false;
        }
        if (request[j] > Available[j]) {
            printf("资源不足，请等待。\n");
            return false;
        }
    }

    // 试探性分配
    for (int j = 0; j < m; j++) {
        Available[j] -= request[j];
        Allocation[pid][j] += request[j];
        Need[pid][j] -= request[j];
    }

    // 检查系统是否安全
    if (isSafe()) {
        return true;
    } else {
        // 回滚
        for (int j = 0; j < m; j++) {
            Available[j] += request[j];
            Allocation[pid][j] -= request[j];
            Need[pid][j] += request[j];
        }
        return false;
    }
}

bool isSafe() {
    int Work[M];
    bool Finish[N] = { false };

    for (int j = 0; j < m; j++) Work[j] = Available[j];

    while (true) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!Finish[i]) {
                bool canFinish = true;
                for (int j = 0; j < m; j++) {
                    if (Need[i][j] > Work[j]) {
                        canFinish = false;
                        break;
                    }
                }
                if (canFinish) {
                    for (int j = 0; j < m; j++) {
                        Work[j] += Allocation[i][j];
                    }
                    Finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    for (int i = 0; i < n; i++) {
        if (!Finish[i]) return false;
    }
    return true;
}

void printState() {
    printf("\n当前资源分配状态：\n");
    printf("进程\tAllocation\tMax\t\tNeed\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t", i);
        for (int j = 0; j < m; j++) printf("%d ", Allocation[i][j]);
        printf("\t");
        for (int j = 0; j < m; j++) printf("%d ", Max[i][j]);
        printf("\t");
        for (int j = 0; j < m; j++) printf("%d ", Need[i][j]);
        printf("\n");
    }

    printf("Available: ");
    for (int j = 0; j < m; j++) {
        printf("%d ", Available[j]);
    }
    printf("\n");
}
