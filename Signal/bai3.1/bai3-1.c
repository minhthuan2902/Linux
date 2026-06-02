#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

// Hàm xử lý chung cho các signal
void handle_signal(int sig) {
    printf("\nTiến trình %d đã nhận được signal %d\n", getpid(), sig);

    // Nếu nhận SIGTERM (15), thoát chương trình
    if (sig == SIGTERM) {
        printf("Đang kết thúc tiến trình sạch sẽ...\n");
        exit(0);
    }
}

int main() {
    printf("--- Chương trình nhận Signal (Bài 3.1) ---\n");
    printf("PID của tiến trình hiện tại: %d\n", getpid());

    // Đăng ký các signal
    signal(SIGINT, handle_signal);  // Ctrl+C
    signal(SIGTERM, handle_signal); // Lệnh kill
    signal(SIGTSTP, handle_signal); // Ctrl+Z

    // Thử bắt SIGKILL để kiểm chứng
    if (signal(SIGKILL, handle_signal) == SIG_ERR) {
        printf("Lưu ý: Không thể bắt signal SIGKILL (theo quy định Linux).\n");
    }

    printf("Đang chờ nhận signal... (Dùng Ctrl+C hoặc lệnh kill)\n");

    while (1) {
        sleep(1);
    }
    return 0;
}
