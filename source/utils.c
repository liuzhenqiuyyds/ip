#include "utils.h"
#include <sys/time.h>
#include <math.h>
#include <stdlib.h>


double utils_get_current_time(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + (double)tv.tv_usec / 1000000.0;
}

void utils_calc_rate(uint64_t total_bytes, double duration, TestResult* result) {
    if (result == NULL || duration <= 0)
    {
        return;
    }
    result->total_bytes = total_bytes;
    result->duration = duration;
    
    result->mbps = (total_bytes * 8.0) / MEGABYTE / duration;
    result->mb_per_sec = (double)total_bytes / MEGABYTE / duration;
}