#pragma once

#include <stdint.h>

typedef struct {
    uint64_t very_high_bits;
    uint64_t high_bits;
    uint64_t middle_bits;
    uint64_t low_bits;
    uint64_t very_low_bits;
} fixed_point_float_representation;