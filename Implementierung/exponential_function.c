#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    uint64_t very_high_bits;
    uint64_t high_bits;
    uint64_t middle_bits;
    uint64_t low_bits;
    uint64_t very_low_bits;
} fixed_point_float_representation;

void right_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float)
{
    unsigned char need_high_add = 0;
    unsigned char need_middle_add = 0;
    unsigned char need_low_add = 0;
    unsigned char need_very_low_add = 0;
    
    if((fixed_point_float->very_high_bits & 1) == 1)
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

    if((fixed_point_float->very_low_bits & 1) == 1)
        printf("Bits shifted Right out of Float!\n");
    fixed_point_float->very_low_bits = fixed_point_float->very_low_bits >> 1;

    if(need_high_add)
        fixed_point_float->high_bits |= 0x8000000000000000;
    if(need_middle_add)
        fixed_point_float->middle_bits |= 0x8000000000000000;
    if(need_low_add)
        fixed_point_float->low_bits |= 0x8000000000000000;
    if(need_very_low_add)
        fixed_point_float->very_low_bits |= 0x8000000000000000;
}

void left_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float)
{
    unsigned char need_very_high_add = 0;
    unsigned char need_high_add = 0;
    unsigned char need_middle_add = 0;
    unsigned char need_low_add = 0;
    
    
    if((fixed_point_float->very_high_bits & 0x8000000000000000) == 0x8000000000000000)
        printf("Bits shifted Left out of Float!\n");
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

    if(need_very_high_add)
        fixed_point_float->very_high_bits |= 1;
    if(need_high_add)
        fixed_point_float->high_bits |= 1;
    if(need_middle_add)
        fixed_point_float->middle_bits |= 1;
    if(need_low_add)
        fixed_point_float->low_bits |= 1;
}

fixed_point_float_representation* copy_fixed_point_float(fixed_point_float_representation* fixed_point_float_to_copy)
{
    fixed_point_float_representation *fixed_point_float = malloc(sizeof(fixed_point_float_representation));
    fixed_point_float->very_high_bits = fixed_point_float_to_copy->very_high_bits;
    fixed_point_float->high_bits = fixed_point_float_to_copy->high_bits;
    fixed_point_float->middle_bits = fixed_point_float_to_copy->middle_bits;
    fixed_point_float->low_bits = fixed_point_float_to_copy->low_bits;
    fixed_point_float->very_low_bits = fixed_point_float_to_copy->very_low_bits;

    return fixed_point_float;
}

fixed_point_float_representation* left_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times)
{
    fixed_point_float_representation *copy = copy_fixed_point_float(fixed_point_float);
    for(int i = 0;i<times;i++)
        left_shift_fixed_point_float(copy);
    return copy;    
}

fixed_point_float_representation* right_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times)
{
    fixed_point_float_representation *copy = copy_fixed_point_float(fixed_point_float);
    for(int i = 0;i<times;i++)
        right_shift_fixed_point_float(copy);
    return copy;    
}

void fixed_point_float_plus(fixed_point_float_representation *first, fixed_point_float_representation *second)
{
    unsigned char carry = 0;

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

void fixed_point_float_minus(fixed_point_float_representation *first, fixed_point_float_representation *second)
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

fixed_point_float_representation* fixed_point_float_times(fixed_point_float_representation *first, fixed_point_float_representation *second)
{
    fixed_point_float_representation *result = malloc(sizeof(fixed_point_float_representation));
    result->very_high_bits = 0;
    result->high_bits = 0;
    result->middle_bits = 0;
    result->low_bits = 0;
    result->very_low_bits = 0;

    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (i + 32)) & 1) == 1)
        {
            fixed_point_float_representation* copy = left_shift_fixed_point_float_copy(first, i);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->high_bits >> i) & 1) == 1)
        {
            fixed_point_float_representation* copy = left_shift_fixed_point_float_copy(first, i + 32);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->very_high_bits >> i) & 1) == 1)
        {
            fixed_point_float_representation* copy = left_shift_fixed_point_float_copy(first, i + 96);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }

    for(int i = 0;i<32;i++)
    {
        if(((second->middle_bits >> (31-i)) & 1) == 1)
        {
            fixed_point_float_representation* copy = right_shift_fixed_point_float_copy(first, i + 1);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation* copy = right_shift_fixed_point_float_copy(first, i + 1 + 32);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((second->very_low_bits >> (63-i)) & 1) == 1)
        {
            fixed_point_float_representation* copy = right_shift_fixed_point_float_copy(first, i + 1 + 96);
            fixed_point_float_plus(result, copy);
            free(copy);
        }
    }

    return result;
}

