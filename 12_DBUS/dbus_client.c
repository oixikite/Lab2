#include <stdio.h>
#include <stdlib.h>
#include <systemd/sd-bus.h>

int main(int argc, char *argv[]) {
    sd_bus *bus = NULL;
    sd_bus_error error = SD_BUS_ERROR_NULL;
    sd_bus_message *m = NULL;
    char *msg_to_send = "Hello D-Bus!";
    char *response;
    int r;

    if (argc > 1) {
        msg_to_send = argv[1];
    }

    // 1. 세션 버스 연결
    r = sd_bus_open_user(&bus);
    if (r < 0) {
        fprintf(stderr, "버스 연결 실패: %s\n", strerror(-r));
        return 1;
    }

    printf("[Client] 서버에 알림 전송 중: '%s'\n", msg_to_send);

    // 2. 메소드 호출 (원격 함수 실행)
    r = sd_bus_call_method(bus,
                           "org.example.NotificationService", // 서비스 이름
                           "/org/example/NotificationObject", // 객체 경로
                           "org.example.NotificationInterface", // 인터페이스
                           "Notify",                          // 메소드
                           &error,                            // 에러 저장소
                           &m,                                // 응답 저장소
                           "s",                               // 인자 타입 (String)
                           msg_to_send);                      // 실제 인자

    if (r < 0) {
        fprintf(stderr, "메소드 호출 실패: %s\n", error.message);
        return 1;
    }

    // 3. 응답 메시지 읽기
    r = sd_bus_message_read(m, "s", &response);
    if (r < 0) {
        fprintf(stderr, "응답 읽기 실패: %s\n", strerror(-r));
        return 1;
    }

    printf("[Client] 서버 응답: %s\n", response);

    sd_bus_error_free(&error);
    sd_bus_message_unref(m);
    sd_bus_unref(bus);

    return 0;
}
