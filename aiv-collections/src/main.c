#include "aiv_vector.h"
#include <stdio.h>

int compare_int(void* a, void* b) {
    int v1 = *(int*)a;
    int v2 = *(int*)b;
    if (v1 < v2) return -1;
    else if (v1 == v2) return 0;
    else return 1;
}

int main() {

    //aiv_vector_t vec = aiv_vector_new();

    aiv_vector_t vec;
    aiv_vector_init(&vec, sizeof(int));

    int n1 = 1;
    int n2 = 2;
    aiv_vector_add(&vec, &n1);
    aiv_vector_add(&vec, &n2);

    n1 = 10;
    n2 = 20;

    //printf("n1: %d\n", *(int*)vec.items[0]);
    //printf("n2: %d\n", *(int*)vec.items[1]);

    printf("n1: %d\n", *(int*)aiv_vector_at(&vec, 0));
    printf("n2: %d\n", *(int*)aiv_vector_at(&vec, 1));

    printf("cap: %zu\n", vec.capacity);

    int n3 = 3;
    int n4 = 4;
    int n5 = 5;

    aiv_vector_add(&vec, &n5);
    aiv_vector_add(&vec, &n3);
    aiv_vector_add(&vec, &n4);
    
    printf("cap: %zu\n", vec.capacity);

    printf("Original:\n");
    for(int i=0; i < vec.count; ++i) {
        printf("%d\n", *(int*)aiv_vector_at(&vec, i));
    }

    aiv_vector_sort_bubble(&vec, compare_int);

    printf("Sorted:\n");
    for(int i=0; i < vec.count; ++i) {
        printf("%d\n", *(int*)aiv_vector_at(&vec, i));
    }

    aiv_vector_destroy(&vec);


    return 0;
}