CC      := clang
CFLAGS  := -Wall -Wextra -Werror -std=c11 -Iinclude
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o)
BIN     := bin/chess

all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

debug: CFLAGS += -g -O0 -fsanitize=address,undefined
debug: clean $(BIN)

clean:
	rm -rf build bin

.PHONY: all run debug clean
