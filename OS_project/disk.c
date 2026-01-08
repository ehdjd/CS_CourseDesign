#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_REQUESTS 100

// 升序排序比较函数
int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}
// 降序排序比较函数
int cmp_desc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

// FIFO算法
float fifo(int requests[], int n, int start) {
    float total = 0, current = start;
    for (int i = 0; i < n; i++) {
        total += abs(current - requests[i]);
        current = requests[i];
    }
    return total/9;
}

// SSTF算法
float sstf(int requests[], int n, int start) {
    float total = 0, current = start;
    int visited[MAX_REQUESTS] = {0};

    for (int i = 0; i < n; i++) {
        int min_distance = 1e9;
        int index = -1;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && abs(requests[j] - current) < min_distance) {
                min_distance = abs(requests[j] - current);
                index = j;
            }
        }
        visited[index] = 1;
        total += abs(current - requests[index]);
        current = requests[index];
    }
    return total/9;
}

// SCAN算法（电梯算法，向右扫描）
float scan(int requests[], int n, int start, int max_track) {
    float total = 0, current = start;
    int up[MAX_REQUESTS], down[MAX_REQUESTS];
    int up_count = 0, down_count = 0;

    // 分成向上和向下两个数组
    for (int i = 0; i < n; i++) {
        if (requests[i] >= start)
            up[up_count++] = requests[i];
        else
            down[down_count++] = requests[i];
    }

    qsort(up, up_count, sizeof(int), cmp);
    qsort(down, down_count, sizeof(int), cmp);

    // 向右（up）移动
    for (int i = 0; i < up_count; i++) {
        total += abs(current - up[i]);
        current = up[i];
    }

     // 反向向左处理剩余请求
    for (int i = down_count - 1; i >= 0; i--) {
        total += abs(current - down[i]);
        current = down[i];
    }

    return total/9;
}

// C-SCAN算法
float cscan(int requests[], int n, int start, int max_track) {
    float total = 0, current = start;
    int up[MAX_REQUESTS], down[MAX_REQUESTS];
    int up_count = 0, down_count = 0;

    for (int i = 0; i < n; i++) {
        if (requests[i] >= start)
            up[up_count++] = requests[i];
        else
            down[down_count++] = requests[i];
    }

    qsort(up, up_count, sizeof(int), cmp);
    qsort(down, down_count, sizeof(int),cmp);

    // 处理右边请求
    for (int i = 0; i < up_count; i++) {
        total += abs(current - up[i]);
        current = up[i];
    }

    // 跳转到最左边（0），然后向右处理左边的请求
    if (down_count > 0) {
        total += abs(current - (max_track - 1));  // 到磁道尽头
        total += (max_track - 1);  // 跳转到0
        current = 0;

        for (int i = 0; i < down_count; i++) {
            total += abs(current - down[i]);
            current = down[i];
        }
    }

    return total/9;
}

int main() {
    // 教材示例数据（表11.2）
    int requests[] = {55,58,39,18,90,160,150,38,184};
    int n = sizeof(requests) / sizeof(requests[0]);
    int start = 100;           // 初始磁头位置
    int max_track = 200;      // 最大磁道号（假设0~199）

    printf("磁盘调度算法模拟实验\n");
    printf("------------------------\n");
    printf("请求序列: ");
    for (int i = 0; i < n; i++)
        printf("%d ", requests[i]);
    printf("\n起始磁头位置: %d\n", start);
    printf("磁道范围: 0 ~ %d\n\n", max_track - 1);

    printf("FIFO   平均寻道长度: %.1f\n", fifo(requests, n, start));
    printf("SSTF   平均寻道长度: %.1f\n", sstf(requests, n, start));
    printf("SCAN   平均寻道长度: %.1f\n", scan(requests, n, start, max_track));
    printf("C-SCAN 平均寻道长度: %.1f\n", cscan(requests, n, start, max_track));

    return 0;
}
