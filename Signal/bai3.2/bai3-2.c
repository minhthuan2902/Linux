#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

// Hàm xử lý tín hiệu SIGCHLD
void handle_child(int sig) {
    // waitpid với tùy chọn WNOHANG giúp thu dọn xác tiến trình con 
    // mà không làm tiến trình cha bị dừng lại (block)
    while (waitpid(-1, NULL, WNOHANG) > 0);
    printf("\n[Cha] Đã nhận tín hiệu SIGCHLD (%d) và thu dọn tiến trình con kết thúc.\n", sig);
}

int main() {
    pid_t pid;

    // Đăng ký hàm handle_child để xử lý tín hiệu SIGCHLD
    // Tín hiệu này được Kernel gửi cho cha khi con chết hoặc dừng
    signal(SIGCHLD, handle_child);

    pid = fork(); // Tạo tiến trình con

    if (pid < 0) {
        perror("Fork thất bại");
        exit(1);
    } 
    else if (pid == 0) {
        // Khối lệnh dành cho TIẾN TRÌNH CON
        printf("[Con] Đang chạy với PID: %d\n", getpid());
        printf("[Con] Sẽ làm việc trong 3 giây...\n");
        sleep(3);
        printf("[Con] Đã hoàn thành công việc và thoát.\n");
        exit(0);
    } 
    else {
        // Khối lệnh dành cho TIẾN TRÌNH CHA
        printf("[Cha] Đang chạy với PID: %d\n", getpid());
        printf("[Cha] Đang làm các công việc khác, không cần đợi con...\n");
        
        // Vòng lặp giả lập công việc của cha
        while (1) {
            printf("[Cha] Đang xử lý dữ liệu...\n");
            sleep(2);
        }
    }

    return 0;
}
