#include "exponential_function.h"
#include "asm_functions.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <alloca.h>

// Shift the Bits of the given Fixed Point Float one bit to the right
void right_shift_fixed_point_float_V1(fixed_point_float_representation* fixed_point_float)
{
    // Stores if bits are shifted out of a 64 Bit integer and needs to be added to the lower 64 Bit integer

    unsigned char need_high_add = 0;
    unsigned char need_middle_add = 0;
    unsigned char need_low_add = 0;
    unsigned char need_very_low_add = 0;
    
    // Shifting the Bits starting with the highest bits

    if((fixed_point_float->very_high_bits & 1) == 1) // Checks if a bit is going to be shifted out
        need_high_add = 1;
    fixed_point_float->very_high_bits = fixed_point_float->very_high_bits >> 1;

    if((fixed_point_float->high_bits & 1) == 1)
        need_middle_add = 1;
    fixed_point_float->high_bits = fixed_point_float->high_bits >> 1;

    if((fixed_point_float->middle_bits & 1) == 1)
        need_low_add = 1;
    fixed_point_float->middle_bits = fixed_point_float->middle_bits >> 1;

    if((fixed_point_float->low_bits & 1) == 1)
        need_very_low_add = 1;
    fixed_point_float->low_bits = fixed_point_float->low_bits >> 1;

    //if((fixed_point_float->very_low_bits & 1) == 1)
        // printf("Bits shifted Right out of Float!\n");
    fixed_point_float->very_low_bits = fixed_point_float->very_low_bits >> 1;

    // Add the Bits that been shited out of

    if(need_high_add)
        fixed_point_float->high_bits |= 0x8000000000000000;
    if(need_middle_add)
        fixed_point_float->middle_bits |= 0x8000000000000000;
    if(need_low_add)
        fixed_point_float->low_bits |= 0x8000000000000000;
    if(need_very_low_add)
        fixed_point_float->very_low_bits |= 0x8000000000000000;
}

// Shift the Bits of the given Fixed Point Float one bit to the left
void left_shift_fixed_point_float_V1(fixed_point_float_representation* fixed_point_float)
{
    // Stores if bits are shifted out of a 64 Bit integer and needs to be added to the higher 64 Bit integer
    
    unsigned char need_very_high_add = 0;
    unsigned char need_high_add = 0;
    unsigned char need_middle_add = 0;
    unsigned char need_low_add = 0;
    
    // Shifting the Bits starting with the lowest bits
    
    // if((fixed_point_float->very_high_bits & 0x8000000000000000) == 0x8000000000000000) // Checks if a bit is going to be shifted out
        // printf("Bits shifted Left out of Float!\n");
    fixed_point_float->very_high_bits = fixed_point_float->very_high_bits << 1;

    if((fixed_point_float->high_bits & 0x8000000000000000) == 0x8000000000000000)
        need_very_high_add = 1;
    fixed_point_float->high_bits = fixed_point_float->high_bits << 1;

    if((fixed_point_float->middle_bits & 0x8000000000000000) == 0x8000000000000000)
        need_high_add = 1;
    fixed_point_float->middle_bits = fixed_point_float->middle_bits << 1;

    if((fixed_point_float->low_bits & 0x8000000000000000) == 0x8000000000000000)
        need_middle_add = 1;
    fixed_point_float->low_bits = fixed_point_float->low_bits << 1;

    if((fixed_point_float->very_low_bits & 0x8000000000000000) == 0x8000000000000000)
        need_low_add = 1;
    fixed_point_float->very_low_bits = fixed_point_float->very_low_bits << 1;

    // Add the Bits that been shited out of

    if(need_very_high_add)
        fixed_point_float->very_high_bits |= 1;
    if(need_high_add)
        fixed_point_float->high_bits |= 1;
    if(need_middle_add)
        fixed_point_float->middle_bits |= 1;
    if(need_low_add)
        fixed_point_float->low_bits |= 1;
}

// Copy a Fixed Point Float
// Remember to Free it, if it is no longer used
void copy_fixed_point_float_V1(fixed_point_float_representation* origin, fixed_point_float_representation* target)
{
    target->very_high_bits = origin->very_high_bits;
    target->high_bits = origin->high_bits;
    target->middle_bits = origin->middle_bits;
    target->low_bits = origin->low_bits;
    target->very_low_bits = origin->very_low_bits;
}

