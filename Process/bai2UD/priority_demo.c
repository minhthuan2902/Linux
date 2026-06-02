#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <errno.h>

int main() {
    int which = PRIO_PROCESS;
    id_t pid;
    int priority;

    // Lấy PID của chính tiến trình này
    pid = getpid();
    printf("PID hiện tại: %d\n", pid);

    // 1. Lấy độ ưu tiên (nice value) hiện tại
    // Lưu ý: getpriority có thể trả về -1 (là một giá trị hợp lệ), 
    // nên cần kiểm tra errno để biết có thực sự lỗi hay không.
    errno = 0;
    priority = getpriority(which, 0); 
    if (errno != 0) {
        perror("Lỗi getpriority");
        exit(1);
    }
    printf("Độ ưu tiên (Nice value) mặc định: %d\n", priority);

    // 2. Thay đổi độ ưu tiên thành 10 (giảm ưu tiên)
    printf("Đang thực hiện setpriority lên 10...\n");
    if (setpriority(which, 0, 10) == -1) {
        perror("Lỗi setpriority");
    }

    // 3. Kiểm tra lại sau khi thay đổi
    priority = getpriority(which, 0);
    printf("Độ ưu tiên sau khi thay đổi: %d\n", priority);

    // 4. Thử đặt độ ưu tiên cực cao (số âm) - thường sẽ lỗi nếu không dùng sudo
    printf("Thử đặt độ ưu tiên lên -5 (cần quyền root)...\n");
    if (setpriority(which, 0, -5) == -1) {
        printf("Thông báo: Không thể đặt priority -5 (Quyền bị từ chối).\n");
    } else {
        printf("Đặt priority -5 thành công!\n");
    }

    return 0;
}
