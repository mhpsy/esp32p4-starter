#include "app_util.h"

int app_util_clamp(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

bool app_util_in_range(int value, int lo, int hi) { return value >= lo && value <= hi; }