// Shift the Bits of the given Fixed Point Float to the left as many times as specified
// This Function stores the result in a seperate Fixed Point Float and the argument is not changed
void left_shift_fixed_point_float_copy_V1(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation *result)
{
    copy_fixed_point_float_V1(fixed_point_float, result);
    for(int i = 0;i<times;i++)
        left_shift_fixed_point_float_V1(result);   
}

// Shift the Bits of the given Fixed Point Float to the right as many times as specified
// This Function stores the result in a seperate Fixed Point Float and the argument is not changed
void right_shift_fixed_point_float_copy_V1(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation *result)
{
    copy_fixed_point_float_V1(fixed_point_float, result);
    for(int i = 0;i<times;i++)
        right_shift_fixed_point_float_V1(result);
}

// Adds the second Fixed Point Float to the first
// a = a + b
void fixed_point_float_plus_V1(fixed_point_float_representation *first, fixed_point_float_representation *second)
{
    unsigned char carry = 0; // Carry bit

    uint64_t temp = first->very_low_bits;
    first->very_low_bits += second->very_low_bits;
    if(first->very_low_bits < temp)
        carry = 1;
    else
        carry = 0;    

    temp = first->low_bits;
    first->low_bits += second->low_bits + carry;
    if(first->low_bits < temp)
        carry = 1;
    else
        carry = 0;

    temp = first->middle_bits;
    first->middle_bits += second->middle_bits + carry;
    if(first->middle_bits < temp)
        carry = 1;
    else
        carry = 0;

    temp = first->high_bits;
    first->high_bits += second->high_bits + carry;
    if(first->high_bits < temp)
        carry = 1;
    else
        carry = 0;    

    temp = first->very_high_bits;
    first->very_high_bits += second->very_high_bits + carry;
}

// Subs the second Fixed Point Float from the first
// a = a - b
void fixed_point_float_sub_V1(fixed_point_float_representation *first, fixed_point_float_representation *second)
{
    unsigned char carry = 0;

    uint64_t temp = first->very_low_bits;
    first->very_low_bits -= second->very_low_bits;
    if(first->very_low_bits > temp)
        carry = 1;
    else
        carry = 0;    

    temp = first->low_bits;
    first->low_bits -= second->low_bits - carry;
    if(first->low_bits > temp)
        carry = 1;
    else
        carry = 0;

    temp = first->middle_bits;
    first->middle_bits -= second->middle_bits - carry;
    if(first->middle_bits > temp)
        carry = 1;
    else
        carry = 0;

    temp = first->high_bits;
    first->high_bits -= second->high_bits - carry;
    if(first->high_bits > temp)
        carry = 1;
    else
        carry = 0;    

    temp = first->very_high_bits;
    first->very_high_bits -= second->very_high_bits - carry;
}

// Multiplies the two given Fixed Point Floats and gives back the result
// This function does not change the inputs
// c = a * b
void fixed_point_float_mul_V1(fixed_point_float_representation *first, fixed_point_float_representation *second, fixed_point_float_representation *result)
{
    // This function uses the same principle as the plain old multiplication by Hand.
    // The second number is gone through bit by bit and if one bit is set the first number is multiplied by the value that bit stands for
    // The Multiplications are all powers of two, so there is used bit shifting for that
    //
    // Example of the Algorithmus: 2.0 * 5.25
    // 2.0 in fixed point representation:  ... 010.00 ...
    // 5.25 in fixed point representation: ... 101.01 ...
    //
    // 010.00 * 101.01
    // ---------------
    //         1000.00
    //          010.00
    //            0.10
    // ---------------
    //         1010.10
    //
    // 1010.10 is 10.5 in decimal. 2.0 * 5.25 = 10.5
    
    // Stores the result. Adds the result of one bit immediately after calculating is, instead of adding them all together at the end
    result->very_high_bits = 0;
    result->high_bits = 0;
    result->middle_bits = 0;
    result->low_bits = 0;
    result->very_low_bits = 0;

    fixed_point_float_representation* copy = alloca(sizeof(fixed_point_float_representation));
    copy->very_high_bits = 0;
    copy->high_bits = 0;
    copy->middle_bits = 0;
    copy->low_bits = 0;
    copy->very_low_bits = 0;

    // First Go throght all the bits ahead of the comma
    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (i + 32)) & 1) == 1) // Check if the Bit at the Location is set
        {
            // Multiplies the first float with the value the bit stands for.
            // And stores it in an temporary variable
            left_shift_fixed_point_float_copy_V1(first, i, copy);
            // Add the multiplicated value to the end result
            fixed_point_float_plus_V1(result, copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->high_bits >> i) & 1) == 1)
        {
            left_shift_fixed_point_float_copy_V1(first, i + 32, copy);
            // Add the multiplicated value to the end result
            fixed_point_float_plus_V1(result, copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->very_high_bits >> i) & 1) == 1)
        {
            left_shift_fixed_point_float_copy_V1(first, i + 96, copy);
            // Add the multiplicated value to the end result
            fixed_point_float_plus_V1(result, copy);
        }
    }

    // Then Go throght all the bits behind the comma
    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (31-i)) & 1) == 1)
        {
            right_shift_fixed_point_float_copy_V1(first, i + 1, copy);
            fixed_point_float_plus_V1(result, copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->low_bits >> (63-i)) & 1) == 1)
        {
            right_shift_fixed_point_float_copy_V1(first, i + 33, copy);
            fixed_point_float_plus_V1(result, copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->very_low_bits >> (63-i)) & 1) == 1)
        {
            right_shift_fixed_point_float_copy_V1(first, i + 97, copy);
            fixed_point_float_plus_V1(result, copy);
        }
    }
}

