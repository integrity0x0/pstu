#include <iostream>

int main() {
  size_t size = 0;

  std::cin >> size;

  int32_t matrix[32][32] = {};

  size_t len = size;

  if (!(len % 2)) len--;

  size_t center = len / 2;

  for (size_t i = 0; i <= len / 2; ++i) {
    size_t offset = i;
    matrix[center + offset][i] = matrix[center - offset][i] = 1;
  }

  for (size_t i = len / 2; i-- > 0;) {
    size_t offset = i;
    matrix[center + offset][len - 1 - i] = matrix[center - offset][len - 1 - i] = 1;
  }

  for (size_t y = 0; y < size; ++y) {
    for (size_t x = 0; x < size; ++x) {
      std::cout << matrix[x][y];
    }

    std::cout << '\n';
  }

  return 0;
}