#include "asm_functions.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    uint64_t middle_bits;
    uint64_t low_bits;
    uint64_t very_low_bits;
} fixed_point_float_representation_V2;

// Shift the Bits of the given Fixed Point Float one bit to the right
void right_shift_fixed_point_float_V2(fixed_point_float_representation_V2* fixed_point_float)
{
    // Stores if bits are shifted out of a 64 Bit integer and needs to be added to the lower 64 Bit integer

    unsigned char need_low_add = 0;
    unsigned char need_very_low_add = 0;
    
    // Shifting the Bits starting with the highest bits

    if((fixed_point_float->middle_bits & 1) == 1)
        need_low_add = 1;
    fixed_point_float->middle_bits = fixed_point_float->middle_bits >> 1;

    if((fixed_point_float->low_bits & 1) == 1)
        need_very_low_add = 1;
    fixed_point_float->low_bits = fixed_point_float->low_bits >> 1;

    fixed_point_float->very_low_bits = fixed_point_float->very_low_bits >> 1;

    // Add the Bits that been shited out of

    if(need_low_add)
        fixed_point_float->low_bits |= 0x8000000000000000;
    if(need_very_low_add)
        fixed_point_float->very_low_bits |= 0x8000000000000000;
}

// Shift the Bits of the given Fixed Point Float one bit to the left
void left_shift_fixed_point_float_V2(fixed_point_float_representation_V2* fixed_point_float)
{
    // Stores if bits are shifted out of a 64 Bit integer and needs to be added to the higher 64 Bit integer
    
    unsigned char need_middle_add = 0;
    unsigned char need_low_add = 0;
    
    // Shifting the Bits starting with the lowest bits
    
    // if((fixed_point_float->middle_bits & 0x8000000000000000) == 0x8000000000000000)

    fixed_point_float->middle_bits = fixed_point_float->middle_bits << 1;

    if((fixed_point_float->low_bits & 0x8000000000000000) == 0x8000000000000000)
        need_middle_add = 1;
    fixed_point_float->low_bits = fixed_point_float->low_bits << 1;

    if((fixed_point_float->very_low_bits & 0x8000000000000000) == 0x8000000000000000)
        need_low_add = 1;
    fixed_point_float->very_low_bits = fixed_point_float->very_low_bits << 1;

    // Add the Bits that been shited out of

    if(need_middle_add)
        fixed_point_float->middle_bits |= 1;
    if(need_low_add)
        fixed_point_float->low_bits |= 1;
}

// Copy a Fixed Point Float
// Remember to Free it, if it is no longer used
fixed_point_float_representation_V2* copy_fixed_point_float_V2(fixed_point_float_representation_V2* fixed_point_float_to_copy)
{
    fixed_point_float_representation_V2 *fixed_point_float = malloc(sizeof(fixed_point_float_representation_V2));
    fixed_point_float->middle_bits = fixed_point_float_to_copy->middle_bits;
    fixed_point_float->low_bits = fixed_point_float_to_copy->low_bits;
    fixed_point_float->very_low_bits = fixed_point_float_to_copy->very_low_bits;

    return fixed_point_float;
}

// Shift the Bits of the given Fixed Point Float to the left as many times as specified
// This Function stores the result in a seperate Fixed Point Float and the argument is not changed
fixed_point_float_representation_V2* left_shift_fixed_point_float_copy_V2(fixed_point_float_representation_V2* fixed_point_float, int times)
{
    fixed_point_float_representation_V2 *copy = copy_fixed_point_float_V2(fixed_point_float);
    for(int i = 0;i<times;i++)
        left_shift_fixed_point_float_V2(copy);
    return copy;    
}

// Shift the Bits of the given Fixed Point Float to the right as many times as specified
// This Function stores the result in a seperate Fixed Point Float and the argument is not changed
fixed_point_float_representation_V2* right_shift_fixed_point_float_copy_V2(fixed_point_float_representation_V2* fixed_point_float, int times)
{
    fixed_point_float_representation_V2 *copy = copy_fixed_point_float_V2(fixed_point_float);
    for(int i = 0;i<times;i++)
        right_shift_fixed_point_float_V2(copy);
    return copy;    
}

// Adds the second Fixed Point Float to the first
// a = a + b
void fixed_point_float_plus_V2(fixed_point_float_representation_V2 *first, fixed_point_float_representation_V2 *second)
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
}