// !!!!! float can be infinity !!!!!!

float int_as_float_V1(unsigned int i)
{
    return *((float*)(&i));
}

unsigned int float_as_int_V1(float f)
{
    return *((unsigned int*)(&f));
}

// Deconstructs a float in IEEE 754 standard into its components 
void deconstruct_float_V1(float f, unsigned int* sign, unsigned int* exponent, unsigned int* fraction)
{
    unsigned int float_representation = float_as_int_V1(f);

    *sign = (float_representation & 0b10000000000000000000000000000000U) >> 31;
    *exponent = ((float_representation & 0b01111111100000000000000000000000U) >> 23);
    *fraction = float_representation & 0b00000000011111111111111111111111U;
}

// Construct components into a float in IEEE 754 standard
float construct_float_V1(unsigned int sign, unsigned int exponent, unsigned int fraction)
{
    unsigned int float_representation = (sign << 31) | ((exponent) << 23) | (fraction & 0b00000000011111111111111111111111U);

    return int_as_float_V1(float_representation);
}

// Checks if there are no bits set in the upper 160 Bits of the Float
unsigned char need_left_shift_V1(fixed_point_float_representation* fixed_point_float)
{
    return (fixed_point_float->very_high_bits == 0) && (fixed_point_float->high_bits == 0) && ((fixed_point_float->middle_bits & 0xFFFFFFFF00000000) == 0);
}

// Checks if there are bits set in the upper 161 Bits of the Float
unsigned char need_right_shift_V1(fixed_point_float_representation* fixed_point_float)
{
    return (fixed_point_float->very_high_bits != 0) || (fixed_point_float->high_bits != 0) || ((fixed_point_float->middle_bits & 0xFFFFFFFE00000000) != 0);
}

// Convert a 320 Bit Fixed Point Float into a IEEE 754 standard float
float convert_to_normal_float_V1(fixed_point_float_representation* fixed_point_float)
{
    // The 160 Bit, the Bits that stands for 2^0 needs to be set and no bits higher then that need to be set, to convert the Fixed Point Float to a IEEE 754 standard float
    
    fixed_point_float_representation *copy = alloca(sizeof(fixed_point_float_representation));
    copy_fixed_point_float_V1(fixed_point_float, copy);
    // Records the Shift that needed to be done, to align the float
    int shifts = 0;

    // Checks if none of the high 160 Bits are set
    while(need_left_shift_V1(copy))
    {
        // If so Bits needs to be shifted left as the 160 Bit needs to be set and, right shift is not possible as there are no bits set in the high 160 Bits
        shifts--;
        left_shift_fixed_point_float_V1(copy);
    }

    // Can only be true is the first loop was not executed
    // Checks if one of the high 161 Bits are set
    while(need_right_shift_V1(copy))
    {
        // If so Bits needs to be shifted right as the 160 Bit is the hightest bit that is allowed to be set
        shifts++;
        right_shift_fixed_point_float_V1(copy);
    }

    // Construct the IEEE 754 standard float
    // Shifts needs to be added to 127 as this is endoded in such a way
    // the 23 Bit fraction is currently stored in bits 31 - 9 of the middle_bits, so it needs to be shifted to the left to sit in bits 22 - 0, the and is only there to ignore any other bits other than the fraction
    float result = construct_float_V1(0, shifts + 127, (copy->middle_bits >> 9) & 0x7FFFFF);
    return result;
}

