#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/sysinfo.h>
#include <time.h>

#define N 200         // Kích thước ma trận (200x200)
#define NUM_MATRICES 10

// Khai báo mảng chứa 10 ma trận ban đầu
double matrices[NUM_MATRICES][N][N];

// Ma trận trung gian để lưu kết quả tạm thời và ma trận đích của lượt nhân hiện tại
double mat_A[N][N]; // Ma trận bên trái
double mat_B[N][N]; // Ma trận bên phải
double mat_C[N][N]; // Ma trận kết quả kết quả: C = A * B

int NUM_THREADS; // Số lượng thread sẽ sử dụng (tự động lấy theo CPU)

// Cấu trúc dữ liệu để giao việc cho từng Thread
typedef struct {
    int start_row;
    int end_row;
} ThreadData;

// Hàm Worker: Tính toán một nhóm các HÀNG của ma trận kết quả C
void* multiply_worker(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    
    // Thuật toán nhân ma trận kinh điển: C[i][j] = tổng_của(A[i][k] * B[k][j])
    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < N; j++) {
            mat_C[i][j] = 0.0;
            for (int k = 0; k < N; k++) {
                mat_C[i][j] += mat_A[i][k] * mat_B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

// Hàm điều phối việc nhân ma trận A và B song song bằng nhiều luồng
void parallel_matrix_multiply() {
    pthread_t* threads = malloc(NUM_THREADS * sizeof(pthread_t));
    ThreadData* thread_data = malloc(NUM_THREADS * sizeof(ThreadData));
    
    int rows_per_thread = N / NUM_THREADS;
    
    // 1. Tạo các thread để tính toán song song
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start_row = i * rows_per_thread;
        // Thread cuối gom nốt phần dư nếu kích thước không chia hết cho số thread
        thread_data[i].end_row = (i == NUM_THREADS - 1) ? N : (i + 1) * rows_per_thread;
        
        pthread_create(&threads[i], NULL, multiply_worker, (void*)&thread_data[i]);
    }
    
    // 2. Chờ tất cả các thread tính xong lượt này
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    free(threads);
    free(thread_data);
}

// Hàm khởi tạo giá trị ngẫu nhiên cho ma trận
void init_matrices() {
    unsigned int seed = time(NULL);
    for (int m = 0; m < NUM_MATRICES; m++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                // Sinh số thực ngẫu nhiên từ 0.0 đến 2.0 để tránh tràn số khi nhân nhiều lần
                matrices[m][i][j] = ((double)rand_r(&seed) / RAND_MAX) * 2.0;
            }
        }
    }
}

int main() {
    // Tự động cấu hình số thread bằng số nhân CPU vật lý của máy Ubuntu
    NUM_THREADS = get_nprocs();
    if (NUM_THREADS <= 0) NUM_THREADS = 4;
    
    printf("=== KHỞI CHẠY NHÂN 10 MA TRẬN %dx%d ===\n", N, N);
    printf("Hệ thống phát hiện: %d nhân CPU -> Sử dụng %d Threads.\n\n", NUM_THREADS, NUM_THREADS);
    
    printf("Đang khởi tạo 10 ma trận ngẫu nhiên...\n");
    init_matrices();
    
    // Bắt đầu đo thời gian
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    // Bước 1: Sao chép ma trận thứ nhất vào ma trận tích luỹ mat_A
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mat_A[i][j] = matrices[0][i][j];
        }
    }
    
    // Bước 2: Tiến hành nhân chuỗi liên tiếp 9 lượt còn lại
    // Lượt 1: mat_C = mat_A (ma trận 0) * matrices[1]
    // Lượt 2: mat_C = mat_A (kết quả lượt trước) * matrices[2]...
    for (int m = 1; m < NUM_MATRICES; m++) {
        // Nạp ma trận tiếp theo vào mat_B
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                mat_B[i][j] = matrices[m][i][j];
            }
        }
        
        // Thực hiện nhân song song đa luồng: C = A * B
        parallel_matrix_multiply();
        
        // Chuẩn bị cho lượt tiếp theo: Chuyển kết quả từ mat_C sang mat_A để nhân tiếp
        if (m < NUM_MATRICES - 1) { // Lượt cuối cùng thì không cần sao chép ngược lại
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    mat_A[i][j] = mat_C[i][j];
                }
            }
        }
    }
    
    // Kết thúc đo thời gian
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\n Nhân thành công 10 ma trận liên tiếp!\n");
    printf("[Kết quả mẫu] Ô C[0][0] của ma trận đích = %e\n", mat_C[0][0]);
    printf("Tổng thời gian thực thi (Đa luồng): %.6f giây.\n", elapsed);
    
    return 0;
}
