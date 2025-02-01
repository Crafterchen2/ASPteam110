inputfile = ../examples/mandrill.ppm
gamma = 1.0
opt = O2
benchmarktimes = 20
benchmarkversion = 1
split = -----------------------------------------------------------------------------------------------------------------------------------------------------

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

benchmark: FORCE 
	./asp -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./asp -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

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