// Converts a IEEE 754 standard float into a 320 Bit Fixed Point Float
void convert_to_fixed_point_V1(float f, fixed_point_float_representation *result)
{
    result->very_high_bits = 0;
    result->high_bits = 0;
    result->middle_bits = 0;
    result->low_bits = 0;
    result->very_low_bits = 0;

    unsigned int sign = 0;
    int exponent_original = 0;
    int fraction_original = 0;

    deconstruct_float_V1(f, &sign, &exponent_original, &fraction_original);
    exponent_original -= 127;

    // In the IEEE 754 standard the 2^0 bit is always set in the standard and so not encoded in the bits
    result->middle_bits = ((uint64_t) 1) << 32;
    // Shift the fraction 9 bits so that it aligns with the point in the Fixed Point Float
    result->middle_bits += (((uint64_t)fraction_original) << 9);
    
    // Shift the Fixed Point Float as many times either left or right as the exponent tells
    for(int i = 0;i<exponent_original;i++)
    {
        left_shift_fixed_point_float_V1(result);
    }
    for(int i = 0;i>exponent_original;i--)
    {
        right_shift_fixed_point_float_V1(result);
    }
}

void impl_custom_power_of_two_2_V1(fixed_point_float_representation *fixed_point_float_base, fixed_point_float_representation *result)
{
    fixed_point_float_mul_V1(fixed_point_float_base, fixed_point_float_base, result);
}

void impl_custom_sqrt_above_one_V1(fixed_point_float_representation *fixed_point_float_target, fixed_point_float_representation *result)
{
    // Uses an crude and simple Algorithmus:
    // Start by finding two powers of two, where in between the solution is.
    // Then Half the search Area in each Step until you find the root
    //
    // Example: 5.0
    // 
    // Start Bounds:
    //  High: 2.0
    //  Low: 1.0
    //
    // First Step (Finding Bounds):
    //
    // 2.0^2 = 4.0
    // 4.0 is smaller than 5.0 so the bounds are to small
    // New Bounds:
    //  High: 2.0 * 2 = 4.0
    //  Low: 1.0 * 2 = 2.0
    //
    // 4.0^2 = 16.0
    // 16.0 is larger than 5.0 so bounds are correct
    //
    // Second Step (Finding the Root)
    //
    // Middle of the Bounds is now 3.0 (Bounds: 2.0, 4.0)
    // 3.0^2 = 9.0
    // 9.0 is larger than 5.0 so 3.0 is new top Bound
    // 
    // Middle of the Bounds is now 2.5 (Bounds: 2.0, 3.0)
    // 2.5^2 = 6.25
    // 6.25 is larger than 5.0 so 2.5 is new top Bound
    //
    // And so on
    
    fixed_point_float_representation* top_ceiling = alloca(sizeof(fixed_point_float_representation));
    top_ceiling->very_high_bits = 0;
    top_ceiling->high_bits = 0;
    top_ceiling->middle_bits = 8589934592; // 2
    top_ceiling->low_bits = 0;
    top_ceiling->very_low_bits = 0;

    fixed_point_float_representation* low_ceiling = alloca(sizeof(fixed_point_float_representation));
    low_ceiling->very_high_bits = 0;
    low_ceiling->high_bits = 0;
    low_ceiling->middle_bits = 4294967296; // 1
    low_ceiling->low_bits = 0;
    low_ceiling->very_low_bits = 0;

    fixed_point_float_representation* current_result = alloca(sizeof(fixed_point_float_representation));
    current_result->very_high_bits = 0;
    current_result->high_bits = 0;
    current_result->middle_bits = 0;
    current_result->low_bits = 0;
    current_result->very_low_bits = 0;

    fixed_point_float_representation* middle = alloca(sizeof(fixed_point_float_representation));
    middle->very_high_bits = 0;
    middle->high_bits = 0;
    middle->middle_bits = 0;
    middle->low_bits = 0;
    middle->very_low_bits = 0;

    fixed_point_float_representation* squared_middle = alloca(sizeof(fixed_point_float_representation));
    squared_middle->very_high_bits = 0;
    squared_middle->high_bits = 0;
    squared_middle->middle_bits = 0;
    squared_middle->low_bits = 0;
    squared_middle->very_low_bits = 0;

    float base = convert_to_normal_float_V1(fixed_point_float_target);

    fixed_point_float_mul_V1(top_ceiling, top_ceiling, current_result);
    while(convert_to_normal_float_V1(current_result) < base)
    {
        left_shift_fixed_point_float_V1(low_ceiling);
        left_shift_fixed_point_float_copy_V1(low_ceiling, 1, top_ceiling);
        fixed_point_float_mul_V1(top_ceiling, top_ceiling, current_result);
    }

    for(int i = 0;i<100;i++)
    {        
        copy_fixed_point_float_V1(top_ceiling, middle);
        fixed_point_float_sub_V1(middle, low_ceiling);
        
        right_shift_fixed_point_float_V1(middle);
        fixed_point_float_plus_V1(middle, low_ceiling);

        fixed_point_float_mul_V1(middle, middle, squared_middle);
        float squared_float = convert_to_normal_float_V1(squared_middle);
        if(squared_float == base)
        {
            copy_fixed_point_float_V1(middle, result);
        }
        else if(squared_float < base)
        {
            copy_fixed_point_float_V1(middle, low_ceiling);
        }
        else
        {
            copy_fixed_point_float_V1(middle, top_ceiling);
        }
    }

    copy_fixed_point_float_V1(low_ceiling, result);
}

