#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include "drone.h"
#include <stddef.h>

void analysis_filter_min_altitude(const Drone *items, size_t count, double min_alt);
void analysis_top3_by_altitude(const Drone *items, size_t count);

#endif /* LAB08_ANALYSIS_H */
