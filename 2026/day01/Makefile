SHELL := /bin/bash
CXX ?= g++
CXXFLAGS ?= -O2

.PHONY: all clean run1 run2 time1 time2 time

all: part1 part2

part1: part1.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

part2: part2.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

run1: part1
	./part1

run2: part2
	./part2

# Timing: program output goes to /dev/null so terminal printing doesn't skew the result
time1: part1
	@echo "part 1:"; time ./part1 > /dev/null

time2: part2
	@echo "part 2:"; time ./part2 > /dev/null

time: time1 time2

clean:
	rm -f part1 part2
