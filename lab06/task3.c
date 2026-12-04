#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    size_t count = 0;
    printf("Enter number of words: ");
    if (scanf("%zu", &count) != 1 || count == 0) {
        fprintf(stderr, "Error: invalid word count.\n");
        return 1;
    }

    char **words = (char **)malloc(count * sizeof(char *));
    if (words == NULL) {
        fprintf(stderr, "Error: out of memory for pointer array.\n");
        return 1;
    }

    for (size_t i = 0; i < count; ++i) {
        words[i] = NULL;
    }

    for (size_t i = 0; i < count; ++i) {
        char buf[256];
        printf("Word #%zu: ", i + 1);
        if (scanf("%255s", buf) != 1) {
            fprintf(stderr, "Error: failed to read word.\n");
            for (size_t j = 0; j < i; ++j) {
                free(words[j]);
                words[j] = NULL;
            }
            free(words);
            words = NULL;
            return 1;
        }

        size_t len = strlen(buf) + 1;
        words[i] = (char *)malloc(len * sizeof(char));
        if (words[i] == NULL) {
            fprintf(stderr, "Error: out of memory for word #%zu.\n", i + 1);
            for (size_t j = 0; j < i; ++j) {
                free(words[j]);
                words[j] = NULL;
            }
            free(words);
            words = NULL;
            return 1;
        }
        memcpy(words[i], buf, len);
    }

    printf("\nStrings in heap:\n");
    for (size_t i = 0; i < count; ++i) {
        printf("[%zu] %s\n", i, words[i]);
    }

    for (size_t i = 0; i < count; ++i) {
        free(words[i]);
        words[i] = NULL;
    }
    free(words);
    words = NULL;

    return 0;
}
