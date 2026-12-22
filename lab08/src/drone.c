#include "drone.h"
#include "config.h"
#include <stdio.h>

static double format_speed(float speed_kmh) {
#ifdef UNITS_SI
    return kmh_to_ms_inline((double)speed_kmh);
#else
    return (double)speed_kmh;
#endif
}

void drone_input_one(Drone *d) {
    if (!d) return;
    printf("ID, altitude(m), speed(km/h), battery(%%): ");
    if (scanf("%d %lf %f %d", &d->id, &d->altitude_m, &d->speed_kmh, &d->battery_pct) != 4) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}

void drone_print_row(const Drone *d, size_t index) {
    if (!d) return;
    printf("%3zu | ID=%-4d | alt=%7.2f m | speed=%6.2f %s | bat=%3d%%\n",
           index, d->id, d->altitude_m, format_speed(d->speed_kmh),
           SPEED_UNIT_LABEL, d->battery_pct);
}
