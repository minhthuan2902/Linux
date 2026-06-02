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
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // 1. Tạo Socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Chấp nhận kết nối từ mọi IP (gồm cả localhost)
    address.sin_port = htons(PORT);

    // 2. Gắn Socket với IP và Port (Bind)
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Lắng nghe kết nối (Listen)
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server đang đợi kết nối từ Client tại cổng %d...\n", PORT);

    // 4. Chấp nhận kết nối (Accept)
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Kết nối thành công với Client!\n");
    printf("-------------------------------------------\n");

    // 5. Tạo tiến trình con bằng fork() để chat song song
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // TIẾN TRÌNH CON: Chuyên ĐỌC tin nhắn từ Client
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int valread = read(new_socket, buffer, BUFFER_SIZE);
            if (valread <= 0) {
                printf("\nClient đã ngắt kết nối.\n");
                break;
            }
            printf("\n[Client]: %s", buffer);
            printf("[Server]: "); // Giữ lại prompt nhập liệu
            fflush(stdout);
        }
        close(new_socket);
        kill(getppid(), SIGKILL); // Đóng tiến trình cha nếu con kết thúc
        exit(0);
    } else {
        // TIẾN TRÌNH CHA: Chuyên GỬI tin nhắn tới Client
        while (1) {
            printf("[Server]: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            send(new_socket, buffer, strlen(buffer), 0);
            
            if (strncmp(buffer, "exit", 4) == 0) {
                printf("Đang đóng kết nối...\n");
                break;
            }
        }
        close(new_socket);
        close(server_fd);
        kill(pid, SIGKILL); // Đóng tiến trình con nếu cha kết thúc
    }

    return 0;
}
