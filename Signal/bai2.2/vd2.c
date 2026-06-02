#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    // Thiết lập để lờ đi (ignore) signal SIGINT (Ctrl+C) [cite: 82]
    // SIG_IGN là hằng số báo cho hệ điều hành bỏ qua tín hiệu này [cite: 50]
    if (signal(SIGINT, SIG_IGN) == SIG_ERR)
    {
        perror("SIGINT error");
        exit(3);
    }

    printf("Process ID: %d\n", getpid());
    printf("This process is ignoring SIGINT (Ctrl+C). Try pressing it!\n");

    // Vòng lặp vô tận để giữ tiến trình chạy [cite: 85]
    while (1) {
        sleep(1);
    }
    return 0;
}
