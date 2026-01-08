#include <stdio.h>
#include <winsock2.h>
#include <process.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

volatile int running = 1;

/* 服务器发送线程 */
void server_send(void* arg) {
    SOCKET sock = (SOCKET)arg;
    char buf[100];

    while (running) {
        printf("服务器> ");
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

/* 服务器接收线程 */
void server_recv(void* arg) {
    SOCKET sock = (SOCKET)arg;
    char buf[100];

    while (running) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            printf("\n客户端已断开连接\n");
            running = 0;
            break;
        }
        buf[n] = '\0';
        printf("\n客户端> %s\n服务器> ", buf);
    }
    _endthread();
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, 0);

    SOCKADDR_IN addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(6000);

    bind(listenSock, (SOCKADDR*)&addr, sizeof(addr));
    listen(listenSock, 1);

    printf("服务器启动，等待连接...\n");

    SOCKET connSock = accept(listenSock, NULL, NULL);
    printf("客户端已连接\n");

    _beginthread(server_send, 0, (void*)connSock);
    _beginthread(server_recv, 0, (void*)connSock);

    /* 主线程等待会话结束 */
    while (running) {
        Sleep(100);
    }

    closesocket(connSock);
    closesocket(listenSock);
    WSACleanup();
    return 0;
}
