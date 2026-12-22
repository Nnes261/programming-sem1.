#include "analysis.h"
#include <stdio.h>
#include <stdlib.h>

static void swap_drones(Drone *a, Drone *b) {
    Drone tmp = *a;
    *a = *b;
    *b = tmp;
}

void analysis_filter_min_altitude(const Drone *items, size_t count, double min_alt) {
    size_t found = 0;
    for (size_t i = 0; i < count; i++) {
        if (items[i].altitude_m >= min_alt) {
            drone_print_row(&items[i], i);
            found++;
        }
    }
    if (found == 0) {
        printf("No drones above %.2f m.\n", min_alt);
    }
}

void analysis_top3_by_altitude(const Drone *items, size_t count) {
    if (!items || count == 0) {
        printf("Database is empty.\n");
        return;
    }

    Drone *copy = (Drone *)malloc(count * sizeof(Drone));
    if (!copy) return;

    for (size_t i = 0; i < count; i++) {
        copy[i] = items[i];
    }

    for (size_t i = 0; i < count; i++) {
        for (size_t j = 0; j + 1 < count - i; j++) {
            if (copy[j].altitude_m < copy[j + 1].altitude_m) {
                swap_drones(&copy[j], &copy[j + 1]);
            }
        }
    }

    size_t limit = count < 3 ? count : 3;
    printf("Top %zu drones by altitude:\n", limit);
    for (size_t i = 0; i < limit; i++) {
        drone_print_row(&copy[i], i);
    }

    free(copy);
}
