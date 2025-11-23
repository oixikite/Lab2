#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // 인자 확인
    if (argc != 3) {
        printf("사용법: %s <원본파일> <복사본>\n", argv[0]);
        return 1;
    }

    const char *src_file = argv[1];
    const char *dst_file = argv[2];

    // 1. 원본 파일 열기 (읽기 전용)
    int fdin = open(src_file, O_RDONLY);
    if (fdin < 0) {
        perror("open src failed");
        return 1;
    }

    // 파일 크기 알아내기 (fstat)
    struct stat statbuf;
    if (fstat(fdin, &statbuf) < 0) {
        perror("fstat failed");
        return 1;
    }
    off_t filesize = statbuf.st_size;

    // 2. 대상 파일 열기 (쓰기/생성/초기화)
    int fdout = open(dst_file, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fdout < 0) {
        perror("open dst failed");
        return 1;
    }

    // [중요] 대상 파일의 물리적 크기를 원본 크기만큼 늘림
    // 빈 파일에 mmap을 하면 'Bus Error'가 발생함
    if (ftruncate(fdout, filesize) < 0) {
        perror("ftruncate failed");
        return 1;
    }

    // 3. 메모리 매핑 (mmap)
    // 원본 파일 -> 읽기 전용 메모리 매핑
    void *src_map = mmap(NULL, filesize, PROT_READ, MAP_SHARED, fdin, 0);
    if (src_map == MAP_FAILED) {
        perror("mmap src failed");
        return 1;
    }

    // 대상 파일 -> 읽기/쓰기 메모리 매핑
    void *dst_map = mmap(NULL, filesize, PROT_READ | PROT_WRITE, MAP_SHARED, fdout, 0);
    if (dst_map == MAP_FAILED) {
        perror("mmap dst failed");
        return 1;
    }

    // 4. 메모리 복사 (파일 I/O 함수 대신 memcpy 사용)
    printf("메모리 매핑을 이용해 복사 중... (%ld bytes)\n", filesize);
    memcpy(dst_map, src_map, filesize);

    // 5. 정리 (매핑 해제 및 파일 닫기)
    // 변경된 내용이 디스크에 동기화됨 (munmap 시점 혹은 OS 정책에 따라)
    munmap(src_map, filesize);
    munmap(dst_map, filesize);
    
    close(fdin);
    close(fdout);

    printf("복사 완료!\n");
    return 0;
}
