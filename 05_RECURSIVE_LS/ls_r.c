#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void list_dir(const char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
    char new_path[1024];

    // 디렉토리 열기
    if (!(dir = opendir(path))) {
        return;
    }

    // 항목 읽기
    while ((entry = readdir(dir)) != NULL) {
        // 무한 루프 방지: 현재(.)와 상위(..) 디렉토리는 건너뜀
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // 전체 경로 만들기 (예: "폴더/파일이름")
        snprintf(new_path, sizeof(new_path), "%s/%s", path, entry->d_name);

        // 파일 정보 읽기 (lstat 사용)
        if (lstat(new_path, &file_stat) < 0) {
            perror("lstat error");
            continue;
        }

        // 경로 출력
        printf("%s\n", new_path);

        // 만약 디렉토리라면(S_ISDIR), 재귀적으로 함수 호출
        if (S_ISDIR(file_stat.st_mode)) {
            list_dir(new_path);
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *target_dir = (argc > 1) ? argv[1] : ".";
    
    printf("Scanning directory: %s\n", target_dir);
    list_dir(target_dir);

    return 0;
}
