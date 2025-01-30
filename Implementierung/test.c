#include "stdint.h"
#include "stdio.h"
#include <malloc.h>

extern void gamma_correct(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result);
extern float myPow(float a, float b);

int main_other_old() {
    printf("Starting the Program...\n");
    // prepare arguments
        // create a test "image" (using img from https://en.wikipedia.org/wiki/Netpbm)
    uint8_t img[] = {
        255,   0,   0, // red
          0, 255,   0, // green
          0,   0, 255, // blue
        255, 255,   0, // yellow
        255, 255, 255, // white
          0,   0,   0  // black
    };

    size_t width = 3;
    size_t height = 2;
    float a = 4.0f;
    float b = 5.0f;
    float c = 6.0f;
    float gamma = 7.0f;
        // create a return buffer
    uint8_t* result = (uint8_t*)calloc(3*6, sizeof(uint8_t));
    if(result == NULL) {
        printf("Unable to allocate result!!!!!!\n");
        return -1;
    }

    printf("Calling ASM...\n");
    // call the function
    gamma_correct(img, width, height, a, b, c, gamma, result);


    // test pow
    a = 2.0f;
    b = 5.0f;
    c = myPow(a, b); 


    printf("Ending the Program...\n");
    return 0;
}