void impl_custom_sqrt_below_one_V1(fixed_point_float_representation *fixed_point_float_target, fixed_point_float_representation *result)
{
    // Works the same as the impl_custom_sqrt_above_one method just for numbers below one
    // The Algorithmus is explained in the other method
    // The Algorithmus is the same only some greater and smaller are changed to work for numbers below one
    
    fixed_point_float_representation* top_ceiling = alloca(sizeof(fixed_point_float_representation));
    top_ceiling->very_high_bits = 0;
    top_ceiling->high_bits = 0;
    top_ceiling->middle_bits = 4294967296; // 1
    top_ceiling->low_bits = 0;
    top_ceiling->very_low_bits = 0;

    fixed_point_float_representation* low_ceiling = alloca(sizeof(fixed_point_float_representation));
    low_ceiling->very_high_bits = 0;
    low_ceiling->high_bits = 0;
    low_ceiling->middle_bits = 2147483648; // 0.5
    low_ceiling->low_bits = 0;
    low_ceiling->very_low_bits = 0;

    fixed_point_float_representation* current_result = alloca(sizeof(fixed_point_float_representation));
    current_result->very_high_bits = 0;
    current_result->high_bits = 0;
    current_result->middle_bits = 0;
    current_result->low_bits = 0;
    current_result->very_low_bits = 0;

    fixed_point_float_representation* middle = alloca(sizeof(fixed_point_float_representation));
    middle->very_high_bits = 0;
    middle->high_bits = 0;
    middle->middle_bits = 0;
    middle->low_bits = 0;
    middle->very_low_bits = 0;

    fixed_point_float_representation* squared_middle = alloca(sizeof(fixed_point_float_representation));
    squared_middle->very_high_bits = 0;
    squared_middle->high_bits = 0;
    squared_middle->middle_bits = 0;
    squared_middle->low_bits = 0;
    squared_middle->very_low_bits = 0;

    float base = convert_to_normal_float_V1(fixed_point_float_target);

    fixed_point_float_mul_V1(low_ceiling, low_ceiling, current_result);
    while(convert_to_normal_float_V1(current_result) > base)
    {
        right_shift_fixed_point_float_V1(top_ceiling);
        right_shift_fixed_point_float_copy_V1(top_ceiling, 1, low_ceiling);
        fixed_point_float_mul_V1(low_ceiling, low_ceiling, current_result);
    }

    for(int i = 0;i<100;i++)
    {        
        copy_fixed_point_float_V1(top_ceiling, middle);
        fixed_point_float_sub_V1(middle, low_ceiling);
        
        right_shift_fixed_point_float_V1(middle);
        fixed_point_float_plus_V1(middle, low_ceiling);

        fixed_point_float_mul_V1(middle, middle, squared_middle);
        float squared_float = convert_to_normal_float_V1(squared_middle);
        if(squared_float == base)
        {
            copy_fixed_point_float_V1(middle, result);
        }
        else if(squared_float < base)
        {
            copy_fixed_point_float_V1(middle, low_ceiling);
        }
        else
        {
            copy_fixed_point_float_V1(middle, top_ceiling);
        }
    }

    copy_fixed_point_float_V1(low_ceiling, result);
}

