#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/file.h> // flock을 위해 필요
#include <sys/wait.h>

int main() {
    int fd;
    int pid;

    // 파일 열기 (없으면 생성)
    fd = open("lock.txt", O_RDWR | O_CREAT, 0666);
    if (fd < 0) {
        perror("Open failed");
        return 1;
    }

    printf("부모: 파일 열기 성공. 자식 생성 중...\n");
    pid = fork();

    if (pid == 0) { 
        // ================= [자식 프로세스] =================
        sleep(1); // 부모가 먼저 잠글 시간을 줌
        printf("  [자식] 잠금 시도 중... (부모가 끝날 때까지 대기)\n");
        
        // 배타적 잠금 (LOCK_EX) - 누군가 잡고 있으면 대기함
        if (flock(fd, LOCK_EX) == -1) {
            perror("  [자식] Flock failed");
            return 1;
        }
        
        printf("  [자식] 잠금 획득! 작업 시작.\n");
        sleep(2); // 작업 시늉
        printf("  [자식] 작업 완료. 잠금 해제.\n");
        
        // 잠금 해제 (LOCK_UN)
        flock(fd, LOCK_UN);
    } 
    else { 
        // ================= [부모 프로세스] =================
        printf("[부모] 잠금 시도 중...\n");
        
        // 배타적 잠금 (LOCK_EX)
        if (flock(fd, LOCK_EX) == -1) {
            perror("[부모] Flock failed");
            return 1;
        }
        
        printf("[부모] 잠금 획득! 3초간 중요한 작업 중...\n");
        sleep(3); // 3초간 잠금 유지
        printf("[부모] 작업 완료. 잠금 해제.\n");
        
        flock(fd, LOCK_UN);
        wait(NULL); // 자식 종료 대기
    }

    close(fd);
    return 0;
}
