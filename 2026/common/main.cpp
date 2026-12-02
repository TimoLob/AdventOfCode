#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "aoc.hpp"

namespace aoc {

std::vector<std::string> split(std::string_view s, std::string_view delim, bool skip_empty) {
  std::vector<std::string> out;
  size_t start = 0;
  while (true) {
    size_t pos = s.find(delim, start);
    std::string_view field = s.substr(start, pos == std::string_view::npos ? s.npos : pos - start);
    if (!(skip_empty && field.empty())) out.emplace_back(field);
    if (pos == std::string_view::npos) break;
    start = pos + delim.size();
  }
  return out;
}

std::vector<int64_t> ints(std::string_view s) {
  std::vector<int64_t> out;
  for (size_t i = 0; i < s.size();) {
    bool neg = s[i] == '-' && i + 1 < s.size() && std::isdigit(static_cast<unsigned char>(s[i + 1]));
    if (neg || std::isdigit(static_cast<unsigned char>(s[i]))) {
      if (neg) ++i;
      int64_t v = 0;
      while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) v = v * 10 + (s[i++] - '0');
      out.push_back(neg ? -v : v);
    } else {
      ++i;
    }
  }
  return out;
}

}  // namespace aoc

namespace {

using Clock = std::chrono::steady_clock;
using PartFn = std::string (*)(const aoc::Input&);

aoc::Input parse_input(std::string raw) {
  aoc::Input in;
  in.raw = std::move(raw);
  std::string line;
  std::istringstream lines(in.raw);
  while (std::getline(lines, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    in.lines.push_back(std::move(line));
  }
  return in;
}

std::optional<aoc::Input> read_input(const std::filesystem::path& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    std::cerr << "error: cannot open " << path << "\n";
    return std::nullopt;
  }
  std::stringstream ss;
  ss << file.rdbuf();
  return parse_input(ss.str());
}

std::string format_duration(Clock::duration d) {
  double ns = std::chrono::duration<double, std::nano>(d).count();
  std::ostringstream os;
  os.precision(3);
  os << std::fixed;
  if (ns < 1e3)      os << static_cast<long>(ns) << " ns";
  else if (ns < 1e6) os << ns / 1e3 << " µs";
  else if (ns < 1e9) os << ns / 1e6 << " ms";
  else               os << ns / 1e9 << " s";
  return os.str();
}

struct Timed {
  std::string answer;
  Clock::duration time;
};

Timed run_timed(PartFn fn, const aoc::Input& in) {
  auto start = Clock::now();
  std::string answer = fn(in);
  return {std::move(answer), Clock::now() - start};
}

PartFn part_fn(int part) { return part == 1 ? part1 : part2; }

int run_part(int part, const std::filesystem::path& path) {
  auto in = read_input(path);
  if (!in) return EXIT_FAILURE;
  auto [answer, time] = run_timed(part_fn(part), *in);
  std::cout << answer << "\n";
  std::cerr << "part " << part << " took " << format_duration(time) << "\n";
  return EXIT_SUCCESS;
}

// Runs every example for `part` (0 = all parts). Returns false if any case failed.
bool run_tests(int part) {
  int passed = 0, failed = 0, skipped = 0, index = 0;
  for (const aoc::Example& ex : EXAMPLES) {
    ++index;
    if (part != 0 && ex.part != part) continue;

    std::string label = !ex.file.empty() ? std::string(ex.file) : "inline #" + std::to_string(index);
    // Flush so the label is visible even if the solution crashes.
    std::cout << "part " << ex.part << "  " << label << ": " << std::flush;

    if (ex.part != 1 && ex.part != 2) {
      std::cout << "FAIL  invalid part number\n";
      ++failed;
      continue;
    }
    if (ex.expected.empty()) {
      std::cout << "SKIP  (no expected answer)\n";
      ++skipped;
      continue;
    }

    std::optional<aoc::Input> in = ex.file.empty() ? parse_input(std::string(ex.text))
                                                   : read_input(std::string(ex.file));
    if (!in) {
      ++failed;
      continue;
    }
    auto [answer, time] = run_timed(part_fn(ex.part), *in);
    if (answer == ex.expected) {
      std::cout << "PASS  " << answer << "  (" << format_duration(time) << ")" << std::endl;
      ++passed;
    } else {
      std::cout << "FAIL  got \"" << answer << "\", expected \"" << ex.expected << "\"" << std::endl;
      ++failed;
    }
  }
  if (passed + failed + skipped == 0) std::cout << "no examples defined\n";
  else std::cout << passed << " passed, " << failed << " failed, " << skipped << " skipped\n";
  return failed == 0;
}

int usage(const char* prog) {
  std::cerr << "usage:\n"
            << "  " << prog << " <1|2> [input file]   run a part (default input: input.txt)\n"
            << "  " << prog << " test [1|2]           run the EXAMPLES (default: both parts)\n";
  return EXIT_FAILURE;
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc < 2) return usage(argv[0]);
  std::string cmd = argv[1];

  if (cmd == "1" || cmd == "2") {
    if (argc > 3) return usage(argv[0]);
    return run_part(std::stoi(cmd), argc == 3 ? argv[2] : "input.txt");
  }

  if (cmd == "test") {
    if (argc > 3) return usage(argv[0]);
    int part = 0;
    if (argc == 3) {
      std::string p = argv[2];
      if (p != "1" && p != "2") return usage(argv[0]);
      part = std::stoi(p);
    }
    return run_tests(part) ? EXIT_SUCCESS : EXIT_FAILURE;
  }

  return usage(argv[0]);
}
