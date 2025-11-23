#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    int fd;
    struct flock testlock;
    int pid;

    // 1. 잠금 구조체 초기화 (쓰기 잠금 설정)
    testlock.l_type = F_WRLCK;      // 쓰기 잠금 (Write Lock)
    testlock.l_whence = SEEK_SET;   // 파일 시작부터
    testlock.l_start = 0;           // 0번지부터
    testlock.l_len = 10;            // 10바이트 길이만큼 잠금

    // 2. 파일 열기 (없으면 생성)
    fd = open("testlock_data", O_RDWR | O_CREAT, 0666);
    if (fd < 0) {
        perror("open failed");
        exit(1);
    }

    // 3. 부모 프로세스: 잠금 시도 (F_SETLKW: 잠금 될 때까지 대기)
    if (fcntl(fd, F_SETLKW, &testlock) == -1) {
        perror("parent: locking");
        exit(1);
    }
    printf("parent: locked record\n");

    // 4. 자식 프로세스 생성
    pid = fork();

    if (pid == 0) { 
        // ================= [자식 프로세스] =================
        testlock.l_len = 5; // 자식은 5바이트만 잠금 시도

        // 부모가 잠금을 걸고 있으므로, 자식은 여기서 대기함 (Blocking)
        if (fcntl(fd, F_SETLKW, &testlock) == -1) {
            perror("child: locking");
            exit(1);
        }
        
        // 부모가 종료되어 잠금이 풀리면 실행됨
        printf("child: locked\n");
        sleep(5);
        printf("child: exiting\n");
    } 
    else if (pid > 0) { 
        // ================= [부모 프로세스] =================
        sleep(5); // 5초간 작업 수행 (잠금 유지 중)
        printf("parent: exiting\n");
        
        // 부모가 종료되면 OS가 자동으로 잠금을 해제함
    } 
    else {
        perror("fork failed");
    }

    return 0;
}
