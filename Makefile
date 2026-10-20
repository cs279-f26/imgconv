CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

SRC = src/job.c src/run.c

all: imgconv

imgconv: src/main.c $(SRC) src/job.h src/run.h
	$(CC) $(CFLAGS) -o $@ src/main.c $(SRC) $(LDFLAGS)

# libFuzzer harness for the job-file parser: make fuzz CC=clang
fuzz: fuzz/fuzz_job.c src/job.c
	$(CC) -g -O1 -fsanitize=fuzzer,address -Isrc -o fuzz_job fuzz/fuzz_job.c src/job.c

test: imgconv
	sh tests/run.sh ./imgconv

clean:
	rm -f imgconv fuzz_job

.PHONY: all fuzz test clean
