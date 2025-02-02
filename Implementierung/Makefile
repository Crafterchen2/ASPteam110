inputfile = ../Benchmark-Images/262144/262144-4.ppm
gamma = 1.0
opt = O2
benchmarkDir := ../benchmarks
benchmarktimes = 20
split = -----------------------------------------------------------------------------------------------------------------------------------------------------
CC := gcc
Out := asp.out 
OUT_ARGS := -g
LINKER_ARGS := -lm
C_ARGS := -g -O2 -std=c17 -march=core2 -msse4 -msse4.1 -msse4.2
INCLUDES := asm inc
ASM_ARGS := -g -O2
buildDIR := build

ASAN_OUT := asp_asan.out
UBSAN_OUT := asp_ubsan.out
LSAN_OUT := asp_lsan.out
# when switching betwen asan, ubsan, lsan or without them please make clean first

# auto generated variables
SOURCES_ASM := $(shell find . -name '*.S')
SOURCES_C := $(shell find . -name '*.c')
OBJECTS_ASM = $(patsubst ./%.S, $(buildDIR)/%_S.o, $(SOURCES_ASM))
OBJECTS_C = $(patsubst ./%.c, $(buildDIR)/%_C.o, $(SOURCES_C))
OBJECTS = $(OBJECTS_ASM) $(OBJECTS_C)
INC = $(patsubst %, -I"%", $(INCLUDES))

build: $(Out)
# compile the programm
$(Out): $(OBJECTS)
	$(CC) $(OUT_ARGS) $(INC) -o $(Out) $^ $(LINKER_ARGS)


all: $(Out)
	make cleanBuildDir
	make asan
	make cleanBuildDir
	make ubsan
	make cleanBuildDir
	make lsan

# compiling files to objects (asm)
$(buildDIR)/%_S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(ASM_ARGS) $(INC) -c $< -o $@

# compiling files to objects (c)
$(buildDIR)/%_C.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(C_ARGS) $(INC) -c $< -o $@

.PHONY: clean
clean: cleanBuildDir cleanOutput
cleanBuildDir:
	rm -f -r $(buildDIR)
cleanOutput:
	rm -f $(Out) $(ASAN_OUT) $(UBSAN_OUT) $(LSAN_OUT)

asan: Out := $(ASAN_OUT)
asan: OUT_ARGS := $(OUT_ARGS) -fsanitize=address
asan: ASM_ARGS := $(ASM_ARGS) -fsanitize=address
asan: C_ARGS := $(C_ARGS) -fsanitize=address
asan: FORCE $(Out)

ubsan: Out := $(UBSAN_OUT)
ubsan: OUT_ARGS := $(OUT_ARGS) -fsanitize=undefined
ubsan: ASM_ARGS := $(ASM_ARGS) -fsanitize=undefined
ubsan: C_ARGS := $(C_ARGS) -fsanitize=undefined
ubsan: FORCE $(Out)

lsan: Out := $(LSAN_OUT)
lsan: OUT_ARGS := $(OUT_ARGS) -fsanitize=leak
lsan: ASM_ARGS := $(ASM_ARGS) -fsanitize=leak
lsan: C_ARGS := $(C_ARGS) -fsanitize=leak
lsan: FORCE $(Out)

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

#
#	Benchmark
#

benchmark_asan: Out := $(ASAN_OUT)
benchmark_asan: benchmarkDir := $(benchmarkDir)/asan
benchmark_asan: benchmark_0

benchmark_lsan: Out := $(LSAN_OUT)
benchmark_lsan: benchmarkDir := $(benchmarkDir)/lsan
benchmark_lsan: benchmark_0

benchmark_ubsan: Out := $(UBSAN_OUT)
benchmark_ubsan: benchmarkDir := $(benchmarkDir)/ubsan
benchmark_ubsan: benchmark_0

benchmark_all: FORCE benchmark_0 benchmark_1 benchmark_2 benchmark_3 benchmark_4 benchmark_5 benchmark_6 benchmark_7
benchmark_0: benchmarkversion = 0
benchmark_0:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_1: benchmarkversion = 1
benchmark_1:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_2: benchmarkversion = 2
benchmark_2:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_3: benchmarkversion = 3
benchmark_3:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_4: benchmarkversion = 4
benchmark_4:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_5: benchmarkversion = 5
benchmark_5:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_6: benchmarkversion = 6
benchmark_6:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

benchmark_7: benchmarkversion = 7
benchmark_7:
	mkdir -p $(benchmarkDir)
	./$(Out) -B$(benchmarktimes) -V $(benchmarkversion) -o ../Benchmark-Images-Output/256-1.pgm --gamma $(gamma) ../Benchmark-Images/256/256-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-2.pgm --gamma $(gamma) ../Benchmark-Images/256/256-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-3.pgm --gamma $(gamma) ../Benchmark-Images/256/256-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/256-4.pgm --gamma $(gamma) ../Benchmark-Images/256/256-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-1.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-2.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-3.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/1024-4.pgm --gamma $(gamma) ../Benchmark-Images/1024/1024-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-1.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-2.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-3.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/4096-4.pgm --gamma $(gamma) ../Benchmark-Images/4096/4096-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-1.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-2.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-3.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/16384-4.pgm --gamma $(gamma) ../Benchmark-Images/16384/16384-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-1.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-2.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-3.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/65536-4.pgm --gamma $(gamma) ../Benchmark-Images/65536/65536-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-1.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-2.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-3.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/262144-4.pgm --gamma $(gamma) ../Benchmark-Images/262144/262144-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-1.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-2.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-3.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/2073600-4.pgm --gamma $(gamma) ../Benchmark-Images/2073600/2073600-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt

	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-1.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-1.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-2.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-2.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-3.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-3.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	./$(Out) -B$(benchmarktimes) -V$(benchmarkversion) -o ../Benchmark-Images-Output/8294400-4.pgm --gamma $(gamma) ../Benchmark-Images/8294400/8294400-4.ppm >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt
	echo "$(split)" >> $(benchmarkDir)/benchmark-V$(benchmarkversion).txt			








#
FORCE: