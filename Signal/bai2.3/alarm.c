#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

static int alarm_fired = 0;

// Hàm xử lý khi nhận signal SIGALRM
void ding(int sig) {
    alarm_fired = 1;
}

int main() {
    pid_t pid;
    printf("alarm application starting\n");

    pid = fork(); // Tạo tiến trình con
    
    switch (pid) {
        case -1:
            perror("fork failed");
            exit(1);
        case 0:
            // Tiến trình con: Chờ 5 giây rồi gửi signal cho cha
            sleep(5);
            kill(getppid(), SIGALRM); 
            exit(0);
    }

    // Tiến trình cha thực hiện đoạn này:
    printf("waiting for alarm to go off\n");
    
    // Thiết lập hàm ding để xử lý SIGALRM
    signal(SIGALRM, ding);

    pause(); // Tạm dừng cho đến khi nhận được một tín hiệu bất kỳ

    if (alarm_fired) {
        printf("Ding!\n");
    }
    printf("done\n");
    exit(0);
}
