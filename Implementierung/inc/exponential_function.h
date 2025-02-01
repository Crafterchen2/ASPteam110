#pragma once

#include <stdint.h>

// A Fixed Point Representation of a 32 Bit Float.
// The struct has 320 Bits with the point in the middle.
// The 320 Bits are seperated in five 64 Bit unsigned integers 
// So there are 160 Bits in front and 160 Bits behind the point.
typedef struct {
    uint64_t very_high_bits;
    uint64_t high_bits;
    uint64_t middle_bits;
    uint64_t low_bits;
    uint64_t very_low_bits;
} fixed_point_float_representation;