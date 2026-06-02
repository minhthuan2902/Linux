#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    int i, val;

    // Bước 1: Tạo pipe dùng chung cho tất cả các tiến trình
    if (pipe(fd) == -1) {
        printf("error pipe \n");
        exit(2);
    }

    // Bước 2: Dùng vòng lặp để tạo 3 tiến trình con
    for (i = 1; i < 4; i++) {
        switch (fork()) {
            case -1: // Lỗi fork
                printf("error fork\n");
                exit(1);
            
            case 0: // Các TIẾN TRÌNH CON
                // Con chỉ ghi, nên đóng đầu đọc
                close(fd[0]);
                
                // Tính toán giá trị: i * 100
                val = i * 100;
                
                // Gửi giá trị vào pipe
                write(fd[1], &val, sizeof(val));
                
                printf("child thu %d, (pid %d) send value %d\n", i, getpid(), val);
                
                // Đóng đầu ghi và kết thúc tiến trình con ngay lập tức
                close(fd[1]);
                exit(0);

            default: // TIẾN TRÌNH CHA
                // Tiếp tục vòng lặp để tạo tiến trình con tiếp theo
                break;
        }
    }

    // Bước 3: Xử lý tại TIẾN TRÌNH CHA sau khi tạo xong các con
    printf("parent pid %d\n", getpid());
    
    // Cha đóng đầu ghi của mình vì chỉ thực hiện việc đọc
    close(fd[1]);

    // Bước 4: Đọc dữ liệu từ pipe cho đến khi pipe trống (EOF)
    // Vòng lặp while sẽ tiếp tục khi các con vẫn còn ghi dữ liệu
    while (read(fd[0], &val, sizeof(val)) != 0) {
        printf("Parent (%d) received value: %d\n", getpid(), val);
    }

    // Đóng đầu đọc và kết thúc
    close(fd[0]);
    exit(0);
}
