#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/select.h>

#define BUFSIZE 1024

int main() {
    int p1[2]; // Parent -> Child (p1[1]: Write, p1[0]: Read)
    int p2[2]; // Child -> Parent (p2[1]: Write, p2[0]: Read)
    pid_t pid;
    char buf[BUFSIZE];
    fd_set inputs, temp_inputs;
    int max_fd;

    // 1. 파이프 2개 생성
    if (pipe(p1) == -1 || pipe(p2) == -1) {
        perror("Pipe creation failed");
        return 1;
    }

    // 2. 프로세스 분기
    pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        return 1;
    }

    if (pid > 0) { // ================= [Parent Process] =================
        close(p1[0]); // Read 닫기
        close(p2[1]); // Write 닫기

        printf("===========================================\n");
        printf("[System] 채팅 시작! (Parent PID: %d)\n", getpid());
        printf("===========================================\n");

        FD_ZERO(&inputs);
        FD_SET(STDIN_FILENO, &inputs); 
        FD_SET(p2[0], &inputs);        
        max_fd = (p2[0] > STDIN_FILENO ? p2[0] : STDIN_FILENO) + 1;

        while (1) {
            temp_inputs = inputs;
            if (select(max_fd, &temp_inputs, NULL, NULL, NULL) < 0) {
                perror("select error");
                break;
            }

            // 1) 키보드 입력 -> Child에게 전송
            if (FD_ISSET(STDIN_FILENO, &temp_inputs)) {
                int n = read(STDIN_FILENO, buf, BUFSIZE);
                if (n > 0) {
                    write(p1[1], buf, n);
                }
            }

            // 2) Child 메시지 수신 -> 화면 출력
            if (FD_ISSET(p2[0], &temp_inputs)) {
                int n = read(p2[0], buf, BUFSIZE);
                if (n <= 0) break; 
                buf[n] = '\0';
                printf("[Child]: %s", buf);
            }
        }
    } else { // ================= [Child Process] =================
        close(p1[1]); // Write 닫기
        close(p2[0]); // Read 닫기

        FD_ZERO(&inputs);
        FD_SET(STDIN_FILENO, &inputs); 
        FD_SET(p1[0], &inputs);        
        max_fd = (p1[0] > STDIN_FILENO ? p1[0] : STDIN_FILENO) + 1;

        while (1) {
            temp_inputs = inputs;
            if (select(max_fd, &temp_inputs, NULL, NULL, NULL) < 0) {
                break;
            }

            // 1) 키보드 입력 -> Parent에게 전송
            if (FD_ISSET(STDIN_FILENO, &temp_inputs)) {
                int n = read(STDIN_FILENO, buf, BUFSIZE);
                if (n > 0) {
                    write(p2[1], buf, n);
                }
            }

            // 2) Parent 메시지 수신 -> 화면 출력
            if (FD_ISSET(p1[0], &temp_inputs)) {
                int n = read(p1[0], buf, BUFSIZE);
                if (n <= 0) break; 
                buf[n] = '\0';
                printf("[Parent]: %s", buf);
            }
        }
    }

    return 0;
}
