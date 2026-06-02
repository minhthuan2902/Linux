#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

// Hàm xử lý khi nhận được signal
void catch_sig(int sig)
{
    printf("\nI received signal %d\n", sig);
}

int main() {
    // Thiết lập để bắt signal SIGINT (Ctrl+C)
    if (signal(SIGINT, catch_sig) == SIG_ERR)
    {
        perror("SIGINT error");
        exit(3);
    }

    printf("Process ID: %d\n", getpid());
    printf("Waiting for SIGINT (Press Ctrl+C)...\n");

    while (1) {
        sleep(1); 
    }
    return 0;
}
