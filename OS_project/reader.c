#include <stdio.h>
#include <windows.h>

int readCount = 0;
int reader = 3;
int writer = 2;
HANDLE mutex;    // 保护 readCount 的互斥信号量
HANDLE rw_sem;   // 控制写者写入的信号量


void READUNIT(int id) {
    printf("Reader %d is reading...\n", id);
    Sleep(1000); 
}

void WRITEUNIT(int id) {
    printf("Writer %d is writing...\n", id);
    Sleep(1500);
}

DWORD WINAPI Reader(LPVOID param) {
    int id = (int)(size_t)param;
    while (1) {
        WaitForSingleObject(mutex, INFINITE);        // P(mutex)
        readCount++;   
        if (readCount == 1) {
            WaitForSingleObject(rw_sem, INFINITE);   // P(rw_sem)：
        }
        ReleaseMutex(mutex);                         // V(mutex)

        READUNIT(id);

        WaitForSingleObject(mutex, INFINITE);        // P(mutex)
        readCount--;
        if (readCount == 0) {
            ReleaseSemaphore(rw_sem, 1, NULL);       // V(rw_sem)：
        }
        ReleaseMutex(mutex);                         // V(mutex)

        Sleep(500);
    }
    return 0;
}

DWORD WINAPI Writer(LPVOID param) {
    int id = (int)(size_t)param;
    while (1) {
        WaitForSingleObject(rw_sem, INFINITE);       // P(rw_sem)

        WRITEUNIT(id);

        ReleaseSemaphore(rw_sem, 1, NULL);           // V(rw_sem)

        Sleep(1000);
    }
    return 0;
}

int main() {
    // 初始化信号量
    mutex = CreateMutex(NULL, FALSE, NULL); // 创建互斥信号量
    rw_sem = CreateSemaphore(NULL, 1, 1, NULL);

    // 创建多个读者和写者线程
    for (int i = 0; i < reader; i++) {
        CreateThread(NULL, 0, Reader, (LPVOID)(size_t)i, 0, NULL);
    }
    for (int i = 0; i < writer; i++) {
        CreateThread(NULL, 0, Writer, (LPVOID)(size_t)i, 0, NULL);
    }

    // 阻塞主线程，防止提前退出
    Sleep(INFINITE);

    return 0;
}
