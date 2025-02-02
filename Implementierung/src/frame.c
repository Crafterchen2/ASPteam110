#include "frame.h"
#include <alloca.h>
#include <ctype.h>
#include <errno.h>
#include <getopt.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

/**
 * Initial naive implementation of the exponent calculation algorithm in ASM.
 * This is mostly a port of the impl_custom_2() implementation. Some notable
 * differences are the function signatures, because malloc does not exist in
 * ASM.
 * @param base The base (a) of the whole operation (a^b).
 * @param exponent The exponent (b) of the whole operation (a^b).
 * @see impl_custom_2() in exponential_function.c for further documentation.
 * */
extern float asm_impl_custom_2_V1(float base, float exponent);

/**
 * Improves the multiplication function used by asm_impl_custom_2() by comparing
 * all relevant bits against 0. If all compared bits are 0, it skips the loop
 * and saves a lot of unneeded steps.
 * @param base The base (a) of the whole operation (a^b).
 * @param exponent The exponent (b) of the whole operation (a^b).
 * @see asm_fixed_point_float_mul_V1() in asm_V1/basic_math_V1.S.
 * @see impl_custom_2() in exponential_function.c.
 * @see asm_impl_custom_2() in asm_exponential_function.S.
 * */
extern float asm_impl_custom_2(float base, float exponent);

/**
 * Initial naive implementation of the exponent calculation algorithm in C.
 * The exponent's sign is ignored and always intepreted as positive.
 * @param base The base (a) of the whole operation (a^b).
 * @param exponent The exponent (b) of the whole operation (a^b).
 * */
extern float impl_custom_2(float base, float exponent);

/**
 * Reduced malloc usage by adopting the signature of asm_impl_custom_2().
 * This change reduced the performance, even though the goal was performance
 * improvement.
 * @param base The base (a) of the whole operation (a^b).
 * @param exponent The exponent (b) of the whole operation (a^b).
 * @see asm_impl_custom_2() in asm_exponential_function.S.
 * */
extern float impl_custom_2_V1(float base, float exponent);

/**
 * Cuts the high 128 bits of the internal fixed point representation, as they
 * are not needed here. This reduces the amount of instructions.
 * @param base The base (a) of the whole operation (a^b).
 * @param exponent The exponent (b) of the whole operation (a^b).
 * */
extern float impl_custom_2_V2(float base, float exponent);

extern void gamma_correct(const uint8_t *img, size_t width, size_t height,
                          float a, float b, float c, float gamma,
                          uint8_t *result);

