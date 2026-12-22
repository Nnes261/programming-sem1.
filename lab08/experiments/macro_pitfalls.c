#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

#define KMH_TO_MS_BAD(v) v / 3.6
#define KMH_TO_MS(v) (((double)(v)) / 3.6)

static inline int square_i(int x) {
    return x * x;
}

static inline double kmh_to_ms_i(double v) {
    return v / 3.6;
}

static int next_value(void) {
    static int counter = 0;
    return ++counter;
}

int main(void) {
    printf("SQUARE_BAD(2 + 3) = %d (оч╕кувалось 25, бо розгорта╓ться у 2 + 3*2 + 3 = 11)\n",
           SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));

    printf("KMH_TO_MS_BAD(36.0 + 36.0) = %.2f (бо 36.0 + 36.0/3.6 = 46.0)\n",
           KMH_TO_MS_BAD(36.0 + 36.0));
    printf("KMH_TO_MS(36.0 + 36.0)     = %.2f\n",
           KMH_TO_MS(36.0 + 36.0));

    int r_macro = SQUARE(next_value());
    printf("SQUARE(next_value()) = %d (л╕чильник п╕сля макросу: %d)\n",
           r_macro, next_value() - 1);

    int r_inline = square_i(next_value());
    printf("square_i(next_value()) = %d (л╕чильник п╕сля inline: %d)\n",
           r_inline, next_value() - 1);

    printf("kmh_to_ms_i(72.0) = %.2f m/s\n", kmh_to_ms_i(72.0));
    return 0;
}
