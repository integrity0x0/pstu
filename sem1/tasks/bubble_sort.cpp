#include <clocale>
#include <iostream>

using namespace std;

constexpr size_t n = 7;

int main() {
  setlocale(LC_ALL, "Russian");

  int arr[n] = {4, -1, 10, 160, 2, 7, -400};

  // Сортировка обменом (пузырьковая), сложность: O(n²)
  for (size_t i = 0; i < n - 1; i++) {
    for (size_t j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }

  cout << "Сортировка Обменом: ";
  for (size_t i = 0; i < n; i++) cout << arr[i] << " ";
  cout << "\n";

  // Сортировка Обменом: -400 -1 2 4 7 10 160

  return 0;
}