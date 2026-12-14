#include <algorithm>
#include <cstddef>
#include <iostream>
#include <array>
#include <span>

static void Rotate(std::span<int32_t> arr, size_t k) {
  k %= arr.size();
  for (size_t n = 0; n < k; ++n) {
    int32_t tmp = arr.front();
    for (size_t i = 0; i + 1 < arr.size(); ++i) {
      arr[i] = arr[i + 1];
    }
    arr.back() = tmp;
  }
}

int main() { 
  size_t k = 0;
  std::cin >> k;

  auto arr = std::to_array({1, 6, 2, 4, 6, 1, 9});

  std::cout << "original: \n";
  for (const auto& it : arr) {
    std::cout << it << ' ';
  }

  Rotate(arr, k);

  std::cout << "\nrotated " << k << " times: \n";

  for (const auto& it : arr) {
    std::cout << it << ' ';
  }

  return 0;
}