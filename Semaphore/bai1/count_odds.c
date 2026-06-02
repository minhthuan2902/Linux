#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <sys/sysinfo.h> // Thư viện để lấy số core CPU trên Ubuntu

const long long LIMIT = 100000000000LL; // 100 tỷ

// Cấu trúc dữ liệu để truyền tham số vào mỗi Thread (vì C chỉ cho truyền 1 con trỏ void*)
typedef struct {
    long long start_num;
    long long end_num;
    long long result;
} ThreadData;

// --- TRƯỜNG HỢP 2: KHÔNG SỬ DỤNG MULTITHREAD ---
void countSingleThread() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start); // Đo thời gian bắt đầu
    
    long long count = 0;
    for (long long i = 1; i <= LIMIT; ++i) {
        if (i % 2 != 0) {
            count++;
        }
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end); // Đo thời gian kết thúc
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("[Single-Thread] Kết quả: %lld số lẻ.\n", count);
    printf("[Single-Thread] Thời gian chạy: %.6f giây.\n\n", elapsed);
}

// Hàm trợ giúp cho luồng (Thread worker)
void* countRange(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long long local_count = 0;
    
    for (long long i = data->start_num; i <= data->end_num; ++i) {
        if (i % 2 != 0) {
            local_count++;
        }
    }
    
    data->result = local_count;
    pthread_exit(NULL); // Kết thúc luồng
}

// --- TRƯỜNG HỢP 1: SỬ DỤNG MULTITHREAD ---
void countMultiThread(int num_threads) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    pthread_t* threads = malloc(num_threads * sizeof(pthread_t));
    ThreadData* thread_data = malloc(num_threads * sizeof(ThreadData));
    
    long long range_per_thread = LIMIT / num_threads;
    
    // Tạo các luồng và phân chia công việc
    for (int i = 0; i < num_threads; ++i) {
        thread_data[i].start_num = i * range_per_thread + 1;
        // Thread cuối cùng sẽ xử lý hết phần dư nếu có
        thread_data[i].end_num = (i == num_threads - 1) ? LIMIT : (i + 1) * range_per_thread;
        thread_data[i].result = 0;
        
        // Khởi tạo luồng trong C
        if (pthread_create(&threads[i], NULL, countRange, (void*)&thread_data[i]) != 0) {
            perror("Không thể tạo luồng");
            exit(1);
        }
    }
    
    // Chờ tất cả các luồng hoàn thành (Join) và cộng dồn kết quả
    long long total_count = 0;
    for (int i = 0; i < num_threads; ++i) {
        pthread_join(threads[i], NULL);
        total_count += thread_data[i].result;
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("[Multi-Thread với %d threads] Kết quả: %lld số lẻ.\n", num_threads, total_count);
    printf("[Multi-Thread] Thời gian chạy: %.6f giây.\n\n", elapsed);
    
    // Giải phóng bộ nhớ động đã cấp phát bằng malloc
    free(threads);
    free(thread_data);
}

int main() {
    // Lấy số lượng CPU core đang hoạt động trên Ubuntu
    int num_cores = get_nprocs(); 
    if (num_cores <= 0) num_cores = 4;
    
    printf("=== BẮT ĐẦU KIỂM TRA ĐẾM SỐ LẺ ĐẾN 100 TỶ (NGÔN NGỮ C) ===\n\n");
    
    // 1. Chạy Single-thread
    countSingleThread();
    
    // 2. Chạy Multi-thread
    countMultiThread(num_cores);
    
    return 0;
}