// !!!!! float can be infinity !!!!!!

float int_as_float(unsigned int i)
{
    return *((float*)(&i));
}

unsigned int float_as_int(float f)
{
    return *((unsigned int*)(&f));
}

void deconstruct_float(float f, unsigned int* sign, unsigned int* exponent, unsigned int* fraction)
{
    unsigned int float_representation = float_as_int(f);

    *sign = (float_representation & 0b10000000000000000000000000000000U) >> 31;
    *exponent = ((float_representation & 0b01111111100000000000000000000000U) >> 23);
    *fraction = float_representation & 0b00000000011111111111111111111111U;
}

float construct_float(unsigned int sign, unsigned int exponent, unsigned int fraction)
{
    unsigned int float_representation = (sign << 31) | ((exponent) << 23) | (fraction & 0b00000000011111111111111111111111U);

    return int_as_float(float_representation);
}

void print_float(float f)
{   
    unsigned int sign = 0;
    int exponent = 0;
    int fraction = 0;

    deconstruct_float(f, &sign, &exponent, &fraction);

    printf("%f:\n\tSign: %d\n\tExponent: %d\n\tFraction: %d\n", f, sign, exponent, fraction);
}

unsigned char need_left_shift(fixed_point_float_representation* fixed_point_float)
{
    return (fixed_point_float->very_high_bits == 0) && (fixed_point_float->high_bits == 0) && ((fixed_point_float->middle_bits & 0xFFFFFFFF00000000) == 0);
}

unsigned char need_right_shift(fixed_point_float_representation* fixed_point_float)
{
    return (fixed_point_float->very_high_bits != 0) || (fixed_point_float->high_bits != 0) || ((fixed_point_float->middle_bits & 0xFFFFFFFE00000000) != 0);
}

float convert_to_normal_float(fixed_point_float_representation* fixed_point_float)
{
    fixed_point_float_representation *copy = copy_fixed_point_float(fixed_point_float);
    int shifts = 0;

    //printf("%lld\n", copy->very_low_bits);

    while(need_left_shift(copy))
    {
        //printf("Left Shift\n");
        shifts--;
        left_shift_fixed_point_float(copy);
    }

    while(need_right_shift(copy))
    {
        //printf("Right Shift\n");
        shifts++;
        right_shift_fixed_point_float(copy);
    }

    float result = construct_float(0, shifts + 127, (copy->middle_bits >> 9) & 0x7FFFFF);
    free(copy);
    return result;
}

fixed_point_float_representation* convert_to_fixed_point(float f)
{
    fixed_point_float_representation *fixed_point_float = malloc(sizeof(fixed_point_float_representation));
    fixed_point_float->very_high_bits = 0;
    fixed_point_float->high_bits = 0;
    fixed_point_float->middle_bits = 0;
    fixed_point_float->low_bits = 0;
    fixed_point_float->very_low_bits = 0;

    unsigned int sign = 0;
    int exponent_original = 0;
    int fraction_original = 0;

    deconstruct_float(f, &sign, &exponent_original, &fraction_original);
    exponent_original -= 127;

    fixed_point_float->middle_bits = ((uint64_t) 1) << 32;
    fixed_point_float->middle_bits += (((unsigned long long)fraction_original) << 9);
    //printf("%lld\n", fixed_point_float->middle_bits);
    for(int i = 0;i<exponent_original;i++)
    {
        left_shift_fixed_point_float(fixed_point_float);
    }
    for(int i = 0;i>exponent_original;i--)
    {
        right_shift_fixed_point_float(fixed_point_float);
    }

    return fixed_point_float;
}

