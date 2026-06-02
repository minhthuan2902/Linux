#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[]) {
    // KIỂM TRA BẠN CÓ NHẬP IP KHI CHẠY KHÔNG
    if (argc < 2) {
        printf("Sử dụng cấu trúc: %s <Địa_chỉ_IP_Server_Mạng_LAN>\n", argv[0]);
        printf("Ví dụ: %s 192.168.1.5\n", argv[0]);
        return -1;
    }

    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Lỗi tạo Socket \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // LẤY IP TỪ ĐỐI SỐ ĐƯỢC TRUYỀN VÀO (argv[1]) THAY VÌ FIX CỨNG 127.0.0.1
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        printf("\nĐịa chỉ IP không hợp lệ hoặc không đúng định dạng\n");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nKết nối thất bại! Hãy kiểm tra lại IP hoặc Tường lửa (Firewall) của Server.\n");
        return -1;
    }
    printf("Đã kết nối thành công tới Server mạng LAN (%s)!\n", argv[1]);
    printf("-------------------------------------------\n");

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // TIẾN TRÌNH CON: GỬI TIN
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
        // TIẾN TRÌNH CHA: ĐỌC TIN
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