void impl_custom_power_of_one_half_V1(fixed_point_float_representation *base, fixed_point_float_representation *result)
{
    if(convert_to_normal_float_V1(base) >= 1.0f)
        return impl_custom_sqrt_above_one_V1(base, result);
    else
        return impl_custom_sqrt_below_one_V1(base, result);    
}

void impl_custom_multiple_power_of_two_V1(fixed_point_float_representation *base, int times, fixed_point_float_representation *result)
{
    if(times == 0)
    {
        convert_to_fixed_point_V1(1.0f, result);
        return;
    }
    
    fixed_point_float_representation* current = alloca(sizeof(fixed_point_float_representation));
    fixed_point_float_representation* temp = alloca(sizeof(fixed_point_float_representation));

    copy_fixed_point_float_V1(base, current);
    for(int i = 1;i<times;i++)
    {
        //print_fixed_point_float(current);
        impl_custom_power_of_two_2_V1(current, temp);
        copy_fixed_point_float_V1(temp, current);
    }
    for(int i = 0;i>times;i--)
    {
        impl_custom_power_of_one_half_V1(current, temp);
        copy_fixed_point_float_V1(temp, current);
    }

    copy_fixed_point_float_V1(current, result);
}

// TODO
// Exponent can only works for positive, make it work with negative
// Test it
float impl_custom_2_V1(float base, float exponent)
{
    // Converts the inputs in Fixed Points Floats and then use Math to calculate.
    // b = base
    // e = exponent 
    //
    // b^e
    //
    // e is used in binary interpretation
    // e = 2^2 + 2^0 + 2^-1 ...
    //   b^(2^2 + 2^0 + 2^-1) =
    // = b^(2^2) * b^(2^0) * b^(2^-1)
    
    fixed_point_float_representation *fixed_point_float_base = alloca(sizeof(fixed_point_float_representation));
    convert_to_fixed_point_V1(base, fixed_point_float_base);
    fixed_point_float_representation *fixed_point_float_exponent = alloca(sizeof(fixed_point_float_representation));
    convert_to_fixed_point_V1(exponent, fixed_point_float_exponent);

    fixed_point_float_representation* result = alloca(sizeof(fixed_point_float_representation));
    result->very_high_bits = 0;
    result->high_bits = 0;
    result->middle_bits = 4294967296; // 1
    result->low_bits = 0;
    result->very_low_bits = 0;

    fixed_point_float_representation* temp = alloca(sizeof(fixed_point_float_representation));
    temp->very_high_bits = 0;
    temp->high_bits = 0;
    temp->middle_bits = 0;
    temp->low_bits = 0;
    temp->very_low_bits = 0;

    fixed_point_float_representation* temp2 = alloca(sizeof(fixed_point_float_representation));
    temp2->very_high_bits = 0;
    temp2->high_bits = 0;
    temp2->middle_bits = 0;
    temp2->low_bits = 0;
    temp2->very_low_bits = 0;
    
    for(int i = 0;i<=32;i++)
    {
        if(((fixed_point_float_exponent->middle_bits >> (32 - i)) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, -i, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->low_bits >> (63-i)) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, -i - 32, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->very_low_bits >> (63-i)) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, -i - 96, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }

    for(int i = 1;i<=32;i++)
    {
        if(((fixed_point_float_exponent->middle_bits >> (i + 31)) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, i, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->high_bits >> i) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, i + 32, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->very_high_bits >> i) & 1) == 1)
        {
            impl_custom_multiple_power_of_two_V1(fixed_point_float_base, i + 96, temp);
            fixed_point_float_mul_V1(result, temp, temp2);
            copy_fixed_point_float_V1(temp2, result);
        }
    }

    float result_float = convert_to_normal_float_V1(result);
    if(base < 0)
        result_float = -result_float;

    return result_float;
}