#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

struct Input {
  std::string raw;                 // the whole file, unmodified
  std::vector<std::string> lines;  // split on '\n', '\r' stripped, trailing empty line dropped
};

// Split `s` on `delim`. Empty fields are kept unless skip_empty is set.
std::vector<std::string> split(std::string_view s, std::string_view delim, bool skip_empty = false);

// Extract every (optionally negative) integer from `s`, e.g. "x=3, y=-12" -> {3, -12}.
std::vector<int64_t> ints(std::string_view s);

}  // namespace aoc

// ---- Implemented in each day's solution.cpp ----
std::string part1(const aoc::Input& input);
std::string part2(const aoc::Input& input);

// One example test case. Give either `file` (path relative to the day's folder)
// or `text` (the example input inline). An empty `expected` skips the case.
namespace aoc {
struct Example {
  int part;
  std::string_view file = "";
  std::string_view text = "";
  std::string_view expected = "";
};
}  // namespace aoc

// Defined in each day's solution.cpp.
extern const std::vector<aoc::Example> EXAMPLES;
