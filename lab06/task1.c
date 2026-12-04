#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t n = 0;
    printf("Enter array size N: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        fprintf(stderr, "Error: invalid array size.\n");
        return 1;
    }

    float *arr = (float *)malloc(n * sizeof(float));
    if (arr == NULL) {
        fprintf(stderr, "Error: out of memory (RAM).\n");
        return 1;
    }

    for (size_t i = 0; i < n; ++i) {
        printf("arr[%zu] = ", i);
        if (scanf("%f", &arr[i]) != 1) {
            fprintf(stderr, "Error: invalid element input.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    float min_val = arr[0];
    float max_val = arr[0];
    for (size_t i = 1; i < n; ++i) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    printf("Min: %.4f\n", min_val);
    printf("Max: %.4f\n", max_val);
    printf("Difference (max - min): %.4f\n", max_val - min_val);

    free(arr);
    arr = NULL;

    return 0;
}
