#ifndef LAB08_DRONE_H
#define LAB08_DRONE_H

#include <stddef.h>

typedef struct {
    int id;
    double altitude_m;
    float speed_kmh;
    int battery_pct;
} Drone;

#define KMH_TO_MS(v) (((double)(v)) / 3.6)

static inline double kmh_to_ms_inline(double v) {
    return v / 3.6;
}

void drone_input_one(Drone *d);
void drone_print_row(const Drone *d, size_t index);

#endif /* LAB08_DRONE_H */
