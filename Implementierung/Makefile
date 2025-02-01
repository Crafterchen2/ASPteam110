inputfile = ../examples/mandrill.ppm
gamma = 1.0
opt = O2
benchmarktimes = 20
benchmark_0: benchmarkversion = 0
benchmark_1: benchmarkversion = 1
benchmark_2: benchmarkversion = 2
benchmark_3: benchmarkversion = 3
benchmark_4: benchmarkversion = 4
benchmark_5: benchmarkversion = 5
benchmark_6: benchmarkversion = 6
split = -----------------------------------------------------------------------------------------------------------------------------------------------------
CC := gcc
Out := asp.out 
OUT_ARGS := -g
LINKER_ARGS := -lm
C_ARGS := -g -O2 -std=c17 -march=core2 -msse4 -msse4.1 -msse4.2
INCLUDES := asm inc
ASM_ARGS := -g -O2
buildDIR := build

# auto generated variables
SOURCES_ASM := $(shell find . -name '*.S')
SOURCES_C := $(shell find . -name '*.c')
OBJECTS_ASM = $(patsubst ./%.S, $(buildDIR)/%_S.o, $(SOURCES_ASM))
OBJECTS_C = $(patsubst ./%.c, $(buildDIR)/%_C.o, $(SOURCES_C))
OBJECTS = $(OBJECTS_ASM) $(OBJECTS_C)
INC = $(patsubst %, -I"%", $(INCLUDES))

# compile the programm
$(Out): $(OBJECTS)
	$(CC) $(OUT_ARGS) $(INC) -o $(Out) $^ $(LINKER_ARGS)


all: $(Out)

# this just prints some info for debugging the makefile
t:
	@echo "ASM"
	@echo $(SOURCES_ASM)
	@echo "C"
	@echo $(SOURCES_C)
	@echo "OBJ"
	@echo $(OBJECTS)

# compiling files to objects (asm)
$(buildDIR)/%_S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(ASM_ARGS) $(INC) -c $< -o $@

# compiling files to objects (c)
$(buildDIR)/%_C.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(C_ARGS) $(INC) -c $< -o $@

.PHONY: clean
clean:
	rm -f -r $(buildDIR)
	rm -f $(Out)



#build: FORCE	
#	gcc -$(opt) -g -std=c17 -c *.S -o ./build/*.o
#	gcc -$(opt) -g -std=c17 -c *.c -o ./build/*.o
#	gcc -$(opt) -g -std=c17 -o asp *.o
build: $(Out)

run: FORCE
	./$(Out) -o ../test-out.pgm --gamma $(gamma) $(inputfile)
# for sRGB color space
	./$(Out) -o ../test-out-1.pgm --coeffs 0.2126,0.7152,0.0722 --gamma $(gamma) $(inputfile)
# for PAL color encoding	
	./$(Out) -o ../test-out-2.pgm --coeffs 0.299,0.587,0.114 --gamma $(gamma) $(inputfile)
# for HDTV
	./$(Out) -o ../test-out-3.pgm --coeffs 0.2126,0.7152,0.0722 --gamma $(gamma) $(inputfile)
# for HDR	
	./$(Out) -o ../test-out-4.pgm --coeffs 0.2627,0.6780,0.0593 --gamma $(gamma) $(inputfile)

benchmark_all: FORCE benchmark_0 benchmark_1 benchmark_2 benchmark_3 benchmark_4 benchmark_5 benchmark_6

benchmark_0:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_1:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_2:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_3:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_4:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_5:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

benchmark_6:
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> ../benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> ../benchmark-V$(benchmarkversion).txt	

#frame: FORCE
#	gcc -std=c17 -g -Wall -O0 -c asm.S -o asm.o
#	gcc -std=c17 -g -Wall -O0 -c frame.c -o frame.o
#	gcc -g -Wall -o frame asm.o frame.o

#test: frame
#	./frame test.ppm -o test_out.ppm

#frame-arm-cross:
#	x86_64-linux-gnu-gcc -std=c17 -g -Wall -O0 -c asm.S -o asm.o
#	x86_64-linux-gnu-gcc -std=c17 -g -Wall -O0 -c frame.c -o frame.o
#	x86_64-linux-gnu-gcc -g -Wall -o frame asm.o frame.o

#only-frame:
#	gcc -g -Wall -O0 -o frame frame.c

#FORCE: ;

#sebastian:
#	gcc -O0 -g -std=c17 -o exponential_function exponential_function.c exponential_function_v2.c exponential_function_v3.c basic_shifts.S copy.S advanced_shifts.S basic_math.S advanced_math.S comparison.S float_utils.S converter.S exponential_function.S

#sebastian_run: sebastian
#	./exponential_function