// Subs the second Fixed Point Float from the first
// a = a - b
void fixed_point_float_sub_V2(fixed_point_float_representation_V2 *first, fixed_point_float_representation_V2 *second)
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
}

// Multiplies the two given Fixed Point Floats and gives back the result
// This function does not change the inputs
// c = a * b
fixed_point_float_representation_V2* fixed_point_float_mul_V2(fixed_point_float_representation_V2 *first, fixed_point_float_representation_V2 *second)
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
    fixed_point_float_representation_V2 *result = malloc(sizeof(fixed_point_float_representation_V2));
    result->middle_bits = 0;
    result->low_bits = 0;
    result->very_low_bits = 0;

    // First Go throght all the bits ahead of the comma
    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (i + 32)) & 1) == 1) // Check if the Bit at the Location is set
        {
            // Multiplies the first float with the value the bit stands for.
            // And stores it in an temporary variable
            fixed_point_float_representation_V2* copy = left_shift_fixed_point_float_copy_V2(first, i);
            // Add the multiplicated value to the end result
            fixed_point_float_plus_V2(result, copy);
            // The temporary variable is no longer used. free it
            free(copy);
        }
    }

    // Then Go throght all the bits behind the comma
    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (31-i)) & 1) == 1)
        {
            fixed_point_float_representation_V2* copy = right_shift_fixed_point_float_copy_V2(first, i + 1);
            fixed_point_float_plus_V2(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation_V2* copy = right_shift_fixed_point_float_copy_V2(first, i + 1 + 32);
            fixed_point_float_plus_V2(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->very_low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation_V2* copy = right_shift_fixed_point_float_copy_V2(first, i + 1 + 96);
            fixed_point_float_plus_V2(result, copy);
            free(copy);
        }
    }

    return result;
}

// !!!!! float can be infinity !!!!!!

float int_as_float_V2(unsigned int i)
{
    return *((float*)(&i));
}

unsigned int float_as_int_V2(float f)
{
    return *((unsigned int*)(&f));
}

// Deconstructs a float in IEEE 754 standard into its components 
void deconstruct_float_V2(float f, unsigned int* sign, unsigned int* exponent, unsigned int* fraction)
{
    unsigned int float_representation = float_as_int_V2(f);

    *sign = (float_representation & 0b10000000000000000000000000000000U) >> 31;
    *exponent = ((float_representation & 0b01111111100000000000000000000000U) >> 23);
    *fraction = float_representation & 0b00000000011111111111111111111111U;
}

// Construct components into a float in IEEE 754 standard
float construct_float_V2(unsigned int sign, unsigned int exponent, unsigned int fraction)
{
    unsigned int float_representation = (sign << 31) | ((exponent) << 23) | (fraction & 0b00000000011111111111111111111111U);

    return int_as_float_V2(float_representation);
}

void print_float_V2(float f)
{   
    unsigned int sign = 0;
    int exponent = 0;
    int fraction = 0;

    deconstruct_float_V2(f, &sign, &exponent, &fraction);

    printf("%f:\n\tSign: %d\n\tExponent: %d\n\tFraction: %d\n", f, sign, exponent, fraction);
}

// Checks if there are no bits set in the upper 160 Bits of the Float
unsigned char need_left_shift_V2(fixed_point_float_representation_V2* fixed_point_float)
{
    return (fixed_point_float->middle_bits & 0xFFFFFFFF00000000) == 0;
}

// Checks if there are bits set in the upper 161 Bits of the Float
unsigned char need_right_shift_V2(fixed_point_float_representation_V2* fixed_point_float)
{
    return (fixed_point_float->middle_bits & 0xFFFFFFFE00000000) != 0;
}

