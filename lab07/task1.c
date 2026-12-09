#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t tail_number;
    float altitude_m;
    float speed_kmh;
    char model[24];
    uint8_t battery_pct;
} DroneController;

int main(void) {
    DroneController drones[6] = {
        {101u, 120.0f, 65.5f,  "DJI Matrice 300",   85u},
        {102u, 250.0f, 92.0f,  "Autel EVO II",      15u},
        {103u, 80.5f,  54.0f,  "Skydio X10",        48u},
        {104u, 310.0f, 118.4f, "WingtraOne GEN II", 12u},
        {105u, 150.0f, 78.2f,  "Parrot ANAFI USA",  72u},
        {106u, 200.0f, 105.0f, "Freefly Alta X",    19u}
    };

    size_t count = sizeof(drones) / sizeof(drones[0]);
    printf("sizeof(DroneController) = %zu bytes\n", sizeof(DroneController));

    FILE *fp = fopen("drones.bin", "wb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(drones, sizeof(DroneController), count, fp);
    if (written != count) {
        perror("fwrite");
        fclose(fp);
        return 1;
    }

    if (fclose(fp) != 0) {
        perror("fclose");
        return 1;
    }

    printf("Successfully wrote %zu records to drones.bin\n", written);
    return 0;
}