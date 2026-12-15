#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int global_init = 150;
int global_uninit;

int main() {
    int local_var = 30;

    int *heap_var = (int *)malloc(sizeof(int));
    if (heap_var == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    *heap_var = 500;

    printf("=== Memory Segment Address Mapping ===\n\n");
    printf("Global initialized   (Data segment) : %p\n", (void *)&global_init);
    printf("Global uninitialized (BSS segment)  : %p\n", (void *)&global_uninit);
    printf("Local variable       (Stack segment): %p\n", (void *)&local_var);
    printf("Heap pointer var     (Stack segment): %p\n", (void *)&heap_var);
    printf("Dynamically allocated(Heap segment) : %p\n", (void *)heap_var);

    uintptr_t stack_addr = (uintptr_t)&local_var;
    uintptr_t heap_addr  = (uintptr_t)heap_var;
    uintptr_t diff = (stack_addr > heap_addr) ? (stack_addr - heap_addr) : (heap_addr - stack_addr);

    printf("\n=== Segment Analysis ===\n");
    printf("Address difference (Stack - Heap): 0x%lx (%lu bytes)\n",
           (unsigned long)diff, (unsigned long)diff);

    free(heap_var);
    return 0;
}
