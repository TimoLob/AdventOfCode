# Shared build rules for a day. Each day's Makefile just does: include ../common/day.mk
SHELL    := /bin/bash
COMMON   := $(dir $(lastword $(MAKEFILE_LIST)))
CXX      ?= g++
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra

SRCS := solution.cpp $(COMMON)main.cpp
DEPS := $(SRCS) $(COMMON)aoc.hpp

.PHONY: all test test1 test2 run1 run2 debug clean

all: solution

solution: $(DEPS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS)

# Unoptimized build with sanitizers for hunting crashes / UB
solution-debug: $(DEPS)
	$(CXX) -std=c++23 -O0 -g -Wall -Wextra -D_GLIBCXX_ASSERTIONS -fsanitize=address,undefined -o $@ $(SRCS)

test: solution
	./solution test

test1: solution
	./solution test 1

test2: solution
	./solution test 2

run1: solution
	./solution 1

run2: solution
	./solution 2

debug: solution-debug
	./solution-debug test

clean:
	rm -f solution solution-debug
