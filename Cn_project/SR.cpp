#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SEQ 7                 // 序号空间 0~7
#define WINDOW_SIZE ((MAX_SEQ+1)/2) // 窗口大小 = 4
#define TOTAL_FRAMES 20           // 总共发送的帧数
#define LOSS_RATE 25              // 丢帧概率（百分比）

typedef struct {
    int seq;
    bool acked;
} Frame;

/* 判断 b 是否在 [a, c) 的循环区间内 */
bool between(int a, int b, int c) {
    return ((a <= b && b < c) ||
            (c < a && a <= b) ||
            (b < c && c < a));
}

/* 随机判断是否丢帧 */
bool frame_lost() {
    return (rand() % 100) < LOSS_RATE;
}

/* 打印窗口 */
void print_window(const char* name, int start) {
    printf("%s WINDOW: [ ", name);
    for (int i = 0; i < WINDOW_SIZE; i++)
        printf("%d ", (start + i) % (MAX_SEQ + 1));
    printf("]\n");
}

int main() {
    srand((unsigned)time(NULL));

    Frame send_buf[WINDOW_SIZE];
    bool recv_buf[WINDOW_SIZE] = {false};

    int ack_expected = 0;
    int next_frame_to_send = 0;
    int frame_expected = 0;
    int too_far = WINDOW_SIZE;

    int frames_sent = 0;
    int frames_acked = 0;

    printf("=== Selective Repeat Sliding Window Simulation ===\n\n");

    while (frames_acked < TOTAL_FRAMES) {

        /* 发送新帧 */
        while (frames_sent < TOTAL_FRAMES &&
               between(ack_expected, next_frame_to_send,
                       (ack_expected + WINDOW_SIZE) % (MAX_SEQ+1))) {

            int idx = next_frame_to_send % WINDOW_SIZE;
            send_buf[idx].seq = next_frame_to_send;
            send_buf[idx].acked = false;

            printf("[SEND ] Frame %d\n", next_frame_to_send);
            frames_sent++;
            next_frame_to_send = (next_frame_to_send + 1) % (MAX_SEQ+1);
        }

        /* 模拟接收 */
        int recv_seq = ack_expected;

        if (!frame_lost()) {
            printf("[RECV ] Frame %d received\n", recv_seq);

            if (between(frame_expected, recv_seq, too_far)) {
                recv_buf[recv_seq % WINDOW_SIZE] = true;

                while (recv_buf[frame_expected % WINDOW_SIZE]) {
                    printf("[DELIV] Frame %d delivered to network layer\n",
                           frame_expected);
                    recv_buf[frame_expected % WINDOW_SIZE] = false;
                    frame_expected = (frame_expected + 1) % (MAX_SEQ+1);
                    too_far = (too_far + 1) % (MAX_SEQ+1);
                }
            }

            /* 发送 ACK */
            printf("[ACK  ] ACK %d sent\n", recv_seq);
            send_buf[recv_seq % WINDOW_SIZE].acked = true;

        } else {
            printf("[LOSS ] Frame %d lost\n", recv_seq);
            printf("[RETX ] Retransmit Frame %d\n", recv_seq);
        }

        /* 处理 ACK，滑动发送窗口 */
        while (send_buf[ack_expected % WINDOW_SIZE].acked) {
            send_buf[ack_expected % WINDOW_SIZE].acked = false;
            ack_expected = (ack_expected + 1) % (MAX_SEQ+1);
            frames_acked++;
        }

        print_window("SEND", ack_expected);
        print_window("RECV", frame_expected);

        printf("--------------------------------------------\n");
    }

    printf("\n=== Simulation Finished ===\n");
    return 0;
}
