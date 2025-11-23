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

    // 1. 키 생성 ("chat" 파일이 있어야 함)
    key = ftok("chat", 65);
    if (key == -1) {
        perror("ftok error (make sure 'chat' file exists)");
        exit(1);
    }

    // 2. 큐 생성
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget error");
        exit(1);
    }

    printf("=== 채팅 송신 프로그램 (종료: exit) ===\n");

    while (1) {
        printf("입력: ");
        if (fgets(message.mtext, MSG_SIZE, stdin) == NULL) break;

        // 개행 문자 제거
        message.mtext[strcspn(message.mtext, "\n")] = '\0';

        if (strcmp(message.mtext, "exit") == 0) break;

        // 메시지 전송 (Type 1)
        message.mtype = 1;
        if (msgsnd(msgid, &message, sizeof(message.mtext), 0) == -1) {
            perror("msgsnd error");
            exit(1);
        }
    }

    // 큐 삭제
    msgctl(msgid, IPC_RMID, NULL);
    printf("송신 종료\n");
    return 0;
}
