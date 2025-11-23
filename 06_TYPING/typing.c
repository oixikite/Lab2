#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 256

// 문장 파일 읽기 함수
int load_sentences(const char *filename, char sentences[][MAX_SENTENCE_LENGTH], int max_sentences) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("파일을 열 수 없습니다");
        return -1;
    }

    int count = 0;
    while (count < max_sentences && fgets(sentences[count], MAX_SENTENCE_LENGTH, file)) {
        // 문장 끝의 개행 문자 제거
        sentences[count][strcspn(sentences[count], "\n")] = '\0';
        if (strlen(sentences[count]) > 0) { // 빈 줄 제외
            count++;
        }
    }
    fclose(file);
    return count;
}

int main() {
    char sentences[10][MAX_SENTENCE_LENGTH]; // 최대 10개의 문장 저장
    int sentence_count = load_sentences("sentences.txt", sentences, 10);

    if (sentence_count <= 0) {
        printf("문장을 로드할 수 없습니다. 프로그램을 종료합니다.\n");
        return 1;
    }

    printf("타자 연습 프로그램에 오신 것을 환영합니다!\n");
    printf("문장을 정확히 입력하세요. 시작하려면 Enter를 누르세요.\n");
    getchar(); // Enter 대기

    int total_errors = 0;
    int total_words = 0; // 공백 기준 단어 수 (또는 5글자 기준)
    double total_time = 0.0;

    for (int i = 0; i < sentence_count; i++) {
        printf("\n문장 %d: %s\n", i + 1, sentences[i]);
        
        char user_input[MAX_SENTENCE_LENGTH];
        printf("입력 :  ");

        // 입력 시작 시간 기록
        struct timespec start_time, end_time;
        clock_gettime(CLOCK_MONOTONIC, &start_time);

        if (fgets(user_input, MAX_SENTENCE_LENGTH, stdin) == NULL) {
            break;
        }

        // 입력 종료 시간 기록
        clock_gettime(CLOCK_MONOTONIC, &end_time);

        // 입력 끝의 개행 문자 제거
        user_input[strcspn(user_input, "\n")] = '\0';

        // 시간 계산 (초 단위)
        double elapsed_time = (end_time.tv_sec - start_time.tv_sec) +
                              (end_time.tv_nsec - start_time.tv_nsec) / 1e9;
        total_time += elapsed_time;

        // 오류 계산
        int errors = 0;
        int len_origin = strlen(sentences[i]);
        int len_input = strlen(user_input);


        for (int j = 0; j < check_len; j++) {
            // 길이가 다르면 그 뒷부분은 모두 에러 처리하거나, 
            // 범위 내에서만 비교하고 길이 차이만큼 에러 추가
            if (j >= len_origin || j >= len_input || sentences[i][j] != user_input[j]) {
                errors++;
            }
        }
        total_errors += errors;

        // 단어 수 계산 (공백 기준) - WPM 계산용
        // 간단하게 문자 수 / 5 로 계산하는 것이 표준 WPM 계산법입니다.
        // 여기서는 입력한 문자 수를 누적합니다.
        total_words += len_input; 
    }

    // 평균 WPM 계산 (표준 공식: (전체 문자 수 / 5) / (전체 시간(분)))
    // 참고하신 코드의 로직(단어 수 / 초 * 60)을 따릅니다.
    // 다만, total_words를 '문자 수'로 잡았으므로 / 5.0을 해줍니다.
    double wpm = (total_time > 0) ? ((total_words / 5.0) / (total_time / 60.0)) : 0.0;

    // 최종 결과 출력
    printf("\n=== 최종 결과 ===\n");
    printf("총 걸린 시간: %.2f초\n", total_time);
    printf("총 오류: %d회\n", total_errors);
    printf("평균 분당 타자수: %.2f WPM\n", wpm);

    return 0;
}
