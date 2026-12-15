CC      := clang
CFLAGS  := -Wall -Wextra -Werror -std=c11 -Iinclude -MMD -MP -O2

RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib)
RAYLIB_LIBS   := $(shell pkg-config --libs raylib)

CORE_OBJ := build/board.o build/move.o build/rules.o build/history.o build/fen.o build/ai.o

all: bin/chess bin/chess-gui bin/match bin/perft

bin/chess: $(CORE_OBJ) build/main_terminal.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

bin/chess-gui: $(CORE_OBJ) build/main_gui.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ $(RAYLIB_LIBS) -o $@

bin/match: $(CORE_OBJ) build/match.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -lm -o $@

bin/perft: $(CORE_OBJ) build/perft.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

build/main_gui.o: CFLAGS += $(RAYLIB_CFLAGS)

build/%.o: tests/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: bin/chess
	./bin/chess

gui: bin/chess-gui
	./bin/chess-gui

match: bin/match
	./bin/match

perft: bin/perft
	./bin/perft

debug: CFLAGS += -g -O0 -fsanitize=address,undefined
debug: clean all

clean:
	rm -rf build bin

.PHONY: all run gui match perft debug clean

-include $(wildcard build/*.d)