void print_fixed_point_float(fixed_point_float_representation *fixed_point_float)
{
    float result = convert_to_normal_float(fixed_point_float);

    //printf("%f\n", result);
    print_float(result);
}

float impl_custom_power_of_negative_one(float base)
{
    //fixed_point_float_representation *fixed_point_float_base = convert_to_fixed_point(base);

    return 1.0f/base;
}

fixed_point_float_representation *impl_custom_power_of_two_2(fixed_point_float_representation *fixed_point_float_base)
{
    fixed_point_float_representation *result = fixed_point_float_times(fixed_point_float_base, fixed_point_float_base);

    return result;
}

fixed_point_float_representation *impl_custom_sqrt_above_one(fixed_point_float_representation *fixed_point_float_target)
{
    float base = convert_to_normal_float(fixed_point_float_target);
    fixed_point_float_representation *top_ceiling = convert_to_fixed_point(2.0f);
    fixed_point_float_representation *low_ceiling = convert_to_fixed_point(1.0f);

    fixed_point_float_representation *current_result = fixed_point_float_times(top_ceiling, top_ceiling);
    while(convert_to_normal_float(current_result) < base)
    {
        free(current_result);
        free(top_ceiling);

        left_shift_fixed_point_float(low_ceiling);
        top_ceiling = left_shift_fixed_point_float_copy(low_ceiling, 1);
        current_result = fixed_point_float_times(top_ceiling, top_ceiling);
    }

    for(int i = 0;i<100;i++)
    {        
        //if(convert_to_normal_float(low_ceiling) == convert_to_normal_float(top_ceiling))
        //{
        //    float solution = convert_to_normal_float(low_ceiling);
            
        //    free(two);
        //    free(current_result);
        //    free(low_ceiling);
        //    free(top_ceiling);
        //    free(fixed_point_float_target);

        //    return solution;
        //}
        
        fixed_point_float_representation *middle = copy_fixed_point_float(top_ceiling);
        fixed_point_float_minus(middle, low_ceiling);
        
        right_shift_fixed_point_float(middle);
        fixed_point_float_plus(middle, low_ceiling);

        fixed_point_float_representation *squared_middle = fixed_point_float_times(middle, middle);
        float squared_float = convert_to_normal_float(squared_middle);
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

fixed_point_float_representation *impl_custom_sqrt_below_one(fixed_point_float_representation *fixed_point_float_target)
{
    float base = convert_to_normal_float(fixed_point_float_target);

    fixed_point_float_representation *top_ceiling = convert_to_fixed_point(1.0f);
    fixed_point_float_representation *low_ceiling = convert_to_fixed_point(0.5f);

    fixed_point_float_representation *current_result = fixed_point_float_times(low_ceiling, low_ceiling);
    while(convert_to_normal_float(current_result) > base)
    {
        free(current_result);
        free(low_ceiling);

        right_shift_fixed_point_float(top_ceiling);
        low_ceiling = right_shift_fixed_point_float_copy(top_ceiling, 1);
        current_result = fixed_point_float_times(low_ceiling, low_ceiling);
    }

    for(int i = 0;i<100;i++)
    {        
        //if(convert_to_normal_float(low_ceiling) == convert_to_normal_float(top_ceiling))
        //{
        //    float solution = convert_to_normal_float(low_ceiling);
            
        //    free(two);
        //    free(current_result);
        //    free(low_ceiling);
        //    free(top_ceiling);
        //    free(fixed_point_float_target);

        //    return solution;
        //}
        
        fixed_point_float_representation *middle = copy_fixed_point_float(top_ceiling);
        fixed_point_float_minus(middle, low_ceiling);
        
        right_shift_fixed_point_float(middle);
        fixed_point_float_plus(middle, low_ceiling);

        fixed_point_float_representation *squared_middle = fixed_point_float_times(middle, middle);
        float squared_float = convert_to_normal_float(squared_middle);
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

fixed_point_float_representation *impl_custom_power_of_one_half(fixed_point_float_representation *base)
{
    if(convert_to_normal_float(base) >= 1.0f)
        return impl_custom_sqrt_above_one(base);
    else
        return impl_custom_sqrt_below_one(base);    
}

fixed_point_float_representation *impl_custom_multiple_power_of_two(fixed_point_float_representation *base, int times)
{
    if(times == 0)
        return convert_to_fixed_point(1.0f);
    
    fixed_point_float_representation *current = copy_fixed_point_float(base);
    for(int i = 1;i<times;i++)
    {
        //print_fixed_point_float(current);
        fixed_point_float_representation *temp = impl_custom_power_of_two_2(current);
        free(current);
        current = temp;
    }
    for(int i = 0;i>times;i--)
    {
        fixed_point_float_representation *temp = impl_custom_power_of_one_half(current);
        free(current);
        current = temp;
    }
    return current;
}

float impl_custom_2(float base, float exponent)
{
    fixed_point_float_representation *fixed_point_float_base = convert_to_fixed_point(base);
    fixed_point_float_representation *fixed_point_float_exponent = convert_to_fixed_point(exponent);

    fixed_point_float_representation *result = convert_to_fixed_point(1.0f);

    for(int i = 0;i<=32;i++)
    {
        if(((fixed_point_float_exponent->middle_bits >> (32 - i)) & 1) == 1)
        {
            //printf("%d\n", i);
            fixed_point_float_representation *temp = impl_custom_multiple_power_of_two(fixed_point_float_base, -i);
            //print_fixed_point_float(temp);
            fixed_point_float_representation *temp2 = fixed_point_float_times(result, temp);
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
            fixed_point_float_representation *temp = impl_custom_multiple_power_of_two(fixed_point_float_base, i);
            //print_fixed_point_float(temp);
            fixed_point_float_representation *temp2 = fixed_point_float_times(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->high_bits >> i) & 1) == 1)
        {
            //printf("%d\n", i);
            fixed_point_float_representation *temp = impl_custom_multiple_power_of_two(fixed_point_float_base, i + 32);
            //print_fixed_point_float(temp);
            fixed_point_float_representation *temp2 = fixed_point_float_times(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }
    for(int i = 0;i<64;i++)
    {
        if(((fixed_point_float_exponent->very_high_bits >> i) & 1) == 1)
        {
            //printf("%d\n", i);
            fixed_point_float_representation *temp = impl_custom_multiple_power_of_two(fixed_point_float_base, i + 96);
            //print_fixed_point_float(temp);
            fixed_point_float_representation *temp2 = fixed_point_float_times(result, temp);
            free(result);
            free(temp);
            result = temp2;
        }
    }

    return convert_to_normal_float(result);
}

// base Range: [0 ; 1]
// exp Range: [-inf ; inf]
float impl_c(float base, float exponent)
{
    return powf(base, exponent);
}

float power_FI(float base, int exponent)
{
    if(exponent == 1)
        return base;

    if(exponent == 0)
        return 1.0f;
        
            
}

// https://standards.iso.org/ittf/PubliclyAvailableStandards/c024427_ISO_IEC_10967-2_2001(E).zip
float impl_custom(float base, float exponent)
{
    if(base < 0)
    {
        printf("Base Smaller than 0!!!\n");
        return 0.0f;
    }
    
    if(base == 1.0f)
        return 1.0f;

    if(exponent == 0.0f)
        return 1.0f;

    if(exponent == 1.0f)
        return base;


    unsigned int sign_1 = 0;
    int exponent_original_1 = 0;
    int fraction_original_1 = 0;

    deconstruct_float(base, &sign_1, &exponent_original_1, &fraction_original_1);
    exponent_original_1 -= 127;

    unsigned int sign_2 = 0;
    int exponent_original_2 = 0;
    int fraction_original_2 = 0;

    deconstruct_float(exponent, &sign_2, &exponent_original_2, &fraction_original_2);
    exponent_original_2 -= 127;

    int new_sign = sign_1 != sign_2;
    uint64_t exponent_1 = 2 * exponent_original_1 * exponent_original_2;
    uint64_t exponent_2 = (2 * exponent_original_1 * exponent_original_2 * fraction_original_2) >> 23;
    uint64_t new_exponent = exponent_1 + exponent_2;

    return construct_float(new_sign, new_exponent + 127, fraction_original_1);
}

// 
float impl_custom_power_of_two(float base)
{
    if(base == 0.0f)
        return 0.0f;
    
    unsigned int sign = 0;
    int exponent_old = 0;
    int fraction_old = 0;

    deconstruct_float(base, &sign, &exponent_old, &fraction_old);
    exponent_old -= 127;

    int exponent = exponent_old << 1;
    int fraction = fraction_old;

    uint64_t fraction_temp = fraction;
    uint64_t fraction_1 = fraction_temp << 1;
    uint64_t fraction_2 = (fraction_temp * fraction_temp) >> 23;
    uint64_t fraction_long = fraction_1 + fraction_2;

    uint64_t need_up_rounding = (fraction_temp * fraction_temp) % 8388608;
    if(need_up_rounding >= 4194304)
    {
        fraction_long++;
    }

    while((fraction_long & 0b11111111100000000000000000000000U) != 0)
    {        
        uint64_t bit_shifted_is_1 = fraction_long & 0b00000001000000000000000000000000U;
        //uint64_t save_last_bit = fraction_long & 0b00000000100000000000000000000000U;
        uint64_t fraction_loop_temp = fraction_long >> 1;
        if(fraction_long % 2 == 1)
            fraction_loop_temp++;
        fraction_loop_temp = fraction_loop_temp & 0b11111111001111111111111111111111U;
        fraction_loop_temp = (fraction_loop_temp | (bit_shifted_is_1 >> 2));
        fraction_long = fraction_loop_temp;
        exponent++;
    }

    return construct_float(sign, exponent + 127, fraction_long);
}

void test()
{
    printf("Start Test!\n");
    
    double max_error = 0;

    for(float f = 0.0f;f<=1000000.0f;f+=0.1f)
    {
        float custom = impl_custom_power_of_two(f);
        float right = impl_c(f, 2.0f);

        if(custom != right)
        {
            //printf("Mismatch for Float %f: Expected %f but got %f\n", f, right, custom);
            double error = custom - right;
            double procental = error / (double)right;
            if(procental > max_error)
                max_error = procental;

            //print_float(f);
            //print_float(right);
            //print_float(custom);
            
            //return;
        }
    }
    printf("Finished Test! Max Error: %.20f%%\n", max_error * 100);
}

int main(int argc, char const *argv[])
{
    //print_float(829.244568f);
    //print_float(687646.562500f);
    //print_float(24.999977f);
    //print_float(24.999975f);
    //print_float(50.0f);
    //print_float(2500.0f);
    //float f = construct_float(0, 123, 5033165);
    //print_float(f);
    //print_float(impl_c(f, 2.0f));
    //print_float(construct_float(1, 2, 0));
    //print_float(impl_custom_power_of_two(f));
    //print_float(impl_custom_power_of_two(50.0f));

    //test();

    //print_float(4.0f);
    //print_float(3.0f);
    //print_float(impl_custom(4.0f, 3.0f));

    //impl_custom_2(10.0f, 2.0f);

    fixed_point_float_representation *one = convert_to_fixed_point(3.0f);
    fixed_point_float_representation *two = convert_to_fixed_point(2.0f);
    fixed_point_float_representation *result = fixed_point_float_times(one, two);
    //print_fixed_point_float(result);
    //impl_custom_power_of_one_half(2.0f);
    //print_fixed_point_float(impl_custom_power_of_one_half(convert_to_fixed_point(0.5f)));
    print_float(impl_custom_2(2.0f, 0.5f));

    return 0;
}
