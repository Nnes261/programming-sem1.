#include <stdio.h>
#include <stdlib.h>

static int is_stop_value(int val) {
    return (val % 2 == 0) && (val % 10 == 0);
}

int main(void) {
    size_t capacity = 3;
    size_t count = 0;

    int *data = (int *)malloc(capacity * sizeof(int));
    if (data == NULL) {
        fprintf(stderr, "Error: out of memory (RAM).\n");
        return 1;
    }

    printf("Enter integers (stop on even number divisible by 10, e.g. 10 or 0):\n");

    while (1) {
        int val = 0;
        if (scanf("%d", &val) != 1) {
            fprintf(stderr, "Error: invalid input.\n");
            free(data);
            data = NULL;
            return 1;
        }

        if (is_stop_value(val)) {
            break;
        }

        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *tmp = (int *)realloc(data, new_capacity * sizeof(int));
            if (tmp == NULL) {
                fprintf(stderr, "Error: failed to resize buffer to %zu elements.\n", new_capacity);
                free(data);
                data = NULL;
                return 1;
            }
            data = tmp;
            capacity = new_capacity;
        }

        data[count++] = val;
    }

    printf("Stored elements: %zu (buffer capacity: %zu)\n", count, capacity);
    for (size_t i = 0; i < count; ++i) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    data = NULL;

    return 0;
}
