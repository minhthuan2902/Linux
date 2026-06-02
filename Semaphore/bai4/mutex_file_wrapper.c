#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Khai báo file pointer toàn cục và Mutex bảo vệ file
FILE *global_log_file = NULL;
pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;

// --- WRAPPER FUNCTION (HÀM BỌC) ---
// Hàm này che giấu toàn bộ logic khóa mutex, giúp luồng con sử dụng cực kỳ tiện lợi
void safe_write_to_file(const char* thread_name, int line_num) {
    // 1. Vào cửa: Khóa mutex lại để độc quyền sử dụng file
    pthread_mutex_lock(&file_mutex);
    
    // Vùng an toàn (Critical Section)
    if (global_log_file != NULL) {
        // Ghi nội dung vào file
        fprintf(global_log_file, "[%s] Đang ghi dòng lệnh thứ %d\n", thread_name, line_num);
        
        // Ép hệ điều hành đẩy dữ liệu từ bộ đệm (Buffer) xuống ổ cứng ngay lập tức
        fflush(global_log_file); 
        
        // Giả lập một chút thời gian trễ để thấy rõ sự luân phiên và tính hiệu quả của Mutex
        usleep(10000); // Ngủ 10 mili-giây
    }
    
    // 2. Ra cửa: Mở khóa mutex để luồng khác có quyền vào ghi
    pthread_mutex_unlock(&file_mutex);
}

// Hàm xử lý của Thread 1
void* threadOneWorker(void* arg) {
    for (int i = 1; i <= 5; i++) {
        safe_write_to_file("Thread A", i);
    }
    pthread_exit(NULL);
}

// Hàm xử lý của Thread 2
void* threadTwoWorker(void* arg) {
    for (int i = 1; i <= 5; i++) {
        safe_write_to_file("Thread B", i);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t thread1, thread2;
    const char *filename = "output_log.txt";

    // Mở file dùng chung ở chế độ ghi mới ("w")
    global_log_file = fopen(filename, "w");
    if (global_log_file == NULL) {
        perror("Lỗi mở file");
        return 1;
    }

    printf("Đã mở file %s. Bắt đầu kích hoạt 2 thread ghi dữ liệu...\n", filename);

    // Tạo 2 luồng xử lý song song
    pthread_create(&thread1, NULL, threadOneWorker, NULL);
    pthread_create(&thread2, NULL, threadTwoWorker, NULL);

    // Chờ cả 2 luồng hoàn thành công việc
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Đóng file và hủy mutex để giải phóng tài nguyên
    fclose(global_log_file);
    pthread_mutex_destroy(&file_mutex);

    printf("Hoàn thành! Bạn hãy kiểm tra file '%s' để xem kết quả.\n", filename);
    return 0;
}
