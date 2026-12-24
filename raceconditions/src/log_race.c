#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

char log_buffer[50] = {0};
int log_index = 0;

void *writer(void *arg) {
    char id = *(char *)arg;
    for (int i = 0; i < 5; i++) {
        int current = log_index;
        usleep(1000);
        log_buffer[current] = id;
        log_index = current + 1;
    }
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;
    char id1 = '1', id2 = '2', id3 = '3';

    pthread_create(&t1, NULL, writer, &id1);
    pthread_create(&t2, NULL, writer, &id2);
    pthread_create(&t3, NULL, writer, &id3);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Final log_buffer: %s\n", log_buffer);
    printf("Final log_index : %d\n", log_index);
    return 0;
}
