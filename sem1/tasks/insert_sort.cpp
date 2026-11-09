#include <clocale>
#include <iostream>

using namespace std;

constexpr size_t n = 7;

int main() {
  setlocale(LC_ALL, "ru");

  int arr[n] = {4, -1, 10, 160, 2, 7, -400};

  // сложность: O(n²)
  for (size_t i = 1; i < n; i++) {
    int temp = arr[i];
    int j = static_cast<int>(i) - 1;
    bool flag = true;  // true, пока место для temp ещё не найдено
    while (j >= 0 && flag) {
      if (arr[j] > temp) {
        arr[j + 1] = arr[j];
        j--;
      } else {
        flag = false;  // нашли место, выходим из сдвига
      }
    }
    arr[j + 1] = temp;
  }

  cout << "Сортировка Вставками: ";
  for (size_t i = 0; i < n; i++) cout << arr[i] << " ";
  cout << "\n";

  // Сортировка Вставками: -400 -1 2 4 7 10 160

  return 0;
}