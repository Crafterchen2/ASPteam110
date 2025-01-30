

all: FORCE build run

build: FORCE
	/usr/bin/gcc-11 -O0 -g -std=c17 -c *.S
	/usr/bin/gcc-11 -O0 -g -std=c17 -c *.c
	/usr/bin/gcc-11 -O0 -g -std=c17 -o asp *.o

run: FORCE
	./asp -o ../test-out.pgm --coeffs 0.5,0.5,0.5 --gamma 0.0 ../examples/fletching_table_side.ppm	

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
