#include <iostream>

int main() {
  size_t N;
  std::cin >> N;

  for (size_t y = 0; y < N; ++y) {
    for (size_t x = 0; x < N; ++x) {
      if (!(x % (N - 1)) || !(y % (N - 1)))
        std::cout << '*';
      else
        std::cout << ' ';
    }
    std::cout << '\n';
  }

  return 0;
}
