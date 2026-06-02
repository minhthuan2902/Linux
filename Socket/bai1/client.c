#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    // 1. Tạo Socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Lỗi tạo Socket \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Chuyển đổi địa chỉ IP sang dạng nhị phân (chạy local nên dùng 127.0.0.1)
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nĐịa chỉ IP không hợp lệ hoặc không được hỗ trợ \n");
        return -1;
    }

    // 2. Kết nối tới Server (Connect)
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nKết nối thất bại! Hãy chắc chắn Server đã chạy.\n");
        return -1;
    }
    printf("Đã kết nối thành công tới Server!\n");
    printf("-------------------------------------------\n");

    // 3. Tạo tiến trình con bằng fork() để chat song song
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // TIẾN TRÌNH CON: Chuyên GỬI tin nhắn tới Server
        while (1) {
            printf("[Client]: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            send(sock, buffer, strlen(buffer), 0);

            if (strncmp(buffer, "exit", 4) == 0) {
                printf("Đang ngắt kết nối...\n");
                break;
            }
        }
        close(sock);
        kill(getppid(), SIGKILL);
        exit(0);
    } else {
        // TIẾN TRÌNH CHA: Chuyên ĐỌC tin nhắn từ Server
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int valread = read(sock, buffer, BUFFER_SIZE);
            if (valread <= 0) {
                printf("\nServer đã đóng kết nối.\n");
                break;
            }
            printf("\n[Server]: %s", buffer);
            printf("[Client]: ");
            fflush(stdout);
        }
        close(sock);
        kill(pid, SIGKILL);
    }

    return 0;
}
