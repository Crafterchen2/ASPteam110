#pragma once
#include <stdint.h>
#include <stddef.h>

void gamma_correct_V6(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result);