#include <clocale>
#include <iostream>

using namespace std;

constexpr size_t n = 7;

int main() {
  setlocale(LC_ALL, "ru");

  int arr[n] = {4, -1, 10, 160, 2, 7, -400};

  // Сортировка выбором, сложность: O(n²)
  for (size_t i = 0; i < n - 1; i++) {
    size_t minIdx = i;
    for (size_t j = i + 1; j < n; j++) {
      if (arr[j] < arr[minIdx]) {
        minIdx = j;
      }
    }
    int temp = arr[i];
    arr[i] = arr[minIdx];
    arr[minIdx] = temp;
  }

  cout << "Сортировка Выбором: ";
  for (size_t i = 0; i < n; i++) cout << arr[i] << " ";
  cout << "\n";

  return 0;
}