inputfile = ../examples/export_8.ppm
gamma = 1.0
opt = O2

all: FORCE build run

build: FORCE
	gcc -$(opt) -g -std=c17 -c *.S
	gcc -$(opt) -g -std=c17 -c *.c
	gcc -$(opt) -g -std=c17 -o asp *.o

run: FORCE
	./asp -o ../test-out.pgm --gamma $(gamma) $(inputfile)
# for sRGB color space
	./asp -o ../test-out-1.pgm --coeffs 0.2126,0.7152,0.0722 --gamma $(gamma) $(inputfile)
# for PAL color encoding	
	./asp -o ../test-out-2.pgm --coeffs 0.299,0.587,0.114 --gamma $(gamma) $(inputfile)
# for HDTV
	./asp -o ../test-out-3.pgm --coeffs 0.2126,0.7152,0.0722 --gamma $(gamma) $(inputfile)
# for HDR	
	./asp -o ../test-out-4.pgm --coeffs 0.2627,0.6780,0.0593 --gamma $(gamma) $(inputfile)

frame: FORCE
	gcc -std=c17 -g -Wall -O0 -c asm.S -o asm.o
	gcc -std=c17 -g -Wall -O0 -c frame.c -o frame.o
	gcc -g -Wall -o frame asm.o frame.o

test: frame
	./frame test.ppm -o test_out.ppm

frame-arm-cross:
	x86_64-linux-gnu-gcc -std=c17 -g -Wall -O0 -c asm.S -o asm.o
	x86_64-linux-gnu-gcc -std=c17 -g -Wall -O0 -c frame.c -o frame.o
	x86_64-linux-gnu-gcc -g -Wall -o frame asm.o frame.o

only-frame:
	gcc -g -Wall -O0 -o frame frame.c

FORCE: ;

sebastian:
	gcc -O0 -g -std=c17 -o exponential_function exponential_function.c exponential_function_v2.c exponential_function_v3.c basic_shifts.S copy.S advanced_shifts.S basic_math.S advanced_math.S comparison.S float_utils.S converter.S exponential_function.S

sebastian_run: sebastian
	./exponential_function
