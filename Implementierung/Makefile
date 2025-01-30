frame: FORCE
	gcc -std=c17 -g -Wall -O0 -c asm.S -o asm.o
	gcc -std=c17 -g -Wall -O0 -c frame.c -o frame.o
	gcc -g -Wall -o frame asm.o frame.o

run: frame
	./frame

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

sebastian_run:

sebastian:
	gcc -O3 -g -std=c17 -o exponential_function exponential_function.c exponential_function_v2.c exponential_function_v3.c basic_shifts.S copy.S advanced_shifts.S basic_math.S advanced_math.S comparison.S float_utils.S converter.S exponential_function.S

sebastian_run: sebastian
  ./exponential_function
