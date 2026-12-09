#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    void *init_brk = sbrk(0);
    printf("Initial program break : %p\n", init_brk);

    /* Expand heap segment by 4096 bytes */
    if (sbrk(4096) == (void *)-1) {
        perror("sbrk failed");
        return EXIT_FAILURE;
    }
    printf("Break after sbrk(4096): %p\n", sbrk(0));

    /* Allocate dynamic array of 350 integers */
    int n = 350;
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        perror("malloc failed");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 4;
    }

    printf("Allocated %zu bytes at : %p\n", n * sizeof(int), (void *)arr);
    printf("Sample arr[30]        : %d\n", arr[30]);
    printf("Break after malloc()  : %p\n", sbrk(0));

    free(arr);
    printf("Heap memory released.\n");
    return EXIT_SUCCESS;
}
