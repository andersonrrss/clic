CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -std=c11

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)
TESTS = $(wildcard tests/test_*.c)
TESTBIN = $(TESTS:tests/%.c=build/%)

LIB_TARGET = build/libclic.a

.PHONY: all test clean

all: $(LIB_TARGET)

$(LIB_TARGET): $(OBJ)
	ar rcs $@ $^

build/%.o : src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TESTBIN)
	@for t in $(TESTBIN); do echo "=== $$t ==="; ./$$t || exit 1; done

build/test_% : tests/test_%.c $(LIB_TARGET)
	$(CC) $(CFLAGS) $< $(LIB_TARGET) -o $@

clean:
	rm -rf build 
