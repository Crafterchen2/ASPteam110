#include "gammaCorrectC.h"
#include <math.h>

void gamma_correct_V6(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result) {
    // convert to grey scale and PGM
    // calculate the divider
    float divider = a + b + c;
    if(divider == 0) return;

    // loop through all pixel
    size_t numPixel = width * height - 1;
    while(numPixel > 0) {
        // get the current rgb values
        // numPixel * 3 because 3 bytes per pixel (red, green, blue)
        uint8_t R = img[(numPixel * 3) + 0];
        uint8_t G = img[(numPixel * 3) + 1];
        uint8_t B = img[(numPixel * 3) + 2];

        // apply the formula
        float newValue = (a * (float)R) + (b * (float)G) + (c * (float)B);
        newValue /= divider;

        // apply gamma correction
        newValue = pow(newValue / 255, gamma) * 255;

        // store the pixel in the output
        result[numPixel] = (uint8_t)newValue;

        // increment the pixel counter
        numPixel--;
    }
}