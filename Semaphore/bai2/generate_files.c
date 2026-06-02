#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>

#define NUM_FILES 10
#define NUM_NUMBERS 5000000 // 5 triệu số cho mỗi file

// Cấu trúc dữ liệu để truyền tham số vào từng Thread
typedef struct {
    int file_index;
} ThreadData;

// Hàm bổ trợ: Tạo tên file và ghi 5 triệu số ngẫu nhiên vào file đó
void generateSingleFile(int index) {
    char filename[50];
    sprintf(filename, "file_%d.txt", index);
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Không thể tạo file %s\n", filename);
        return;
    }
    
    // Khởi tạo seed ngẫu nhiên khác nhau cho mỗi luồng/file dựa trên thời gian và chỉ số
    unsigned int seed = time(NULL) + index;
    
    for (int i = 0; i < NUM_NUMBERS; i++) {
        // rand_r giúp đảm bảo an toàn khi chạy đa luồng (thread-safe) so với rand()
        int num = rand_r(&seed) % 10; 
        fprintf(file, "%d", num);
    }
    
    fclose(file);
}

// Luồng công việc cho trường hợp Multithread
void* threadWorker(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    generateSingleFile(data->file_index);
    pthread_exit(NULL);
}

// --- TRƯỜNG HỢP 2: KHÔNG SỬ DỤNG MULTITHREAD ---
void runSingleThread() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    printf("[Single-Thread] Đang ghi 10 file tuần tự...\n");
    for (int i = 0; i < NUM_FILES; i++) {
        generateSingleFile(i);
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("[Single-Thread] Hoàn thành! Thời gian chạy: %.6f giây.\n\n", elapsed);
}

// --- TRƯỜNG HỢP 1: SỬ DỤNG MULTITHREAD ---
void runMultiThread() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    printf("[Multi-Thread] Đang ghi 10 file song song bằng 10 threads...\n");
    pthread_t threads[NUM_FILES];
    ThreadData thread_data[NUM_FILES];
    
    // Tạo 10 thread, mỗi thread chịu trách nhiệm ghi 1 file độc lập
    for (int i = 0; i < NUM_FILES; i++) {
        thread_data[i].file_index = i;
        if (pthread_create(&threads[i], NULL, threadWorker, (void*)&thread_data[i]) != 0) {
            perror("Lỗi tạo luồng");
            exit(1);
        }
    }
    
    // Chờ tất cả 10 thread hoàn thành công việc
    for (int i = 0; i < NUM_FILES; i++) {
        pthread_join(threads[i], NULL);
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("[Multi-Thread] Hoàn thành! Thời gian chạy: %.6f giây.\n\n", elapsed);
}

int main() {
    printf("=== BẮT ĐẦU BÀI TẬP TẠO FILE VÀ ĐO THỜI GIAN ===\n\n");
    
    // Chạy tuần tự không multithread trước
    runSingleThread();
    
    // Dọn dẹp các file cũ trước khi chạy bài test thứ hai (để đảm bảo công bằng)
    for(int i = 0; i < NUM_FILES; i++) {
        char filename[50];
        sprintf(filename, "file_%d.txt", i);
        remove(filename);
    }
    
    // Chạy đa luồng multithread sau
    runMultiThread();
    
    return 0;
}
