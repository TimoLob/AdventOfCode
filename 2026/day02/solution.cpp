#include "../common/aoc.hpp"

#include <bits/stdc++.h>
#include <cassert>
#include <cstdint>

using namespace std;

// Example test cases, run with `make test`. Use .file for a file in this folder
// or .text for a short inline input. An empty .expected skips the case.
const vector<aoc::Example> EXAMPLES = {
    {.part = 1, .file = "example.txt", .expected = "11"},
    {.part = 1, .file = "example2.txt", .expected = "30"},
    {.part = 1, .file = "example3.txt", .expected = "35"},
    // {.part = 1, .text = "abc", .expected = "42"},
    {.part = 2, .file = "example4.txt", .expected = "33"},
    {.part = 2, .file = "example5.txt", .expected = "55"},
    {.part = 2, .file = "example6.txt", .expected = "103"},
};

enum Color { RED = 0, ORANGE = 1, YELLOW = 2, GREEN = 3, BLUE = 4, VIOLET = 5 };

Color charToColor(char c) {
  switch (c) {
  case 'r':
    return RED;
  case 'o':
    return ORANGE;
  case 'y':
    return YELLOW;
  case 'g':
    return GREEN;
  case 'b':
    return BLUE;
  case 'v':
    return VIOLET;
  }
  std::cout << "-" << c << "-" << std::endl;
  assert(false);
}

int64_t stepsBetweenColors(Color start, Color end) {
  int start_i = start;
  int end_i = end;
  if (end_i <= start_i) {
    end_i += 6;
  }
  return end_i - start_i;
}

string part1(const aoc::Input &input) {
  int64_t result = 0;
  Color currentPos = RED;
  for (char c : input.lines[0]) {
    Color next = charToColor(c);
    result += stepsBetweenColors(currentPos, next);
    currentPos = next;
    // std::cout << currentPos << " " << result << std::endl;
  }
  return to_string(result);
}

std::vector<int> countInstructions(std::string program) {
  std::vector<int> frequency(6, 0);
  for (char c : program) {
    Color color = charToColor(c);
    frequency[color] += 1;
  }
  return frequency;
}

string part2(const aoc::Input &input) {
  std::vector frequency = countInstructions(input.lines[0]);
  int currentColor = RED;
  int64_t result = 0;
  do {
    if (frequency[currentColor] > 0) {
      result += frequency[currentColor] * 6;
      frequency[currentColor] = 0;
    }
    for (int i = 5; i > 0; i--) {
      if (frequency[i] > 0) {
        result += stepsBetweenColors((Color)currentColor, (Color)i);
        frequency[i] -= 1;
        currentColor = i;
        break;
      }
    }
  } while (std::accumulate(frequency.begin(), frequency.end(), 0) != 0);
  return to_string(result);
}
