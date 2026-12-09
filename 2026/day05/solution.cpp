#include "../common/aoc.hpp"

#include <bits/stdc++.h>

using namespace std;

// Example test cases, run with `make test`. Use .file for a file in this folder
// or .text for a short inline input. An empty .expected skips the case.
const vector<aoc::Example> EXAMPLES = {
    {.part = 1, .file = "example.txt", .expected = "4268"},
    // {.part = 1, .text = "abc", .expected = "42"},
    {.part = 2, .file = "example.txt", .expected = "35332647"},
};

enum OPERATION { APPEND, MULT, DIVIDE, REPLACE, OCT, BACKSPACE };

int toOctal(int n) {
  if (n == 0)
    return 0;
  vector<int> octalDigits;
  while (n > 0) {
    octalDigits.push_back(n % 8);
    n /= 8;
  }
  int result = 0;
  for (int j = octalDigits.size() - 1; j >= 0; j--) {
    result = result * 10 + octalDigits[j];
  }
  return result;
}

int replace_digits(int n, int d1, int d2) {
  string current_s = to_string(n);
  replace(current_s.begin(), current_s.end(), d1 + '0', d2 + '0');
  return atoi(current_s.c_str());
}

class Button {
private:
  string text;
  OPERATION op;
  int operand1;
  int operand2;

public:
  Button(string button_text) {
    this->text = button_text.substr(1, button_text.length() - 2);
    if (text == "oct") {
      this->op = OCT;
    } else if (text == "bksp") {
      this->op = BACKSPACE;
    } else if (text.contains("->")) {
      this->op = REPLACE;
      operand1 = text[0] - '0';
      operand2 = text[3] - '0';
    } else if (text.contains("/")) {
      this->op = DIVIDE;
      operand1 = text[1] - '0';
    } else if (text.contains("*")) {
      this->op = MULT;
      operand1 = text[1] - '0';
    } else {
      this->op = APPEND;
      this->operand1 = text[0] - '0';
    }
  }

  int apply(int current) {
    switch (op) {
    case APPEND:
      return current * 10 + operand1;
    case MULT:
      return current * operand1;

    case DIVIDE:
      return current / operand1;
    case REPLACE:
      return replace_digits(current, operand1, operand2);
    case OCT:
      return toOctal(current);
    case BACKSPACE:
      return current / 10;
    }
    return 0;
  }

  void print() {
    switch (op) {
    case APPEND:
      cout << "Append " << operand1;
      break;
    case MULT:
      cout << "Mult " << operand1;
      break;
    case DIVIDE:
      cout << "Divide " << operand1;
      break;
    case REPLACE:
      cout << "Replace " << operand1 << "->" << operand2;
      break;
    case OCT:
      cout << "OCT";
      break;
    case BACKSPACE:
      cout << "Backspace";
      break;
    }
    cout << endl;
  }
};

string part1(const aoc::Input &input) {
  vector<Button> buttons;
  for (const string &line : input.lines) {
    stringstream ss(line);
    string s;
    while (getline(ss, s, ' ')) {
      buttons.push_back(Button(s));
    }
  }
  unordered_set<int> current_reachable_numbers = {0};
  for (int i = 0; i < 3; ++i) {
    unordered_set<int> reachable_numbers(current_reachable_numbers.begin(),
                                         current_reachable_numbers.end());
    for (int start_number : current_reachable_numbers) {
      for (Button b : buttons) {
        int next = b.apply(start_number);
        reachable_numbers.insert(next);
      }
    }
    current_reachable_numbers = reachable_numbers;
  }

  int result = 0;
  for (int n : current_reachable_numbers) {
    result += n;
  }
  return to_string(result);
}

string part2(const aoc::Input &input) {
  vector<Button> buttons;
  for (const string &line : input.lines) {
    stringstream ss(line);
    string s;
    while (getline(ss, s, ' ')) {
      buttons.push_back(Button(s));
    }
  }
  unordered_set<int> current_reachable_numbers = {0};
  for (;;) {
    unordered_set<int> reachable_numbers(current_reachable_numbers.begin(),
                                         current_reachable_numbers.end());
    for (int start_number : current_reachable_numbers) {
      for (Button b : buttons) {
        int next = b.apply(start_number);
        if (next <= 9999)
          reachable_numbers.insert(next);
      }
    }
    if (current_reachable_numbers.size() == reachable_numbers.size()) {
      break;
    }
    current_reachable_numbers = reachable_numbers;
  }

  int result = 0;
  for (int n : current_reachable_numbers) {
    result += n;
  }
  return to_string(result);
}
