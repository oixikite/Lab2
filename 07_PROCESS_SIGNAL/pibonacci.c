#include <stdio.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>

void start(int signo);
sigjmp_buf jbuf; // 프로그램의 실행 상태(문맥)를 저장할 버퍼

int main() {
    struct sigaction act;
    int cur_i, past_i, tmp_i;

    // 1. 핸들러 설정
    act.sa_handler = start;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGINT, &act, NULL);

    // 2. 현재 위치 저장 (sigsetjmp)
    // 처음 실행될 때는 0을 반환하지만, 
    // 나중에 시그널이 발생해 siglongjmp로 돌아오면 1을 반환함
    if (sigsetjmp(jbuf, 1) == 0) {
        printf("프로그램 시작 (피보나치 수열 출력)\n");
    } else {
        printf("\n[!] 시그널 감지! 처음으로 돌아갑니다...\n");
    }

    // 3. 수열 변수 초기화 (여기로 돌아오면 다시 1부터 시작)
    cur_i = 1;
    past_i = 1;

    while (1) {
        printf("%d\n", cur_i);
        tmp_i = cur_i;
        cur_i += past_i;
        past_i = tmp_i;
        sleep(1); // 1초 대기
    }
}

// 시그널 핸들러
void start(int signo) {
    // jbuf에 저장된 위치(sigsetjmp 호출 지점)로 점프
    // 1을 반환값으로 전달
    siglongjmp(jbuf, 1); 
}
