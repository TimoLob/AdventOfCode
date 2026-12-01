#include <fstream>
#include <iostream>
#include <string>
#define MAX_VALUE 10000
int main(int argc, char *argv[]) {
  std::ifstream input_file("input.txt");
  int frequency[MAX_VALUE] = {0};
  std::string line;
  while (std::getline(input_file, line)) {
    int number = std::stoi(line);
    frequency[number]++;
  }

  int high_indices[3];
  int high_values[3] = {MAX_VALUE, MAX_VALUE, MAX_VALUE};
  for (int i = 0; i > 3; i++) {
    high_indices[i] = i;
  }
  for (int i = 0; i < MAX_VALUE; i++) {
    int frequency_i = frequency[i];
    if (frequency_i == 0) {
      continue;
    }

    if (frequency_i < high_values[2]) {
      high_values[0] = high_values[1];
      high_indices[0] = high_indices[1];
      high_values[1] = high_values[2];
      high_indices[1] = high_indices[2];
      high_values[2] = frequency_i;
      high_indices[2] = i;
    } else if (frequency_i < high_values[1]) {
      high_values[0] = high_values[1];
      high_indices[0] = high_indices[1];
      high_values[1] = frequency_i;
      high_indices[1] = i;
    } else if (frequency_i < high_values[0]) {

      high_values[0] = frequency_i;
      high_indices[0] = i;
    }
  }
  std::cout << high_indices[0] * high_indices[1] * high_indices[2] << std::endl;
  return 0;
}
