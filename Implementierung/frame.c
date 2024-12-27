//
// Created by Benjamin Decker on 12/27/24.
//
#include <unistd.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include "frame.h"

#define PROG_PATH argv[0]

#define ARG_H "-h"
#define ARG_HELP "--help"
#define ARG_V "-V"
#define ARG_B "-B"
#define ARG_OUTFILE "-o"
#define ARG_COEFFS "--coeffs"
#define ARG_GAMMA "--gamma"

#define ERR_IN_FILE 2
#define ERR_OUT_FILE 3
#define ERR_REGEX 4

/**
 * The implementation to use.\n
 * 0 = Main implementation (default if omitted)\n
 * n = Run implementation nr n (-V n)
 */
unsigned int implNum = 0;

/**
 * If we should use benchmarking.\n
 * 0 = No benchmarking (default if omitted)\n
 * 1 = Benchmark once (when -B given)\n
 * n = Benchmark n times (when -Bn given with n >= 0)
 */
unsigned int benchmark = 0;

/**
 * The gamma value to use. Valid values are gamma >= 0 and +inf. NaN is invalid.\n
 * 0.0f = (default if omitted)\n
 * n = (when --gamma n)
 */
float gammaValue = 0.0f;

/**
 * The coefficients to use.\n
 * {a, b, c} = --coeffs a,b,c
 */
struct coeffs coeffs = {0.0f, 0.0f, 0.0f};

/**
 * The input file.
 * When the output file is not set, then we must not alter this file.
 */
FILE input;

/**
 * The output file.
 * When this is set, then we must write in this file and never to the input file.
 */
FILE output;

/**
 * Prints the help for this program.
 * @param progName The name of the program.
 * @param advanced If set to 0, hides advanced information and examples.
 */
void printHelp(char* progName, char advanced) {
    if (advanced) printf("Help Message\n------------\n");
    printf("Usage: %s [options] file\n", progName);
    printf("file | The image to be converted.\n");
    printf("Options:\n");
    printf("-h; --help           | Displays help and examples.\n");
    printf("-o <file>            | The output file location. When this is given, the input file will not be altered.\n");
    printf("-V <number>          | Chooses which implementation should be used where <number> is 0 or a positive integer. Default is 0.\n");
    printf("-B[<number>]         | Enables benchmarking mode. <number> defines the amount of repetitions and can be omitted, defaulting to 1.\n");
    printf("--coeffs <a>,<b>,<c> | Overrides the default coefficients for the conversion. <a>, <b> and <c> are all floating point numbers.\n");
    printf("--gamma <float>      | Overrides the default gamma value for the conversion. <float> must be 0, a positive number or infinity.\n");
}

void prepImpl(const unsigned int n) {
    printf("Selecting implementation #%d\n", n);
    implNum = n;
}

void prepBenchmark(const unsigned int n) {
    printf("Benchmark %d times\n", n);
    benchmark = n;
}

void prepOutFile(char* path) {
    printf("Selecting output file at \"%s\"", path);
}

void prepGamma(float g) {
    printf("Selecting gamma %d", g);
    gammaValue = g;
}

void prepCoef(float a, float b, float c) {
    printf("Selecting coefficients a = %d, b = %d and c = %d", a, b, c);
}

int start(char* path) {
    printf("Selecting input file at \"%s\"", path);
}

/**
 * The main function.
 * @param argc Argument count.
 * @param argv The arguments. The first entry is always our program path.
 * @return An exit code.\n
 * 0 = No error.\n
 * 1 = Unknown error.\n
 * 2 = Invalid input file.\n
 * 3 = Invalid output file.\n
 * 4 = regex error.
 */
int main(const int argc, char* argv[]) {
    //Origin of this is the example from man page getopt_long(3)
    while (1) {
        int option_index = 0;
        static struct option long_options[] = {
            {"coeffs",     required_argument, 0,  'c' },
            {"gamma",  required_argument,       0,  'g' },
            {"help",  no_argument, 0,  'h' },
            {0,         0,                 0,  0 }
        };

        int c = getopt_long(argc, argv, "hc:g:V:o:B::", long_options, &option_index);
        if (c == -1)
            break;

        switch (c) {
            case 0:
                printf("option %s", long_options[option_index].name);
            if (optarg)
                printf(" with arg %s", optarg);
            printf("\n");
            break;

            case 'c':
                prepCoef(optarg, optarg, optarg);
            break;

            case 'g':
                prepGamma(optarg);
            break;

            case 'o':
                prepOutFile(optarg);
            break;

            case 'V':
                prepImpl(optarg);
            break;

            case 'B':
                prepBenchmark(optarg);
            break;

            case 'h':
            case '?':
                printHelp("frame", 1);
            break;

            default:
                printf("?? getopt returned character code 0%o ??\n", c);
        }
    }

    if (optind < argc) {
        return start(argv[optind]);
    }



    exit(EXIT_FAILURE);
}