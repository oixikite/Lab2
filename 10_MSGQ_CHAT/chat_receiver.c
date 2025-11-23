#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_SIZE 100

struct msgbuf {
    long mtype;
    char mtext[MSG_SIZE];
};

int main() {
    key_t key;
    int msgid;
    struct msgbuf message;

    // 1. 키 생성
    key = ftok("chat", 65);
    if (key == -1) {
        perror("ftok error");
        exit(1);
    }

    // 2. 큐 접근
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget error");
        exit(1);
    }

    printf("=== 채팅 수신 프로그램 (종료: Ctrl+C) ===\n");

    while (1) {
        // 메시지 수신 (Type 1, 대기 모드)
        if (msgrcv(msgid, &message, sizeof(message.mtext), 1, 0) == -1) {
            printf("메시지 큐가 종료되었습니다.\n");
            break;
        }
        printf("[받음]: %s\n", message.mtext);
    }

    return 0;
}
