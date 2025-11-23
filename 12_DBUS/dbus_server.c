#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <systemd/sd-bus.h>

// 클라이언트가 "Notify" 메소드를 호출하면 실행될 함수
static int method_notify(sd_bus_message *m, void *userdata, sd_bus_error *ret_error) {
    char *message;
    char response[256];
    int r;

    // 1. 클라이언트가 보낸 메시지 읽기 ("s": string 타입)
    r = sd_bus_message_read(m, "s", &message);
    if (r < 0) {
        fprintf(stderr, "메시지 읽기 실패: %s\n", strerror(-r));
        return r;
    }

    printf("[Server] 알림 도착: %s\n", message);

    // 2. 응답 메시지 생성
    snprintf(response, sizeof(response), "알림('%s')이 성공적으로 처리되었습니다.", message);

    // 3. 클라이언트에게 응답 전송
    return sd_bus_reply_method_return(m, "s", response);
}

// D-Bus 인터페이스 정의 (VTable)
static const sd_bus_vtable notification_vtable[] = {
    SD_BUS_VTABLE_START(0),
    // "Notify" 메소드 정의: 입력(s), 출력(s), 핸들러(method_notify)
    SD_BUS_METHOD("Notify", "s", "s", method_notify, SD_BUS_VTABLE_UNPRIVILEGED),
    SD_BUS_VTABLE_END
};

int main() {
    sd_bus_slot *slot = NULL;
    sd_bus *bus = NULL;
    int r;

    // 1. 사용자 세션 버스에 연결
    r = sd_bus_open_user(&bus);
    if (r < 0) {
        fprintf(stderr, "버스 연결 실패: %s\n", strerror(-r));
        return 1;
    }

    // 2. 객체와 인터페이스 등록
    r = sd_bus_add_object_vtable(bus,
                                 &slot,
                                 "/org/example/NotificationObject",  // 객체 경로
                                 "org.example.NotificationInterface", // 인터페이스 이름
                                 notification_vtable,
                                 NULL);
    if (r < 0) {
        fprintf(stderr, "객체 등록 실패: %s\n", strerror(-r));
        return 1;
    }

    // 3. 서비스 이름 요청 (도메인 이름처럼 고유해야 함)
    r = sd_bus_request_name(bus, "org.example.NotificationService", 0);
    if (r < 0) {
        fprintf(stderr, "이름 요청 실패: %s\n", strerror(-r));
        return 1;
    }

    printf("[Server] D-Bus 알림 서비스 시작... (Ctrl+C로 종료)\n");

    // 4. 이벤트 루프 (요청 대기)
    while (1) {
        r = sd_bus_process(bus, NULL);
        if (r < 0) {
            fprintf(stderr, "버스 처리 실패: %s\n", strerror(-r));
            return 1;
        }
        if (r > 0) continue; // 처리할 작업이 있으면 계속 진행

        r = sd_bus_wait(bus, (uint64_t) -1); // 대기
        if (r < 0) {
            fprintf(stderr, "대기 실패: %s\n", strerror(-r));
            return 1;
        }
    }

    // 정리 (여기까지 도달하지 않음)
    sd_bus_slot_unref(slot);
    sd_bus_unref(bus);
    return 0;
}
