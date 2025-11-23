#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    printf("1. [Parent] 프로세스 생성 시작 (PID: %d)\n", getpid());

    // 프로세스 복제 (fork)
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) { 
        // ================= [자식 프로세스] =================
        printf("2. [Child] 자식 프로세스 시작 (PID: %d, Parent: %d)\n", getpid(), getppid());
        printf("3. [Child] 'ls -l' 명령어 실행 준비...\n");
        
        // execl을 사용하여 현재 프로세스 이미지를 'ls' 명령어로 교체
        execl("/bin/ls", "ls", "-l", NULL);
        
        // exec가 성공하면 아래 코드는 실행되지 않음
        perror("Exec failed");
        exit(1);
    } else { 
        // ================= [부모 프로세스] =================
        printf("4. [Parent] 자식(PID: %d)이 종료되길 기다리는 중...\n", pid);
        
        // 자식 프로세스가 종료될 때까지 대기 (wait)
        wait(&status);

        if (WIFEXITED(status)) {
            printf("5. [Parent] 자식이 정상 종료됨 (종료 코드: %d)\n", WEXITSTATUS(status));
        } else {
            printf("5. [Parent] 자식이 비정상 종료됨\n");
        }
    }

    return 0;
}
