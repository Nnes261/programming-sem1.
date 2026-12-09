#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint32_t tail_number;
    float altitude_m;
    float speed_kmh;
    char model[24];
    uint8_t battery_pct;
} DroneController;

int main(void) {
    FILE *fp = fopen("drones.bin", "rb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(fp);
        return 1;
    }

    long file_size = ftell(fp);
    if (file_size < 0 || (size_t)file_size % sizeof(DroneController) != 0) {
        fprintf(stderr, "Invalid binary file size\n");
        fclose(fp);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(DroneController);
    if (count == 0) {
        printf("Database is empty.\n");
        fclose(fp);
        return 0;
    }

    DroneController *drones = malloc(count * sizeof(DroneController));
    if (!drones) {
        perror("malloc");
        fclose(fp);
        return 1;
    }

    rewind(fp);
    size_t read_count = fread(drones, sizeof(DroneController), count, fp);
    if (read_count != count) {
        perror("fread");
        free(drones);
        drones = NULL;
        fclose(fp);
        return 1;
    }

    printf("\n%-6s %-10s %-20s %-10s %-10s %-10s\n",
           "Idx", "Tail#", "Model", "Alt(m)", "Speed", "Bat(%)");
    printf("------------------------------------------------------------------------\n");

    size_t max_idx = 0;
    for (size_t i = 0; i < count; ++i) {
        printf("%-6zu %-10u %-20s %-10.2f %-10.2f %-10u\n",
               i,
               drones[i].tail_number,
               drones[i].model,
               drones[i].altitude_m,
               drones[i].speed_kmh,
               drones[i].battery_pct);
        if (drones[i].speed_kmh > drones[max_idx].speed_kmh) {
            max_idx = i;
        }
    }

    printf("\n--- Drones with battery < 20%% ---\n");
    int found_low = 0;
    for (size_t i = 0; i < count; ++i) {
        if (drones[i].battery_pct < 20u) {
            printf("Tail #%u (%s): battery %u%%, speed %.2f km/h\n",
                   drones[i].tail_number,
                   drones[i].model,
                   drones[i].battery_pct,
                   drones[i].speed_kmh);
            found_low = 1;
        }
    }
    if (!found_low) {
        printf("No drones with battery < 20%% found.\n");
    }

    printf("\n--- Highest speed drone ---\n");
    printf("Tail #%u (%s): max speed %.2f km/h at altitude %.2f m (battery %u%%)\n",
           drones[max_idx].tail_number,
           drones[max_idx].model,
           drones[max_idx].speed_kmh,
           drones[max_idx].altitude_m,
           drones[max_idx].battery_pct);

    free(drones);
    drones = NULL;
    if (fclose(fp) != 0) {
        perror("fclose");
        return 1;
    }

    return 0;
}