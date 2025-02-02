#pragma once

#include "exponential_function.h"
#include <stdint.h>

void asm_right_shift_fixed_point_float(
    fixed_point_float_representation *fixed_point_float);
void asm_right_shift_fixed_point_float_copy(
    fixed_point_float_representation *fixed_point_float, uint64_t times,
    fixed_point_float_representation *fixed_point_float_result);

void asm_left_shift_fixed_point_float(
    fixed_point_float_representation *fixed_point_float);
void asm_left_shift_fixed_point_float_copy(
    fixed_point_float_representation *fixed_point_float, uint64_t times,
    fixed_point_float_representation *fixed_point_float_result);

void asm_copy_fixed_point_float(
    fixed_point_float_representation *fixed_point_float_to_copy,
    fixed_point_float_representation *fixed_point_float_result);

void asm_fixed_point_float_plus(fixed_point_float_representation *first,
                                fixed_point_float_representation *second);
void asm_fixed_point_float_sub(fixed_point_float_representation *first,
                               fixed_point_float_representation *second);
void asm_fixed_point_float_mul(fixed_point_float_representation *first,
                               fixed_point_float_representation *second,
                               fixed_point_float_representation *result);

unsigned char
asm_fixed_point_float_same(fixed_point_float_representation *first,
                           fixed_point_float_representation *second);
unsigned char
asm_fixed_point_float_smaller(fixed_point_float_representation *first,
                              fixed_point_float_representation *second);
unsigned char
asm_fixed_point_float_bigger(fixed_point_float_representation *first,
                             fixed_point_float_representation *second);

void asm_impl_custom_sqrt_above_one(
    fixed_point_float_representation *fixed_point_float_target,
    fixed_point_float_representation *result);
void asm_impl_custom_sqrt_below_one(
    fixed_point_float_representation *fixed_point_float_target,
    fixed_point_float_representation *result);
void asm_impl_custom_power_of_one_half(
    fixed_point_float_representation *base,
    fixed_point_float_representation *result);

void asm_impl_custom_multiple_power_of_two(
    fixed_point_float_representation *base, int64_t times,
    fixed_point_float_representation *result);

void asm_deconstruct_float(float f, uint64_t *sign, uint64_t *exponent,
                           uint64_t *fraction);
float asm_construct_float(uint64_t sign, uint64_t exponent, uint64_t fraction);

unsigned char
asm_need_left_shift(fixed_point_float_representation *fixed_point_float);
unsigned char
asm_need_right_shift(fixed_point_float_representation *fixed_point_float);

float asm_convert_to_normal_float(
    fixed_point_float_representation *fixed_point_float);
void asm_convert_to_fixed_point(float f,
                                fixed_point_float_representation *result);

float asm_impl_custom_2(float base, float exponent);
