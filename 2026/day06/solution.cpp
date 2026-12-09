#include "../common/aoc.hpp"

#include <bits/stdc++.h>

using namespace std;

// Example test cases, run with `make test`. Use .file for a file in this folder
// or .text for a short inline input. An empty .expected skips the case.
const vector<aoc::Example> EXAMPLES = {
    {.part = 1, .file = "example.txt", .expected = "6"},
    // {.part = 1, .text = "abc", .expected = "42"},
    {.part = 2, .file = "example.txt", .expected = ""},
};

class Node {
public:
  int64_t id;
  vector<int64_t> neighbors;
  int distances[4] = {0, 0, 0, 0};

  Node(vector<int64_t> numbers) {
    id = numbers[0];
    for (size_t i = 1; i < numbers.size(); ++i) {
      neighbors.push_back(numbers[i]);
    }
  }

  void print() {
    cout << id << "-";
    for (auto n : neighbors) {
      cout << n << ",";
    }
    cout << "; (";
    for (int i = 0; i < 4; i++) {
      cout << distances[i] << ",";
    }
    cout << ")" << endl;
  }
};

void bfs(unordered_map<int64_t, Node> &graph, int64_t start_id,
         int corner_index) {
  vector<int64_t> queue = {start_id};
  unordered_set<int64_t> visited = {start_id};

  int distance = 0;
  while (!queue.empty()) {
    vector<int64_t> next;
    for (auto id : queue) {
      auto &n = graph.at(id);
      n.distances[corner_index] = distance;
      for (auto neighbor : n.neighbors) {
        if (visited.insert(neighbor).second)
          next.push_back(neighbor);
      }
    }
    queue = std::move(next);
    distance++;
  }
}

string part1(const aoc::Input &input) {
  int64_t result = 0;
  unordered_map<int64_t, Node> graph;
  auto node = [&](int64_t id) -> Node & {
    return graph.try_emplace(id, vector<int64_t>{id}).first->second;
  };
  auto add_neighbor = [](Node &n, int64_t other) {
    if (ranges::find(n.neighbors, other) == n.neighbors.end())
      n.neighbors.push_back(other);
  };

  for (const string &line : input.lines) {
    auto numbers = aoc::ints(line);
    numbers[1] *= -1;
    int64_t id = numbers[0];
    for (size_t k = 1; k < numbers.size(); ++k) {
      add_neighbor(node(id), numbers[k]);
      add_neighbor(node(numbers[k]), id);
    }
  }

  int i = 0;
  for (auto n : graph) {
    if (n.second.neighbors.size() == 2) {
      bfs(graph, n.first, i);
      i++;
    }
  }

  for (auto n : graph) {
    Node node = n.second;
    if (node.distances[0] == node.distances[1] &&
        node.distances[0] == node.distances[2] &&
        node.distances[0] == node.distances[3]) {
      return to_string(node.id);
    }
  }
  return to_string(result);
}

string part2(const aoc::Input &input) {
  (void)input;
  return "";
}
