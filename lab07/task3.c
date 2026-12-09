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
    FILE *fp = fopen("drones.bin", "rb+");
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
        fprintf(stderr, "No records to update.\n");
        fclose(fp);
        return 1;
    }

    size_t index = 0;
    printf("Enter record index to update (0..%zu): ", count - 1);
    if (scanf("%zu", &index) != 1 || index >= count) {
        fprintf(stderr, "Invalid record index.\n");
        fclose(fp);
        return 1;
    }

    long offset = (long)(index * sizeof(DroneController));
    DroneController rec;

    if (fseek(fp, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(fp);
        return 1;
    }

    if (fread(&rec, sizeof(DroneController), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return 1;
    }

    printf("Current record [%zu]: Tail #%u, Model: %s, Alt: %.2f, Speed: %.2f, Bat: %u%%\n",
           index, rec.tail_number, rec.model, rec.altitude_m, rec.speed_kmh, rec.battery_pct);

    printf("Enter new altitude_m speed_kmh battery_pct: ");
    unsigned int new_bat = 0;
    if (scanf("%f %f %u", &rec.altitude_m, &rec.speed_kmh, &new_bat) != 3 || new_bat > 100u) {
        fprintf(stderr, "Invalid input values.\n");
        fclose(fp);
        return 1;
    }
    rec.battery_pct = (uint8_t)new_bat;

    if (fseek(fp, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(fp);
        return 1;
    }

    if (fwrite(&rec, sizeof(DroneController), 1, fp) != 1) {
        perror("fwrite");
        fclose(fp);
        return 1;
    }

    if (fclose(fp) != 0) {
        perror("fclose");
        return 1;
    }

    printf("Record %zu updated successfully at byte offset %ld.\n", index, offset);
    return 0;
}
