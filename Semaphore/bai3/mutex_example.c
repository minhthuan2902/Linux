#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Biến toàn cục dùng chung cho cả 2 thread
long long shared_counter = 0;

// Khai báo và khởi tạo Mutex
pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

#define MAX_INCREMENTS 1000000 // Mỗi thread tăng 1 triệu lần

// Hàm xử lý của các Thread
void* countFunction(void* arg) {
    long long id = (long long)arg;
    
    for (int i = 0; i < MAX_INCREMENTS; i++) {
        // 1. Khóa mutex lại trước khi vào vùng nhớ dùng chung (Critical Section)
        pthread_mutex_lock(&counter_mutex);
        
        // Vùng an toàn: Chỉ duy nhất 1 thread được đứng ở đây tại một thời điểm
        shared_counter++; 
        
        // 2. Mở khóa mutex để thread khác có cơ hội vào xử lý
        pthread_mutex_unlock(&counter_mutex);
    }
    
    printf("Thread %lld đã hoàn thành việc tăng biến.\n", id);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread1, thread2;

    printf("Giá trị ban đầu của biến shared_counter = %lld\n", shared_counter);
    printf("Đang chạy 2 thread để tăng biến lên tổng cộng %d lần...\n\n", MAX_INCREMENTS * 2);

    // Tạo Thread 1 (truyền ID là 1)
    if (pthread_create(&thread1, NULL, countFunction, (void*)1) != 0) {
        perror("Lỗi tạo Thread 1");
        return 1;
    }

    // Tạo Thread 2 (truyền ID là 2)
    if (pthread_create(&thread2, NULL, countFunction, (void*)2) != 0) {
        perror("Lỗi tạo Thread 2");
        return 1;
    }

    // Chờ cả 2 thread hoàn thành công việc
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Hủy Mutex sau khi đã dùng xong để giải phóng tài nguyên hệ thống
    pthread_mutex_destroy(&counter_mutex);

    // In kết quả cuối cùng
    printf("\n=== KẾT QUẢ CUỐI CÙNG ===\n");
    printf("Giá trị thực tế của shared_counter = %lld\n", shared_counter);
    printf("Giá trị kỳ vọng (Mong đợi)         = %d\n", MAX_INCREMENTS * 2);

    return 0;
}
