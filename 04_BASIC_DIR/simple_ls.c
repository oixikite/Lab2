#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *entry;
    // 인자가 없으면 현재 디렉토리("."), 있으면 해당 디렉토리
    const char *target_dir = (argc > 1) ? argv[1] : ".";

    // 1. 디렉토리 열기 (opendir)
    if ((dir = opendir(target_dir)) == NULL) {
        perror("opendir error");
        exit(1);
    }

    printf("=== Directory Listing: %s ===\n", target_dir);

    // 2. 디렉토리 항목 읽기 (readdir)
    while ((entry = readdir(dir)) != NULL) {
        // entry->d_name: 파일 이름
        printf("%s\n", entry->d_name);
    }

    // 3. 디렉토리 닫기 (closedir)
    closedir(dir);

    return 0;
}