// Convert a 320 Bit Fixed Point Float into a IEEE 754 standard float
float convert_to_normal_float_V2(fixed_point_float_representation_V2* fixed_point_float)
{
    // The 160 Bit, the Bits that stands for 2^0 needs to be set and no bits higher then that need to be set, to convert the Fixed Point Float to a IEEE 754 standard float
    
    fixed_point_float_representation_V2 *copy = copy_fixed_point_float_V2(fixed_point_float);
    // Records the Shift that needed to be done, to align the float
    int shifts = 0;

    uint64_t isZero = copy->middle_bits | copy->low_bits | copy->very_low_bits;
    if(isZero == 0)
    {
        return 0;
    }

    // Checks if none of the high 160 Bits are set
    while(need_left_shift_V2(copy))
    {
        // If so Bits needs to be shifted left as the 160 Bit needs to be set and, right shift is not possible as there are no bits set in the high 160 Bits
        shifts--;
        left_shift_fixed_point_float_V2(copy);
    }

    // Can only be true is the first loop was not executed
    // Checks if one of the high 161 Bits are set
    while(need_right_shift_V2(copy))
    {
        // If so Bits needs to be shifted right as the 160 Bit is the hightest bit that is allowed to be set
        shifts++;
        right_shift_fixed_point_float_V2(copy);
    }

    // Construct the IEEE 754 standard float
    // Shifts needs to be added to 127 as this is endoded in such a way
    // the 23 Bit fraction is currently stored in bits 31 - 9 of the middle_bits, so it needs to be shifted to the left to sit in bits 22 - 0, the and is only there to ignore any other bits other than the fraction
    float result = construct_float_V2(0, shifts + 127, (copy->middle_bits >> 9) & 0x7FFFFF);
    free(copy);
    return result;
}

// Converts a IEEE 754 standard float into a 320 Bit Fixed Point Float
fixed_point_float_representation_V2* convert_to_fixed_point_V2(float f)
{
    fixed_point_float_representation_V2 *fixed_point_float = malloc(sizeof(fixed_point_float_representation_V2));
    fixed_point_float->middle_bits = 0;
    fixed_point_float->low_bits = 0;
    fixed_point_float->very_low_bits = 0;

    unsigned int sign = 0;
    int exponent_original = 0;
    int fraction_original = 0;

    deconstruct_float_V2(f, &sign, &exponent_original, &fraction_original);

    if((sign == 0) && (exponent_original == 0) && (fraction_original == 0))
        return fixed_point_float;

    exponent_original -= 127;

    // In the IEEE 754 standard the 2^0 bit is always set in the standard and so not encoded in the bits
    fixed_point_float->middle_bits = ((uint64_t) 1) << 32;
    // Shift the fraction 9 bits so that it aligns with the point in the Fixed Point Float
    fixed_point_float->middle_bits += (((uint64_t)fraction_original) << 9);
    
    // Shift the Fixed Point Float as many times either left or right as the exponent tells
    for(int i = 0;i<exponent_original;i++)
    {
        left_shift_fixed_point_float_V2(fixed_point_float);
    }
    for(int i = 0;i>exponent_original;i--)
    {
        right_shift_fixed_point_float_V2(fixed_point_float);
    }

    return fixed_point_float;
}

void print_fixed_point_float_V2(fixed_point_float_representation_V2 *fixed_point_float)
{
    float result = convert_to_normal_float_V2(fixed_point_float);

    //printf("%f\n", result);
    print_float_V2(result);
}

void print_fixed_point_float_intern_V2(fixed_point_float_representation_V2 *fixed_point_float)
{
    float result = convert_to_normal_float_V2(fixed_point_float);
    printf("%.30f:\nMiddle: %ld\n\tLow: %ld\n\tVery Low: %ld\n", result, fixed_point_float->middle_bits, fixed_point_float->low_bits, fixed_point_float->very_low_bits);
}

fixed_point_float_representation_V2 *impl_custom_power_of_two_2_V2(fixed_point_float_representation_V2 *fixed_point_float_base)
{
    fixed_point_float_representation_V2 *result = fixed_point_float_mul_V2(fixed_point_float_base, fixed_point_float_base);

    return result;
}

