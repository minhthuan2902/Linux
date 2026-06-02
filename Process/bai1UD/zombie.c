#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t child_pid;

    // Tạo một tiến trình con
    child_pid = fork();

    if (child_pid < 0) {
        printf("Fork thất bại!\n");
        exit(1);
    }

    if (child_pid == 0) {
        // Đây là tiến trình con
        printf("Tiến trình CON (PID: %d) đang chạy...\n", getpid());
        printf("Tiến trình CON kết thúc ngay lập tức.\n");
        exit(0); 
    } else {
        // Đây là tiến trình cha
        printf("Tiến trình CHA (PID: %d) đang chạy.\n", getpid());
        printf("Tiến trình CHA sẽ ngủ trong 30 giây, không gọi hàm wait().\n");
        printf("Lúc này, tiến trình con sẽ trở thành Zombie.\n");
        
        // Ngủ 30 giây để bạn có đủ thời gian kiểm tra bảng tiến trình
        sleep(30);

        printf("Tiến trình CHA kết thúc. Zombie sẽ được tiến trình init/systemd thu dọn.\n");
    }

    return 0;
}
