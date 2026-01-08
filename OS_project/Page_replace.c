#include <stdio.h>
#include <stdlib.h>

#define PAGE_STREAM_LEN 12
int page_stream[PAGE_STREAM_LEN] = {2, 3, 2, 1, 5, 2, 4, 5, 3, 2, 5, 2};
int frame_num = 3;

int search_future(int index, int page) {
    for (int i = index + 1; i < PAGE_STREAM_LEN; i++) {
        if (page_stream[i] == page)
            return i;
    }
    return PAGE_STREAM_LEN + 1; 
}

void OPT() {
    int memory[3] = {-1, -1, -1};
    int miss = 0;

    for (int i = 0; i < PAGE_STREAM_LEN; i++) {
        int page = page_stream[i];
        int found = 0;

        // 查找是否命中
        for (int j = 0; j < frame_num; j++) {
            if (memory[j] == page) {
                found = 1;
                break;
            }
        }

        if (!found) {
            // 查找空位
            int empty = -1;
            for (int j = 0; j < frame_num; j++) {
                if (memory[j] == -1) {
                    empty = j;
                    break;
                }
            }

            if (empty != -1) {
                memory[empty] = page;
            } else {
                // 寻找未来最晚使用页面
                int farthest = -1, index_to_replace = -1;
                for (int j = 0; j < frame_num; j++) {
                    int future = search_future(i, memory[j]);
                    if (future > farthest) {
                        farthest = future;
                        index_to_replace = j;
                    }
                }
                memory[index_to_replace] = page;
            }
            miss++;
        }

        // 打印内存状态
        printf("OPT Step %2d: ", i+1);
        for (int j = 0; j < frame_num; j++)
            memory[j] == -1 ? printf("- ") : printf("%d ", memory[j]);
        if (!found) printf(" (缺页)");
        printf("\n");
    }
    printf("OPT 缺页次数: %d\n\n", miss);
}

void LRU() {
    int memory[3] = {-1, -1, -1};
    int last_used[3] = {0}; // 上次使用时间
    int miss = 0;

    for (int i = 0; i < PAGE_STREAM_LEN; i++) {
        int page = page_stream[i];
        int found = 0;

        for (int j = 0; j < frame_num; j++) {
            if (memory[j] == page) {
                last_used[j] = i; // 更新访问时间
                found = 1;
                break;
            }
        }

        if (!found) {
            int empty = -1;
            for (int j = 0; j < frame_num; j++) {
                if (memory[j] == -1) {
                    empty = j;
                    break;
                }
            }

            if (empty != -1) {
                memory[empty] = page;
                last_used[empty] = i;
            } else {
                // 找出最久未使用
                int oldest = 0;
                for (int j = 1; j < frame_num; j++) {
                    if (last_used[j] < last_used[oldest])
                        oldest = j;
                }
                memory[oldest] = page;
                last_used[oldest] = i;
            }
            miss++;
        }

        printf("LRU Step %2d: ", i+1);
        for (int j = 0; j < frame_num; j++)
            memory[j] == -1 ? printf("- ") : printf("%d ", memory[j]);
        if (!found) printf(" (缺页)");
        printf("\n");
    }

    printf("LRU 缺页次数: %d\n\n", miss);
}

void FIFO() {
    int memory[3] = {-1, -1, -1};
    int next_replace = 0;
    int miss = 0;

    for (int i = 0; i < PAGE_STREAM_LEN; i++) {
        int page = page_stream[i];
        int found = 0;

        // 查找页面是否在内存中
        for (int j = 0; j < frame_num; j++) {
            if (memory[j] == page) {
                found = 1;
                break;
            }
        }

        if (!found) {
            // 缺页，需要替换
            memory[next_replace] = page;
            next_replace = (next_replace + 1) % frame_num;
            miss++;
        }

        // 打印当前内存状态
        printf("FIFO Step %2d: ", i+1);
        for (int j = 0; j < frame_num; j++) {
            if (memory[j] == -1) printf("- ");
            else printf("%d ", memory[j]);
        }
        if (!found) printf(" (缺页)");
        printf("\n");
    }

    printf("FIFO 缺页次数: %d\n\n", miss);
}

void Clock() {
    int memory[3] = {-1, -1, -1};
    int ref_bit[3] = {0};
    int pointer = 0;
    int miss = 0;

    for (int i = 0; i < PAGE_STREAM_LEN; i++) {
        int page = page_stream[i];
        int found = 0;

        for (int j = 0; j < frame_num; j++) {
            if (memory[j] == page) {
                ref_bit[j] = 1;
                found = 1;
                break;
            }
        }

        if (!found) {
            while (ref_bit[pointer] == 1) {
                ref_bit[pointer] = 0;
                pointer = (pointer + 1) % frame_num;
            }

            memory[pointer] = page;
            ref_bit[pointer] = 1;
            pointer = (pointer + 1) % frame_num;
            miss++;
        }

        printf("Clock Step %2d: ", i+1);
        for (int j = 0; j < frame_num; j++)
            memory[j] == -1 ? printf("- ") : printf("%d ", memory[j]);
        if (!found) printf(" (缺页)");
        printf("\n");
    }

    printf("Clock 缺页次数: %d\n\n", miss);
}

int main() {
    printf("=== 页面置换算法模拟 ===\n\n");
    OPT();
    LRU();
    FIFO();
    Clock();
    return 0;
}