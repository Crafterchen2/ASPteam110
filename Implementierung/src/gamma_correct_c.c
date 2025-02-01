#include "gamma_correct_c.h"
#include <math.h>

/* @brief this function takes in a PPM (RGB) to PGM (greyscale) and apply gamma correction
 * @param img source (PPM RGB)
 * @param width width of the source image (in pixel)
 * @param height height of the source image (in pixel)
 * @param a greyscale conversion coefficient
 * @param b greyscale conversion coefficient
 * @param c greyscale conversion coefficient
 * @param gamma factor for gamma correction
 * @param result the output buffer storing the pixel data in greyscale (size of input / 3)
 * */
void gamma_correct_V6(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result) {
    if(img == NULL) return;
    if(result == NULL) return;
    
    float divider = a + b + c;
    if(divider == 0) return;

    size_t num_pixel = width * height - 1;
    while(num_pixel > 0) {
        // get the current rgb values
        uint8_t R = img[(num_pixel * 3) + 0];
        uint8_t G = img[(num_pixel * 3) + 1];
        uint8_t B = img[(num_pixel * 3) + 2];

        // apply greyscale + gamma correction
        float new_value = (a * (float)R) + (b * (float)G) + (c * (float)B);
        new_value /= divider;
        new_value = powf(new_value / 255, gamma) * 255;

        result[num_pixel] = (uint8_t)new_value;

        num_pixel--;
    }
}