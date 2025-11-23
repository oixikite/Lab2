#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// 시그널이 발생했을 때 실행될 핸들러 함수
void my_sig_handler(int signo) {
    if (signo == SIGINT) {
        printf("\n[Signal] Ctrl+C(SIGINT)를 감지했습니다!\n");
        printf("[Signal] 하지만 종료하지 않고 계속 실행합니다. (종료하려면 Ctrl+Z)\n");
    }
}

int main() {
    struct sigaction act;

    // 핸들러 함수 지정
    act.sa_handler = my_sig_handler;
    sigemptyset(&act.sa_mask); // 시그널 마스크 초기화
    act.sa_flags = 0;

    // SIGINT (Ctrl+C) 시그널에 대해 act 행동을 등록
    if (sigaction(SIGINT, &act, NULL) < 0) {
        perror("sigaction error");
        return 1;
    }

    printf("프로그램이 실행 중입니다. Ctrl+C를 눌러보세요...\n");

    int i = 0;
    while (1) {
        printf("Processing... %d\n", i++);
        sleep(1); // 1초 대기
        
        if (i >= 10) {
            printf("10초가 지나 프로그램을 자동 종료합니다.\n");
            break;
        }
    }

    return 0;
}
