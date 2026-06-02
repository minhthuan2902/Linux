#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096 // Tăng kích thước đệm để truyền file nhanh hơn

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // 1. Tạo Socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 2. Bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server đang mở cổng %d để đợi nhận file...\n", PORT);

    // 4. Accept
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Đã kết nối với Client gửi file!\n");

    // 5. Nhận tên file trước
    char filename[256] = {0};
    read(new_socket, filename, sizeof(filename));
    printf("Đang nhận file: %s\n", filename);

    // Tạo một file mới với tiền tố "received_" để lưu dữ liệu nhận được
    char out_filename[300];
    sprintf(out_filename, "received_%s", filename);
    
    // Mở file ở chế độ ghi nhị phân "wb"
    FILE *fp = fopen(out_filename, "wb");
    if (fp == NULL) {
        perror("Không thể tạo file để lưu");
        close(new_socket);
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 6. Đọc dữ liệu nhị phân từ socket và ghi vào file
    int bytes_received = 0;
    while ((bytes_received = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, sizeof(char), bytes_received, fp);
    }

    if (bytes_received < 0) {
        perror("Lỗi khi đang nhận dữ liệu file");
    }

    printf("Nhận file thành công và đã lưu thành: %s\n", out_filename);

    fclose(fp);
    close(new_socket);
    close(server_fd);
    return 0;
}
