#ifndef UTILS_H
#define UTILS_H

#include "common.h"

double utils_get_current_time(void);

void utils_calc_rate(uint64_t total_bytes, double duration, TestResult* result);

#endif 