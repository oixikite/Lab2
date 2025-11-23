#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <sys/wait.h>

#define SEM_NAME "/my_sem_test"

void print_message(const char *msg, sem_t *sem) {
    // 1. 세마포어 대기 (Lock): 키를 얻을 때까지 멈춤
    // 이미 누군가 쓰고 있다면 여기서 풀릴 때까지 기다림
    sem_wait(sem);

    // --- 임계 구역 (Critical Section) 시작 ---
    printf("[Lock] %s 진입\n", msg);
    for (int i = 0; i < 3; i++) {
        printf("  %s: 작업 중... (%d/3)\n", msg, i + 1);
        sleep(1); // 작업 시늉
    }
    printf("[Unlock] %s 퇴장\n\n", msg);
    // --- 임계 구역 끝 ---

    // 2. 세마포어 반납 (Unlock): 다음 사람을 위해 키를 둠
    sem_post(sem);
}

int main() {
    sem_t *sem;
    pid_t pid;

    // 1. 세마포어 생성 (초기값 1: 한 번에 한 프로세스만 입장 가능)
    // O_CREAT: 없으면 생성, 0644: 권한
    sem = sem_open(SEM_NAME, O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open failed");
        return 1;
    }

    printf("세마포어 생성 완료. 프로세스 분기 시작...\n\n");

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // [자식 프로세스]
        print_message("자식(Child)", sem);
        
        // 자식은 세마포어를 다 쓰고 닫음
        sem_close(sem);
        return 0;
    } else {
        // [부모 프로세스]
        print_message("부모(Parent)", sem);

        // 자식이 끝날 때까지 대기
        wait(NULL);

        // 3. 정리 (닫기 및 삭제)
        sem_close(sem);
        sem_unlink(SEM_NAME); // 시스템에서 세마포어 파일 삭제
        printf("세마포어 정리 완료.\n");
    }

    return 0;
}
