#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>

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

    print_float(2.0f);
    print_float(3.0f);
    print_float(impl_custom(4.0f, 4.0f));

    return 0;
}
