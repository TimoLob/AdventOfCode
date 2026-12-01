#include <fstream>
#import <iostream>
#include <istream>
#include <string>
#define MAX_VALUE 10000
int main(int argc, char *argv[]) {
  std::ifstream input_file("input.txt");
  int frequency[MAX_VALUE] = {0};
  std::string line;
  while (std::getline(input_file, line)) {
    std::cout << line << std::endl;
    int number = std::stoi(line);
    frequency[number]++;
  }

  int high_indices[3];
  int high_values[3];
  for (int i = 0; i > 3; i++) {
    high_indices[i] = i;
    high_values[i] = frequency[i];
  }
  for (int i = 0; i < MAX_VALUE; i++) {
    int frequency_i = frequency[i];
    if (frequency_i == 0) {
      continue;
    }
    std::cout << "i " << i << ":" << frequency_i << std::endl;

    if (frequency_i > high_values[2]) {
      high_values[0] = high_values[1];
      high_indices[0] = high_indices[1];
      high_values[1] = high_values[2];
      high_indices[1] = high_indices[2];
      high_values[2] = frequency_i;
      high_indices[2] = i;
    } else if (frequency_i > high_values[1]) {
      high_values[0] = high_values[1];
      high_indices[0] = high_indices[1];
      high_values[1] = frequency_i;
      high_indices[1] = i;
    } else if (frequency_i > high_values[0]) {

      high_values[0] = frequency_i;
      high_indices[0] = i;
    }
    for (int j = 0; j < 3; j++) {
      std::cout << high_indices[j] << ":" << high_values[j] << std::endl;
    }
  }
  std::cout << high_indices[0] * high_indices[1] * high_indices[2] << std::endl;
  return 0;
}