fixed_point_float_representation_V2 *impl_custom_sqrt_above_one_V2(fixed_point_float_representation_V2 *fixed_point_float_target)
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
    
    float base = convert_to_normal_float_V2(fixed_point_float_target);
    fixed_point_float_representation_V2 *top_ceiling = convert_to_fixed_point_V2(2.0f);
    fixed_point_float_representation_V2 *low_ceiling = convert_to_fixed_point_V2(1.0f);

    fixed_point_float_representation_V2 *current_result = fixed_point_float_mul_V2(top_ceiling, top_ceiling);
    while(convert_to_normal_float_V2(current_result) < base)
    {
        free(current_result);
        free(top_ceiling);

        left_shift_fixed_point_float_V2(low_ceiling);
        top_ceiling = left_shift_fixed_point_float_copy_V2(low_ceiling, 1);
        current_result = fixed_point_float_mul_V2(top_ceiling, top_ceiling);
    }

    for(int i = 0;i<100;i++)
    {        
        fixed_point_float_representation_V2 *middle = copy_fixed_point_float_V2(top_ceiling);
        fixed_point_float_sub_V2(middle, low_ceiling);
        
        right_shift_fixed_point_float_V2(middle);
        fixed_point_float_plus_V2(middle, low_ceiling);

        fixed_point_float_representation_V2 *squared_middle = fixed_point_float_mul_V2(middle, middle);
        float squared_float = convert_to_normal_float_V2(squared_middle);
        free(squared_middle);
        if(squared_float == base)
        {
            free(current_result);
            free(low_ceiling);
            free(top_ceiling);

            return middle;
        }
        else if(squared_float < base)
        {
            free(low_ceiling);
            low_ceiling = middle;
        }
        else
        {
            free(top_ceiling);
            top_ceiling = middle;
        }
    }

    //print_fixed_point_float(top_ceiling);
    //print_fixed_point_float(middle);
    //print_fixed_point_float(low_ceiling);

    free(current_result);
    free(top_ceiling);
    return low_ceiling;
}

fixed_point_float_representation_V2 *impl_custom_sqrt_below_one_V2(fixed_point_float_representation_V2 *fixed_point_float_target)
{
    // Works the same as the impl_custom_sqrt_above_one method just for numbers below one
    // The Algorithmus is explained in the other method
    // The Algorithmus is the same only some greater and smaller are changed to work for numbers below one
    
    float base = convert_to_normal_float_V2(fixed_point_float_target);

    fixed_point_float_representation_V2 *top_ceiling = convert_to_fixed_point_V2(1.0f);
    fixed_point_float_representation_V2 *low_ceiling = convert_to_fixed_point_V2(0.5f);

    fixed_point_float_representation_V2 *current_result = fixed_point_float_mul_V2(low_ceiling, low_ceiling);
    while(convert_to_normal_float_V2(current_result) > base)
    {
        free(current_result);
        free(low_ceiling);

        right_shift_fixed_point_float_V2(top_ceiling);
        low_ceiling = right_shift_fixed_point_float_copy_V2(top_ceiling, 1);
        current_result = fixed_point_float_mul_V2(low_ceiling, low_ceiling);
    }

    for(int i = 0;i<100;i++)
    {
        
        fixed_point_float_representation_V2 *middle = copy_fixed_point_float_V2(top_ceiling);
        fixed_point_float_sub_V2(middle, low_ceiling);
        
        right_shift_fixed_point_float_V2(middle);
        fixed_point_float_plus_V2(middle, low_ceiling);

        fixed_point_float_representation_V2 *squared_middle = fixed_point_float_mul_V2(middle, middle);
        float squared_float = convert_to_normal_float_V2(squared_middle);
        free(squared_middle);
        if(squared_float == base)
        {
            free(current_result);
            free(low_ceiling);
            free(top_ceiling);

            return middle;
        }
        else if(squared_float < base)
        {
            free(low_ceiling);
            low_ceiling = middle;
        }
        else
        {
            free(top_ceiling);
            top_ceiling = middle;
        }
    }

    //print_fixed_point_float(top_ceiling);
    //print_fixed_point_float(middle);
    //print_fixed_point_float(low_ceiling);

    free(current_result);
    free(top_ceiling);
    return low_ceiling;
}

fixed_point_float_representation_V2 *impl_custom_power_of_one_half_V2(fixed_point_float_representation_V2 *base)
{
    if(convert_to_normal_float_V2(base) >= 1.0f)
        return impl_custom_sqrt_above_one_V2(base);
    else
        return impl_custom_sqrt_below_one_V2(base);    
}

fixed_point_float_representation_V2 *impl_custom_multiple_power_of_two_V2(fixed_point_float_representation_V2 *base, int times)
{
    if(times == 0)
        return convert_to_fixed_point_V2(1.0f);
    
    fixed_point_float_representation_V2 *current = copy_fixed_point_float_V2(base);
    for(int i = 1;i<times;i++)
    {
        //print_fixed_point_float(current);
        fixed_point_float_representation_V2 *temp = impl_custom_power_of_two_2_V2(current);
        free(current);
        current = temp;
    }
    for(int i = 0;i>times;i--)
    {
        fixed_point_float_representation_V2 *temp = impl_custom_power_of_one_half_V2(current);
        free(current);
        current = temp;
    }
    return current;
}

