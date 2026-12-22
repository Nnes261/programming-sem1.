#include "config.h"
#include "drone.h"
#include "storage.h"
#include "analysis.h"
#include <stdio.h>
#include <stdlib.h>

static void print_menu(void) {
    printf("\n=== Drone DB Menu ===\n");
    printf("1. Create/overwrite DB\n");
    printf("2. List all drones\n");
    printf("3. Filter by min altitude\n");
    printf("4. Update record by index\n");
    printf("5. Top 3 highest drones\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

int main(void) {
    int choice = -1;
    while (choice != 0) {
        print_menu();
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) {
            size_t n = 0;
            printf("Count (max %d): ", MAX_RECORDS);
            if (scanf("%zu", &n) != 1 || n > MAX_RECORDS) continue;
            Drone *arr = (Drone *)malloc(n * sizeof(Drone));
            if (!arr) continue;
            for (size_t i = 0; i < n; i++) drone_input_one(&arr[i]);
            storage_save_all(DB_FILENAME, arr, n);
            free(arr);
        } else if (choice == 2) {
            size_t n = 0;
            Drone *arr = storage_load(DB_FILENAME, &n);
            for (size_t i = 0; i < n; i++) drone_print_row(&arr[i], i);
            free(arr);
        } else if (choice == 3) {
            double min_alt = 0.0;
            printf("Min altitude: ");
            if (scanf("%lf", &min_alt) != 1) continue;
            size_t n = 0;
            Drone *arr = storage_load(DB_FILENAME, &n);
            analysis_filter_min_altitude(arr, n, min_alt);
            free(arr);
        } else if (choice == 4) {
            size_t idx = 0;
            Drone d;
            printf("Index to update: ");
            if (scanf("%zu", &idx) != 1) continue;
            drone_input_one(&d);
            storage_update_at(DB_FILENAME, idx, &d);
        } else if (choice == 5) {
            size_t n = 0;
            Drone *arr = storage_load(DB_FILENAME, &n);
            analysis_top3_by_altitude(arr, n);
            free(arr);
        }
    }

    printf("Total I/O operations: %u\n", g_io_ops);
    return 0;
}
