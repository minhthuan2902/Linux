#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Biến đếm chung toàn cục
int shared_counter = 0;

// Khóa Mutex riêng để bảo vệ biến đếm shared_counter (tránh ghi đè biến đếm)
pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

// SEMAPHORE ĐIỀU PHỐI: Khởi tạo với giá trị là 2 (tương ứng với 2 file output)
sem_t file_semaphore;

// Khai báo cấu trúc quản lý cho 2 file output
FILE *file1 = NULL;
FILE *file2 = NULL;

// Định nghĩa trạng thái bận/rảnh của từng file (0 = rảnh, 1 = bận)
int file1_busy = 0;
int file2_busy = 0;
pthread_mutex_t file_state_mutex = PTHREAD_MUTEX_INITIALIZER; // Khóa bảo vệ trạng thái file

// --- WRAPPER FUNCTION: HÀM GHI FILE AN TOÀN SỬ DỤNG SEMAPHORE ---
void safe_write_to_any_file(long thread_id, int value) {
    // 1. Kiểm tra semaphore: Nếu còn chìa khóa (>0) thì trừ đi 1 và đi tiếp. Nếu hết (0) thì đứng đợi.
    sem_wait(&file_semaphore);

    // 2. Tìm xem trong 2 file, file nào đang rảnh để ghi vào
    FILE *target_file = NULL;
    int chosen_file_num = 0;

    pthread_mutex_lock(&file_state_mutex);
    if (!file1_busy) {
        file1_busy = 1;
        target_file = file1;
        chosen_file_num = 1;
    } else if (!file2_busy) {
        file2_busy = 1;
        target_file = file2;
        chosen_file_num = 2;
    }
    pthread_mutex_unlock(&file_state_mutex);

    // 3. Thực hiện ghi dữ liệu vào file đã chọn
    if (target_file != NULL) {
        fprintf(target_file, "[Thread %ld] Ghi giá trị mới: %d\n", thread_id, value);
        fflush(target_file); // Đẩy dữ liệu xuống ổ cứng ngay lập tức
        
        // Giả lập thời gian ghi file (100ms) để thấy rõ các luồng phải xếp hàng đợi nhau
        usleep(100000); 

        // 4. Ghi xong, giải phóng trạng thái bận của file đó
        pthread_mutex_lock(&file_state_mutex);
        if (chosen_file_num == 1) file1_busy = 0;
        if (chosen_file_num == 2) file2_busy = 0;
        pthread_mutex_unlock(&file_state_mutex);
    }

    // 5. Trả lại chìa khóa cho Semaphore (cộng Semaphore lên 1) để luồng khác vào dùng
    sem_post(&file_semaphore);
}

// Hàm xử lý chung của 3 Luồng
void* threadWorker(void* arg) {
    long thread_id = (long)arg;

    for (int i = 0; i < 5; i++) {
        // BƯỚC A: Tăng biến chung (bảo vệ bằng Mutex thường)
        pthread_mutex_lock(&counter_mutex);
        shared_counter++;
        int local_value = shared_counter; // Giữ lại giá trị vừa tăng để mang đi ghi file
        pthread_mutex_unlock(&counter_mutex);

        // BƯỚC B: Ghi giá trị đó vào file (bảo vệ và điều phối bằng Semaphore)
        safe_write_to_any_file(thread_id, local_value);
        
        // Nghỉ một chút trước khi lặp lại
        usleep(50000);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];

    // Mở 2 file output
    file1 = fopen("output1.txt", "w");
    file2 = fopen("output2.txt", "w");
    if (file1 == NULL || file2 == NULL) {
        perror("Lỗi tạo file");
        return 1;
    }

    // KHỞI TẠO SEMAPHORE
    // Tham số 2 = 0: Semaphore dùng chung giữa các luồng trong cùng 1 process
    // Tham số 3 = 2: Số lượng tài nguyên tối đa cho phép vào cùng lúc (2 file)
    sem_init(&file_semaphore, 0, 2);

    printf("Hệ thống khởi động: 3 Luồng cạnh tranh ghi dữ liệu vào 2 File...\n\n");

    // Tạo 3 luồng xử lý song song
    for (long i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, threadWorker, (void*)(i + 1));
    }

    // Chờ cả 3 luồng hoàn thành
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Dọn dẹp tài nguyên
    fclose(file1);
    fclose(file2);
    sem_destroy(&file_semaphore);
    pthread_mutex_destroy(&counter_mutex);
    pthread_mutex_destroy(&file_state_mutex);

    printf("Hoàn thành công việc! Mời bạn kiểm tra 'output1.txt' và 'output2.txt'.\n");
    return 0;
}
