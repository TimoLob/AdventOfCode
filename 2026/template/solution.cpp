#include "../common/aoc.hpp"

#include <bits/stdc++.h>

using namespace std;

// Example test cases, run with `make test`. Use .file for a file in this folder
// or .text for a short inline input. An empty .expected skips the case.
const vector<aoc::Example> EXAMPLES = {
    {.part = 1, .file = "example.txt", .expected = ""},
    // {.part = 1, .text = "abc", .expected = "42"},
    {.part = 2, .file = "example.txt", .expected = ""},
};

string part1(const aoc::Input& input) {
  int64_t result = 0;
  for (const string& line : input.lines) {
    (void)line;
  }
  return to_string(result);
}

string part2(const aoc::Input& input) {
  (void)input;
  return "";
}
