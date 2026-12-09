#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>

int main() {
  size_t size = 0;

  std::cin >> size;

  if (!(size % 2)) return -1;

  size_t center = size / 2;

  for (size_t y = 0; y < size; ++y) {
    size_t offset = std::min(y, size - 1 - y);

    size_t left = center - offset;
    size_t right = center + offset;

    std::string line(size, ' ');

    for (size_t x = left + 1; x < right; ++x) {
      line[x] = '0';
    }

    line[left] = '1';
    line[right] = '1';

    std::cout << line << '\n';
  }

  return 0;
}