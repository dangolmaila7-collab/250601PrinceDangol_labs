#include <stdio.h>
#include <pthread.h>

int bank_balance = 1000;

void *depositor(void *arg) {
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        bank_balance += 10;
    }
    return NULL;
}

void *withdrawer(void *arg) {
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        bank_balance -= 10;
    }
    return NULL;
}

int main() {
    pthread_t threadA, threadB;

    pthread_create(&threadA, NULL, depositor, NULL);
    pthread_create(&threadB, NULL, withdrawer, NULL);

    pthread_join(threadA, NULL);
    pthread_join(threadB, NULL);

    printf("Final bank_balance: %d\n", bank_balance);
    return 0;
}