// TODO
// Exponent can only works for positive, make it work with negative
// Test it
float impl_custom_2_V2(float base, float exponent)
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
    
    fixed_point_float_representation_V2 *fixed_point_float_base = convert_to_fixed_point_V2(base);
    fixed_point_float_representation_V2 *fixed_point_float_exponent = convert_to_fixed_point_V2(exponent);

    fixed_point_float_representation_V2 *result = convert_to_fixed_point_V2(1.0f);

    
    for(int i = 0;i<=32;i++)
    {
        if(((fixed_point_float_exponent->middle_bits >> (32 - i)) & 1) == 1)
        {
            fixed_point_float_representation_V2 *temp = impl_custom_multiple_power_of_two_V2(fixed_point_float_base, -i);
            fixed_point_float_representation_V2 *temp2 = fixed_point_float_mul_V2(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation_V2 *temp = impl_custom_multiple_power_of_two_V2(fixed_point_float_base, -i - 32);
            fixed_point_float_representation_V2 *temp2 = fixed_point_float_mul_V2(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->very_low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation_V2 *temp = impl_custom_multiple_power_of_two_V2(fixed_point_float_base, -i - 96);
            fixed_point_float_representation_V2 *temp2 = fixed_point_float_mul_V2(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }

    for(int i = 1;i<=32;i++)
    {
        if(((fixed_point_float_exponent->middle_bits >> (i + 31)) & 1) == 1)
        {
            //printf("%d\n", i);
            fixed_point_float_representation_V2 *temp = impl_custom_multiple_power_of_two_V2(fixed_point_float_base, i);
            //print_fixed_point_float(temp);
            fixed_point_float_representation_V2 *temp2 = fixed_point_float_mul_V2(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }

    float result_float = convert_to_normal_float_V2(result);
    if(base < 0)
        result_float = -result_float;

    free(result);
    free(fixed_point_float_base);
    free(fixed_point_float_exponent);
    return result_float;
}

//void test()
//{
//    printf("Start Test!\n");
    
//    double max_error = 0;

//    for(float f = 0.0f;f<=1000000.0f;f+=0.1f)
//    {
//        float custom = impl_custom_power_of_two(f);
//        float right = impl_c(f, 2.0f);

//        if(custom != right)
//        {
            //printf("Mismatch for Float %f: Expected %f but got %f\n", f, right, custom);
//            double error = custom - right;
//            double procental = error / (double)right;
//            if(procental > max_error)
//                max_error = procental;

            //print_float(f);
            //print_float(right);
            //print_float(custom);
            
            //return;
//        }
//    }
//    printf("Finished Test! Max Error: %.20f%%\n", max_error * 100);
//}

// void time_trial(float base, float expo)
// {
//     struct timespec my_v3_start;
//     struct timespec my_v3_finish;
//     timespec_get(&my_v3_start, TIME_UTC);

//     float r4 = impl_custom_2_v3(base, expo);

//     timespec_get(&my_v3_finish, TIME_UTC);
    
//     struct timespec my_v2_start;
//     struct timespec my_v2_finish;
//     timespec_get(&my_v2_start, TIME_UTC);

//     float r3 = impl_custom_2_v2(base, expo);

//     timespec_get(&my_v2_finish, TIME_UTC);
    
//     struct timespec my_start;
//     struct timespec my_finish;
//     timespec_get(&my_start, TIME_UTC);

//     float r = impl_custom_2(base, expo);

//     timespec_get(&my_finish, TIME_UTC);

//     struct timespec asm_start;
//     struct timespec asm_finish;
//     timespec_get(&asm_start, TIME_UTC);

//     float r2 = asm_impl_custom_2(base, expo);

//     timespec_get(&asm_finish, TIME_UTC);

//     printf("My V3 Time: %ld\nMy V2 Time: %ld\nMy Time: %ld \nASM Time: %ld\n", my_v3_finish.tv_nsec - my_v3_start.tv_nsec, my_v2_finish.tv_nsec - my_v2_start.tv_nsec, my_finish.tv_nsec - my_start.tv_nsec, asm_finish.tv_nsec - asm_start.tv_nsec);
//     printf("My V3 Value: %.30f\nMy V2 Value: %.30f\nMy Value:  %.30f\nASM Value: %.30f\n", r4, r3, r, r2);
// }