/**
 * The main implementation. Generates a grayscale .pgm image from the given
 * color image while using the given coefficients and gamma values as filter.
 * Features:
 * - Uses Assembler code
 * - Result caching
 * - improved power function
 * - reduced push/pops
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V1(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses Assembler code
 * - improved power function
 * - reduced push/pops
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V2(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses Assembler code
 * - improved power function
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V3(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses Assembler code
 * - Result caching
 * - reduced push/pops
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V4(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses Assembler code
 * - reduced push/pops
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V5(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses Assembler code
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 */
extern void gamma_correct_V6(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * Generates a grayscale .pgm image from the given color image while using the
 * given coefficients and gamma values as filter. Features:
 * - Uses only C code
 * @param img A pointer to the input image raster, where every entry contains
 * three bytes, red, green and blue, in that order. There needs to be space for
 * width * height * 3 bytes.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param a This coefficient controles the influence of red colors on the
 * generated image.
 * @param b This coefficient controles the influence of green colors on the
 * generated image.
 * @param c This coefficient controles the influence of blue colors on the
 * generated image.
 * @param gamma How bright / dark the generated image should be. larger numbers
 * cause a darker image.
 * @param result A pointer to the output raster, where every entry is one byte,
 * representing the grayscale. There needs to be space for width * height bytes.
 * */
extern void gamma_correct_V7(const uint8_t *img, size_t width, size_t height,
                             float a, float b, float c, float gamma,
                             uint8_t *result);

/**
 * The signature of all gamma_correct functions. Used for callback.
 * */
typedef void (*gamma_correct_signature)(const uint8_t *, size_t, size_t, float,
                                        float, float, float, uint8_t *);

// Specific numbers where useful during development; using EXIT_FAILURE for
// production.
#define ERR_IN_FILE EXIT_FAILURE         // 2
#define ERR_OUT_FILE EXIT_FAILURE        // 3
#define ERR_ARG_INVALID EXIT_FAILURE     // 4
#define ERR_TOO_MANY_PIXELS EXIT_FAILURE // 5

/**
 * The implementation to use.
 * 0 = Main implementation (default if omitted)
 * n = Run implementation #n if available (-V n)
 * */
unsigned int impl_num = 0;

/**
 * The exponential function to use. If this is greater than 0, than no images
 * are converted and only the power function gets benchmarked. 0 = Main
 * implementation (default if omitted) n = Run implementation #n if available
 * (--expo n)
 * */
unsigned int expo_num = 0;

/**
 * If we should use benchmarking.
 * 0 = No benchmarking (default if omitted)
 * 1 = Benchmark once (when -B given)
 * n = Benchmark n times (when -Bn given with n >= 0)
 * */
unsigned int benchmark = 0;

/**
 * The gamma value to use. Valid values are gamma >= 0. +INF and NaN are
 * invalid.
 * 1.0f = (default if omitted)
 * n = (when --gamma n)
 * */
float gamma_value = 1.0f;

/**
 * The coefficients to use.
 * {a, b, c} = --coeffs a,b,c
 * Default Values are sRGB coeffs
 * */
struct coeffs coeffs = {0.2126f, 0.7152f, 0.0722f};

/**
 * The input file. This always needs to be a readable file and if no output is
 * specified, this also needs to be writable file.
 * */
FILE *input;

/**
 * The output file. This always needs to be writable file. If this is not set,
 * then the file pointed to by input will be reopened in mode "wb", overwriting
 * it.
 * */
FILE *output;

/**
 * Prints the help for this program.
 * @param advanced If set to 0, hides advanced information and examples.
 * */
void print_help(const char advanced) {
  if (advanced)
    printf("Help Message\n------------\n");
  fprintf((advanced) ? stdout : stderr, "Usage: [options] file\n");
  if (!advanced)
    return;

  printf("file | The image to be converted.\n");
  printf("Options:\n");
  printf("-h; --help           | Displays help and examples.\n");
  printf("-o <file>            | The output file location. When this is given, "
         "the input file will not be altered.\n");
  printf("-V <number>          | Chooses which implementation should be used "
         "where <number> is 0 or a positive integer smaller than 8. Default is "
         "0.\n");
  printf("-B[<number>]         | Enables benchmarking mode. <number> defines "
         "the amount of repetitions and can be omitted, defaulting to 1.\n");
  printf("--coeffs <a>,<b>,<c> | Overrides the default coefficients for the "
         "conversion. <a>, <b> and <c> are all floating point numbers.\n");
  printf("--gamma <float>      | Overrides the default gamma value for the "
         "conversion. <float> must be 0 or a positive number.\n");
  printf("--expo <float>       | Chooses which exponential function should be "
         "benchmarked where <number> is 1 or a positive integer smaller than "
         "7. Default is 0. Only used if not 0.\n");
}

/**
 * Checks if the given string is a non-negative whole number.
 * @param str The string to be checked.
 * @return 0 if the check completes successfully and str is, indeed, a
 * non-negative whole number. ERR_ARG_INVALID if the check fails.
 * */
int check_for_u_int(char *str) {
  if (str == NULL)
    return ERR_ARG_INVALID;

  for (char *c = str; *c; c++) {
    if (isdigit(*c))
      continue;

    return ERR_ARG_INVALID;
  }

  return 0;
}

/**
 * Sets impl_num to the desired value if the given string is valid.
 * @param str The new value as a string.
 * @return 0 on success.
 * ERR_ARG_INVALID if str is not a valid value.
 * */
int prep_impl(char *str) {
  if (check_for_u_int(str))
    return ERR_ARG_INVALID;

  impl_num = strtoul(str, 0L, 10);
  if (impl_num < 0 || impl_num > 7)
    return ERR_ARG_INVALID;

  printf("Selecting implementation #%d\n", impl_num);
  return 0;
}

/**
 * Sets impl_num to the desired value if the given string is valid.
 * @param str The new value as a string.
 * @return 0 on success.
 * ERR_ARG_INVALID if str is not a valid value.
 * */

int prep_expo(char *str) {
  if (check_for_u_int(str))
    return ERR_ARG_INVALID;

  expo_num = strtoul(str, 0L, 10);
  if (expo_num < 0 || expo_num > 6)
    return ERR_ARG_INVALID;

  printf("Selecting exponential function #%d\n", expo_num);
  return 0;
}

/**
 * Sets benchmark to the desired value if the given string is valid.
 * @param str The new value as a string.
 * @return 0 on success.
 * ERR_ARG_INVALID if str is not a valid value.
 * */
int prep_benchmark(char *str) {
  if (str == NULL) {
    benchmark = 1;
    printf("Benchmark once\n");
    return 0;
  }
  if (check_for_u_int(str))
    return ERR_ARG_INVALID;

  benchmark = strtoul(str, 0L, 10);
  printf("Benchmark %d times\n", benchmark);
  return 0;
}

/**
 * Sets the output file to the desired value if the given value is valid.
 * @param path The path to the output file as a string.
 * @return 0 on success.
 * ERR_ARG_INVALID if path is not an actual path pointing to a file.
 * ERR_OUT_FILE if the path is valid but the selected file can't be used
 * (example: the file is read-only.)
 * */
int prep_out_file(char *path) {
  output = fopen(path, "wb");
  if (output == NULL)
    return ERR_ARG_INVALID;

  printf("Selecting output file at \"%s\"\n", path);
  return 0;
}

/**
 * Sets the gamma value to the desired value if the given value is valid.
 * @param str The new value as a string.
 * @return 0 on success.
 * ERR_ARG_INVALID if str is not a valid value.
 * */
int prep_gamma(char *str) {
  if (str == NULL)
    return ERR_ARG_INVALID;

  float f;
  if (sscanf(str, "%f", &f) != 1)
    return ERR_ARG_INVALID;

  if (isnan(f) || isinf(f) || f < 0)
    return ERR_ARG_INVALID;

  gamma_value = f;
  printf("Selecting gamma %f\n", gamma_value);
  return 0;
}

/**
 * Sets the coefficients to the desired values if the given values are all
 * valid.
 * @param str All three values as one string, formatted as "%f,%f,%f".
 * @return 0 on success.
 * ERR_ARG_INVALID if str is not a valid value.
 * */
int prep_coef(char *str) {
  float a_dummy, b_dummy, c_dummy;
  if (sscanf(str, "%f,%f,%f", &a_dummy, &b_dummy, &c_dummy) != 3)
    return ERR_ARG_INVALID;

  if (isnan(a_dummy) || isnan(b_dummy) || isnan(c_dummy))
    return ERR_ARG_INVALID;

  coeffs.a = a_dummy;
  coeffs.b = b_dummy;
  coeffs.c = c_dummy;
  printf("Selecting coeffs a = %f; b = %f; c = %f\n", coeffs.a, coeffs.b,
         coeffs.c);
  return 0;
}

/**
 * Checks that the latest call of fread completed as expected.
 * @param status The return value of the latest fread call.
 * */
void check_fread_status(size_t status) {
  if (feof(input) != 0 || ferror(input) != 0 ||
      status < sizeof(unsigned char)) {
    fprintf(stderr, "Unexpected error while reading! Please make sure the "
                    "input file adheres to the netpbm standard.\n");
    exit(ERR_IN_FILE);
  }
}

/**
 * Returns The next relevant byte from the input file and ignores comments.
 * @return The read byte.
 * */
unsigned char read_next_byte(unsigned char check_for_comments) {
  unsigned char *rv = alloca(sizeof(unsigned char));
  check_fread_status(fread(rv, sizeof(unsigned char), 1, input));
  if ((!check_for_comments) || (*rv != '#'))
    return *rv;

  do {
    check_fread_status(fread(rv, sizeof(unsigned char), 1, input));
  } while (*rv != '\n' && *rv != '\r');
  check_fread_status(fread(rv, sizeof(unsigned char), 1, input));
  return *rv;
}

/**
 * Reads The next number, encoded using ASCII.
 * @return The combined read number as size_t (unsigned long).
 * */
size_t read_ascii_number() {
  size_t *rv = alloca(sizeof(size_t));
  *rv = 0x0;
  unsigned char read = 0;
  do {
    read = read_next_byte(1);
    if (!isdigit(read))
      return *rv;

    *rv *= 10;
    *rv += read - '0';
  } while (1);
}

/**
 * Reads the data raster.
 * @param n The number of bytes to read.
 * @return A pointer to the read data array on success.
 * NULL if the memory could not be allocated. This can happen if the image is
 * too big.
 * */
uint8_t *read_raster(size_t n) {
  errno = 0;
  uint8_t *raster = malloc(n);
  if (errno == 12)
    return NULL;

  for (size_t i = 0; i < n; i++) {
    *raster = read_next_byte(0);
    raster++;
  }
  return raster - n;
}

/**
 * Converts a number into its ascii representation base 10.
 * @param n The number to be converted.
 * @param l The pointer to the number of characters in the returned string.
 * @return The ascii string representation of n.
 * */
char *to_ascii_number(size_t n, size_t *l) {
  char *rv =
      calloc(20, sizeof(unsigned char)); // The largest possile deciaml number
                                         // has only 20 characters.
  rv += 19; // We are writing to memory in reverse, decrementing the pointer.
  *rv = '0';
  rv++;
  do {
    rv--;
    *rv = (n % 10) + '0';
    n /= 10;
    (*l)++;
  } while (n > 0 && *l < 20);
  return rv;
}

/**
 * Writes the data to the output file.
 * @param width The width of the image to be written.
 * @param height The height of the image to be written.
 * @param raster The pointer to the raster data to be written.
 * */
void write_to_file(size_t width, size_t height, uint8_t *raster) {
  fwrite("P5\n", sizeof(unsigned char), 3, output);
  size_t l = 0;
  char *str = to_ascii_number(width, &l);
  fwrite(str, sizeof(unsigned char), l, output);
  free(str - (20 - l)); // Reset pointer offset
  l = 0;
  fwrite(" ", sizeof(unsigned char), 1, output);
  str = to_ascii_number(height, &l);
  fwrite(str, sizeof(unsigned char), l, output);
  free(str - (20 - l)); // Reset pointer offset
  fwrite("\n255\n", sizeof(unsigned char), 5, output);
  uint64_t pixels = width * height;
  fwrite(raster, pixels, 1, output);
}

/**
 * Benchmarks the given implementation if desired.
 * @param gc A pointer to the implementation to benchmark.
 * @param data The input data read from the input file.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param out the pointer to the output raster to be written.
 * */
void do_benchmark(gamma_correct_signature gc, uint8_t *data, size_t width,
                  size_t height, uint8_t *out) {
  if (!benchmark) {
    gc(data, width, height, coeffs.a, coeffs.b, coeffs.c, gamma_value, out);
    return;
  }
  // Now benchamrk is at least 1
  double final_time = 0.0;
  struct timespec start, end;
  if (benchmark == 1) {
    printf("Starting to benchmark once...");
  } else {
    printf("Starting to benchmark %d times...\n", benchmark);
  }
  int i = 1;
  do {
    timespec_get(&start, TIME_UTC);
    gc(data, width, height, coeffs.a, coeffs.b, coeffs.c, gamma_value, out);
    timespec_get(&end, TIME_UTC);
    final_time +=
        end.tv_sec - start.tv_sec + 1e-9 * (end.tv_nsec - start.tv_nsec);
    sleep(1); // Allow the registers and caches to rest
    i++;
  } while (--benchmark);
  double avg = final_time / (i - 1);
  printf("Benchmarking %d times took %.9f seconds, the average being %.9f "
         "seconds (%.0f nanoseconds).\n",
         i - 1, final_time, avg, avg * 1e+9);
}

/**
 * Calls the desired implementation benchmark ready.
 * @param data The input data read from the input file.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param out the pointer to the output raster to be written.
 * */
void call_function(uint8_t *data, size_t width, size_t height, uint8_t *out) {
  switch (impl_num) {
  case 0:
    do_benchmark(gamma_correct, data, width, height, out);
    break;
  case 1:
    do_benchmark(gamma_correct_V1, data, width, height, out);
    break;
  case 2:
    do_benchmark(gamma_correct_V2, data, width, height, out);
    break;
  case 3:
    do_benchmark(gamma_correct_V3, data, width, height, out);
    break;
  case 4:
    do_benchmark(gamma_correct_V4, data, width, height, out);
    break;
  case 5:
    do_benchmark(gamma_correct_V5, data, width, height, out);
    break;
  case 6:
    do_benchmark(gamma_correct_V6, data, width, height, out);
    break;
  case 7:
    do_benchmark(gamma_correct_V7, data, width, height, out);
    break;
  default:
    fprintf(stderr,
            "Unknown implementation. Please enter a number between 0 and 7. "
            "(was: %d)\n",
            impl_num);
    exit(ERR_ARG_INVALID);
  }
}

void benchmark_expo_function_once(float (*function)(float, float), float base,
                                  float exponent) {
  double final_time = 0.0;

  struct timespec start, end;
  int i = 0;
  do {
    timespec_get(&start, TIME_UTC);
    function(base, exponent);
    timespec_get(&end, TIME_UTC);
    final_time +=
        end.tv_sec - start.tv_sec + 1e-9 * (end.tv_nsec - start.tv_nsec);
    sleep(1); // Allow the registers and caches to rest
    i++;
  } while (i < benchmark);
  double avg = final_time / i;
  float real_result = powf(base, exponent);
  float custom_result = function(base, exponent);
  float div = fabs(real_result - custom_result);
  float percent_div = div / real_result;
  printf(
      "\n%.10f ^ %.10f: Benchmarking %d times took %.9f seconds, the average "
      "being %.9f seconds (%.0f nanoseconds). With Error of %.20f%%\n",
      base, exponent, i, final_time, avg, avg * 1e+9, percent_div);
}

void benchmark_expo_function(float (*function)(float, float), float base) {
  printf("Starting to benchmark %d times...\n", benchmark);
  float exponent = 0.5f;
  float to_add = 0.5f;
  for (int i = 0; i < 22; i++) {
    benchmark_expo_function_once(function, base, exponent);
    to_add *= 0.5f;
    exponent += to_add;
  }
}

/**
 * Starts the chosen implementation with all configured parameters.
 * @param path The path to the input file as a string. The file pointed to may
 * only be read-only, if a valid output file is set.
 * @return 0 on success and the image is now in greyscale.\n
 * ERR_ARG_INVALID if path is not an actual path pointing to a file.
 * ERR_IN_FILE if we can't read the file or (if the output file is not set)
 * can't write to the file. ERR_OUT_FILE if can't write to the designated output
 * file. ERR_TOO_MANY_PIXELS if the image is to big.
 * */
int start(char *path) {
  if (expo_num > 0) {
    switch (expo_num) {
    case 1: // ASM-Haupt
      benchmark_expo_function(asm_impl_custom_2, 255.0f);
      break;

    case 2: // ASM-Slow
      benchmark_expo_function(asm_impl_custom_2_V1, 255.0f);
      break;

    case 3: // C-Custom-Base
      benchmark_expo_function(impl_custom_2, 255.0f);
      break;

    case 4: // C-Custom-Less Malloc
      benchmark_expo_function(impl_custom_2_V1, 255.0f);
      break;

    case 5: // C-Custom-Less Capacity
      benchmark_expo_function(impl_custom_2_V2, 255.0f);
      break;

    case 6: // C-Normal
      benchmark_expo_function(powf, 255.0f);
      break;

    default:
      break;
    }

    return EXIT_SUCCESS;
  }

  input = fopen(path, "rb");
  if (input == NULL) {
    fprintf(stderr,
            "Invalid Input file: Needs to be a path to a readable file, but "
            "was: %s\n",
            path);
    return ERR_IN_FILE;
  }
  printf("Selecting input file at \"%s\"\n", path);
  size_t width, height, max;
  uint8_t *data;
  unsigned char first_magic =
      read_next_byte(1); // Read first char of magic number
  unsigned char second_magic =
      read_next_byte(1); // Read second char of magic number
  unsigned char third_magic =
      read_next_byte(1); // Read Whitespace after magic number
  // We can do this, since every valid magic number has exactly two chars
  // followed by a whitespace. this magic number is always "P6" for us.
  if (first_magic != 'P' || second_magic != '6' || !isspace(third_magic)) {
    fprintf(stderr,
            "Unsupported file format! P6 is the only supported format.\n");
    return ERR_IN_FILE;
  }
  width = read_ascii_number();
  height = read_ascii_number();
  max = read_ascii_number(); // Read the max value, which we ignore (always 255
                             // for us).
  // The next byte is already part of the raster
  if (max != 255) {
    fprintf(stderr, "Unsupported file format! 255 is the maximmum resolution "
                    "for colors.\n");
    return ERR_IN_FILE;
  }
  size_t malloc_size = width * height * 3;
  if (malloc_size < 1) {
    fprintf(stderr,
            "Invalid image size! The minimum resolution is 1px X 1px.\n");
    return ERR_IN_FILE;
  }
  if (malloc_size > PTRDIFF_MAX || !(malloc_size / (width * height) == 3 &&
                                     malloc_size / (width * 3) == height &&
                                     malloc_size / (height * 3) == width)) {
    fprintf(stderr, "The supplied image has too many pixels. Please choose a "
                    "smaller image.");
    return ERR_TOO_MANY_PIXELS;
  }
  data = read_raster(malloc_size);
  if (data == NULL) {
    fprintf(stderr, "Not enough memory to convert the image. Please choose a "
                    "smaller image.");
    return ERR_TOO_MANY_PIXELS;
  }
  fclose(input);
  uint8_t *out = malloc(malloc_size / 3);
  call_function(data, width, height, out);
  if (output == NULL)
    output = fopen(path, "wb");

  if (output == NULL) {
    fprintf(stderr,
            "Invalid Input file: Needs to be a path to a writable file, but "
            "was: %s\n. Try selecting a different file of choose a dedicated "
            "output file using \"-o path/to/file\".",
            path);
    return ERR_IN_FILE;
  }
  write_to_file(width, height, out);
  free(out);
  free(data);
  fclose(output);
  return EXIT_SUCCESS;
}

/**
 * The main function.
 * @param argc Argument count.
 * @param argv The arguments. The first entry is always our program path.
 * @return 0 on success.\n
 * EXIT_FAILURE if an unknown error occured.\n
 * ERR_OUT_FILE if an issue occured related to the output file.\n
 * ERR_IN_FILE if an issue occured related to the input file.
 * */
int main(const int argc, char *argv[]) {
  if (argc < 2) {
    print_help(0);
    exit(EXIT_FAILURE);
  }
  // Origin of this is the example from man page getopt_long(3)
  while (1) {
    int option_index = 0;
    static struct option long_options[] = {
        {"coeffs", required_argument, 0, 'c'},
        {"gamma", required_argument, 0, 'g'},
        {"expo", required_argument, 0, 'e'},
        {"help", no_argument, 0, 'h'}};

    int c =
        getopt_long(argc, argv, "hc:e:g:V:o:B::", long_options, &option_index);
    if (c == -1)
      break;

    int err;
    // using assignment as condition is intended here for exiting.
    switch (c) {
    case 'c':
      if ((err = prep_coef(optarg))) {
        fprintf(stderr,
                "Invalid coeffs arg: Needs to be <float>,<float>,<float>, but "
                "was: %s\n",
                optarg);
        exit(err);
      }
      break;

    case 'g':
      if ((err = prep_gamma(optarg))) {
        fprintf(
            stderr,
            "Invalid gamma arg: Needs to be a positive float, but was: %s\n",
            optarg);
        exit(err);
      }
      break;

    case 'o':
      if ((err = prep_out_file(optarg))) {
        fprintf(stderr,
                "Invalid Output file: Needs to be a path to a writable file, "
                "but was: %s\n",
                optarg);
        exit(err);
      }
      break;

    case 'e':
      if ((err = prep_expo(optarg))) {
        fprintf(stderr,
                "Unknown exponential function. Please enter a number between 1 "
                "and 6. (was: %s)\n",
                optarg);
        exit(err);
      }
      break;

    case 'V':
      if ((err = prep_impl(optarg))) {
        fprintf(stderr,
                "Unknown implementation. Please enter a number between 0 and "
                "7. (was: %s)\n",
                optarg);
        exit(err);
      }
      break;

    case 'B':
      if ((err = prep_benchmark(optarg))) {
        fprintf(stderr,
                "Invalid benchmark arg; Needs to be a positive whole number, "
                "but was: %s\n",
                optarg);
        exit(err);
      }
      break;

    case 'h': // intended fall-through here
    case '?':
      print_help(1);
      exit(EXIT_SUCCESS);
      break;

    default:
      fprintf(stderr,
              "?? unknown character code 0%o (maybe missing case "
              "implementation?) ??\n",
              c);
      exit(EXIT_FAILURE);
    }
  }

  if (optind < argc) {
    if (optind == argc - 1) {
      exit(start(argv[optind]));
    } else {
      print_help(0);
      exit(EXIT_FAILURE);
    }
  } else {
    print_help(0);
    exit(EXIT_FAILURE);
  }
}
