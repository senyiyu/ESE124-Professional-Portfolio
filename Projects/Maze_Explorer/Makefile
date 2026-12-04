CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Werror -O2
override CPPFLAGS += -Iinclude
SRC = src/maze.c src/queue.c src/stack.c src/search.c src/term.c src/game.c part_b/generator.c part_b/gen_main.c
HDR = $(wildcard include/*.h) part_b/generator.h

.PHONY: all test grade asan clean gcc clang

all: maze

maze: $(SRC) $(HDR) src/main.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmain=original_main -c src/main.c -o part_b/original_main.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SRC) part_b/original_main.o

tests/test_queue: tests/test_queue.c src/queue.c $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ tests/test_queue.c src/queue.c

tests/test_stack: tests/test_stack.c src/stack.c $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ tests/test_stack.c src/stack.c

test: tests/test_queue tests/test_stack
	./tests/test_queue
	./tests/test_stack

grade: maze tests/test_queue tests/test_stack
	./grade.sh

# Memory check (Part B, E2): rebuilds with AddressSanitizer + UBSan.
asan:
	$(MAKE) clean
	$(MAKE) maze tests/test_queue tests/test_stack CFLAGS="-std=c11 -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined"

clean:
	rm -rf maze maze.exe tests/test_queue tests/test_stack *.dSYM tests/*.dSYM part_b/original_main.o

# E3: Zero-warning build with GCC
gcc:
	$(MAKE) clean
	$(MAKE) all CC=gcc

# E3: Zero-warning build with Clang
clang:
	$(MAKE) clean
	$(MAKE) all CC=clang

# R6: Live Visualization
.PHONY: r6

r6:
	$(CC) $(CPPFLAGS) $(CFLAGS) -o part_b/visualize part_b/visualize.c src/maze.c src/queue.c src/stack.c