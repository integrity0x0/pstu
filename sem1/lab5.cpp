#include <stdint.h>
#include <clocale>
#include <iostream>
#include <windows.h>

using namespace std;

static constexpr size_t N = 32;
static constexpr size_t kNotFound = ~static_cast<size_t>(0);

static void PrintMatrix(int32_t a[][N], size_t n, size_t m) {
  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < m; j++) cout << a[i][j] << "\t";
    cout << endl;
  }
}

// возвращает индекс первого подходящего столбца или kNotFound, если такого нет
// проверяются только внутренние столбцы (j от 1 до m-2)
static size_t SolveMatrix(int32_t a[][N], size_t n, size_t m) {
  // внутренних столбцов нет; заодно защита от m - 1 при m == 0
  if (m < 3) return kNotFound;

  int32_t colSum[N] = {};
  int32_t total = 0;

  // суммы по столбцам и общая сумма
  for (size_t j = 0; j < m; j++) {
    for (size_t i = 0; i < n; i++) colSum[j] += a[i][j];
    total += colSum[j];
  }

  // left: сумма всех столбцов левее j
  // right: всё, что осталось, без left и без самого столбца j
  int32_t left = colSum[0];
  for (size_t j = 1; j < m - 1; j++) {
    int32_t right = total - left - colSum[j];
    if (left > right) return j;
    left += colSum[j];
  }

  return kNotFound;
}

int main() {
  SetConsoleOutputCP(CP_UTF8);

  // тест 1: ответ "да"
  size_t n1 = 3, m1 = 5;
  int32_t a1[N][N] = {{9, 1, 2, 1, 1}, {8, 2, 1, 1, 0}, {7, 1, 3, 0, 1}};

  // тест 2: ответ "нет"
  size_t n2 = 3, m2 = 3;
  int32_t a2[N][N] = {{1, 1, 9}, {1, 1, 9}, {1, 1, 9}};

  PrintMatrix(a1, n1, m1);
  size_t res1 = SolveMatrix(a1, n1, m1);
  if (res1 != kNotFound)
    cout << "Да, столбец с индексом " << res1 << endl;
  else
    cout << "Нет" << endl;
  cout << endl;

  PrintMatrix(a2, n2, m2);
  size_t res2 = SolveMatrix(a2, n2, m2);
  if (res2 != kNotFound)
    cout << "Да, столбец с индексом " << res2 << endl;
  else
    cout << "Нет" << endl;
  
  return 0;
}