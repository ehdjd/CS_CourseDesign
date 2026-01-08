#include <stdio.h>
#include <winsock2.h>
#include <process.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

volatile int running = 1;

// 客户端发送线程 
void client_send(void* arg) {
    SOCKET sock = (SOCKET)arg;
    char buf[100];

    while (running) {
        printf("客户端> ");
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            break;

        buf[strcspn(buf, "\n")] = 0;
        if (send(sock, buf, strlen(buf), 0) <= 0) {
            printf("发送失败\n");
            running = 0;
            break;
        }
    }
    _endthread();
}

// 客户端接收线程 
void client_recv(void* arg) {
    SOCKET sock = (SOCKET)arg;
    char buf[100];

    while (running) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            printf("\n服务器已断开连接\n");
            running = 0;
            break;
        }
        buf[n] = '\0';
        printf("\n服务器> %s\n客户端> ", buf);
    }
    _endthread();
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    SOCKADDR_IN addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(6000);

    connect(sock, (SOCKADDR*)&addr, sizeof(addr));
    printf("这里是客户端，已连接到服务器\n");

    _beginthread(client_send, 0, (void*)sock);
    _beginthread(client_recv, 0, (void*)sock);

    while (running) {
        Sleep(100);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
