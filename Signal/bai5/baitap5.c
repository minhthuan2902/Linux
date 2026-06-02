#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int fd[2];     // Mảng chứa 2 file descriptor: fd[0] để đọc, fd[1] để ghi
    int val = 0;   // Biến dữ liệu dùng để truyền
    pid_t pid;

    // Bước 1: Tạo pipe trước khi gọi fork()
    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    // Bước 2: Tạo tiến trình con
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid > 0) { // Tiến trình CHA
        // Cha chỉ ghi, nên đóng đầu đọc để tránh lãng phí tài nguyên
        close(fd[0]);

        // Gán giá trị và gửi vào đầu ghi của pipe (fd[1])
        val = 100;
        printf("Parent (%d) send value: %d\n", getpid(), val);
        write(fd[1], &val, sizeof(val));

        // Đóng đầu ghi sau khi hoàn tất và chờ con kết thúc
        close(fd[1]);
        wait(NULL);
    } 
    else { // Tiến trình CON
        // Con chỉ đọc, nên đóng đầu ghi
        close(fd[1]);

        // Đọc dữ liệu từ đầu đọc của pipe (fd[0])
        // Lệnh read sẽ block (chờ) cho đến khi có dữ liệu từ cha
        read(fd[0], &val, sizeof(val));
        printf("Child (%d) received value: %d\n", getpid(), val);

        // Đóng đầu đọc sau khi xong
        close(fd[0]);
    }

    return 0;
}
