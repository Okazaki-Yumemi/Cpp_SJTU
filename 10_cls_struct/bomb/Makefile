.DEFAULT_GOAL := run
CXX := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -Wpedantic -g -O0

# Use the already-working CGT backend from your WSL project.
# If its name differs, pass `make CGT_SRC=cgt/your_file.cpp`.
CGT_SRC := cgt/cgt_apple.cpp
GAME_SRCS := main.cpp board.cpp render.cpp

.PHONY: build run test clean check
build: app

app: $(GAME_SRCS) $(wildcard *.hpp) $(CGT_SRC)
	@if [ -z "$(CGT_SRC)" ]; then \
	  echo 'CGT source not found: copy your working cgt files into cgt/ or set CGT_SRC'; \
	  exit 1; \
	fi
	$(CXX) $(CXXFLAGS) -I. -o $@ $(GAME_SRCS) $(CGT_SRC)

run: app
	./app

test:
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer \
	  -I. -o board_tests tests/board_tests.cpp board.cpp
	./board_tests

check:
	@command -v g++ >/dev/null || { echo 'Missing g++'; exit 1; }
	@test -f cgt/cgt.h || { echo 'Missing cgt/cgt.h'; exit 1; }
	@echo 'Compiler and CGT header found.'

clean:
	rm -f app board_tests
