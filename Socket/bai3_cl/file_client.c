#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096

int main(int argc, char const *argv[]) {
    // Cấu trúc chạy: ./file_client <IP_Server> <Đường_dẫn_file>
    if (argc < 3) {
        printf("Sử dụng cấu trúc: %s <IP_Server> <Tên_File_Gửi>\n", argv[0]);
        return -1;
    }

    const char *server_ip = argv[1];
    const char *filepath = argv[2];

    // Mở file cần gửi ở chế độ đọc nhị phân "rb"
    FILE *fp = fopen(filepath, "rb");
    if (fp == NULL) {
        perror("Lỗi không mở được file cần gửi");
        return -1;
    }

    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    // 1. Tạo Socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Lỗi tạo Socket \n");
        fclose(fp);
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        printf("\nĐịa chỉ IP không hợp lệ\n");
        fclose(fp);
        return -1;
    }

    // 2. Kết nối tới Server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nKết nối thất bại! Hãy chắc chắn Server đã mở cổng và cấu hình IP chuẩn.\n");
        fclose(fp);
        return -1;
    }
    printf("Đã kết nối tới Server thành công.\n");

    // 3. Gửi tên file trước để Server biết đường tạo file tương ứng
    // Trích xuất lấy tên file ngắn gọn từ đường dẫn truyền vào
    const char *filename = strrchr(filepath, '/');
    if (filename == NULL) filename = filepath;
    else filename++; // Bỏ qua dấu '/'

    send(sock, filename, strlen(filename) + 1, 0); // Gửi kèm ký tự kết thúc chuỗi \0
    usleep(100000); // Nghỉ 0.1s để Server kịp xử lý phân tách gói tin tên file

    // 4. Đọc file và gửi dữ liệu qua Socket
    printf("Đang gửi file %s...\n", filename);
    int bytes_read = 0;
    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, fp)) > 0) {
        if (send(sock, buffer, bytes_read, 0) < 0) {
            perror("Lỗi khi đang gửi file");
            break;
        }
        memset(buffer, 0, BUFFER_SIZE); // Xóa bộ đệm để đọc vòng tiếp theo
    }

    printf("Đã gửi file xong hoàn toàn!\n");

    fclose(fp);
    close(sock);
    return 0;
}
