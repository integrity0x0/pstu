#include <windows.h>

#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

// создаёт двумерный динамический массив rows x cols
// возвращает указатель на массив указателей, или nullptr при ошибке
int** CreateMatrix(size_t rows, size_t cols) {
  int** matrix = nullptr;
  size_t i;
  bool ok = true;

  if (rows == 0 || cols == 0) {
    ok = false;
  }

  if (ok) {
    matrix = new (nothrow) int*[rows];
    if (matrix == nullptr) {
      ok = false;
    }
  }

  if (ok) {
    i = 0;
    while (i < rows && ok) {
      matrix[i] = new (nothrow) int[cols];
      if (matrix[i] == nullptr) {
        ok = false;
      }
      i = i + 1;
    }
  }

  // если где-то не получилось — освобождаем уже выделенное
  if (!ok && matrix != nullptr) {
    i = 0;
    while (i < rows) {
      if (matrix[i] != nullptr) {
        delete[] matrix[i];
      }
      i = i + 1;
    }
    delete[] matrix;
    matrix = nullptr;
  }

  return matrix;
}

// заполняет матрицу случайными числами от 0 до 9
void FillRandom(int** matrix, size_t rows, size_t cols) {
  size_t i = 0;
  while (i < rows) {
    size_t j = 0;
    while (j < cols) {
      matrix[i][j] = rand() % 10;
      j = j + 1;
    }
    i = i + 1;
  }
}

// печатает матрицу
void PrintMatrix(int** matrix, size_t rows, size_t cols) {
  if (matrix == nullptr || rows == 0 || cols == 0) {
    cout << "(пустая матрица)" << endl;
  } else {
    size_t i = 0;
    while (i < rows) {
      size_t j = 0;
      while (j < cols) {
        cout << matrix[i][j] << " ";
        j = j + 1;
      }
      cout << endl;
      i = i + 1;
    }
  }
}

// проверяет, встречается ли value в столбце col
bool ColumnContains(int** matrix, size_t rows, size_t col, int value) {
  bool found = false;
  size_t i = 0;
  while (i < rows && !found) {
    if (matrix[i][col] == value) {
      found = true;
    }
    i = i + 1;
  }
  return found;
}

// удаляет все столбцы, в которых встречается value
// возвращает новую матрицу, *newCols — новое количество столбцов
// исходную матрицу не трогает
int** DeleteColumnsWithValue(int** matrix, size_t rows, size_t cols, int value, size_t* newCols) {
  int** result = nullptr;
  bool* keep = nullptr;  // true — столбец оставляем
  size_t count = 0;
  bool ok = true;

  *newCols = 0;

  if (matrix == nullptr || rows == 0 || cols == 0) {
    ok = false;
  }

  if (ok) {
    keep = new (nothrow) bool[cols];
    if (keep == nullptr) {
      ok = false;
    }
  }

  // помечаем, какие столбцы оставлять
  if (ok) {
    size_t j = 0;
    while (j < cols) {
      if (ColumnContains(matrix, rows, j, value)) {
        keep[j] = false;
      } else {
        keep[j] = true;
        count = count + 1;
      }
      j = j + 1;
    }
  }

  // если столбцы остались — создаём новую матрицу и копируем
  if (ok && count > 0) {
    result = CreateMatrix(rows, count);
    if (result == nullptr) {
      ok = false;
    }
  }

  if (ok && count > 0) {
    size_t k = 0;  // индекс столбца в новой матрице
    size_t j = 0;
    while (j < cols) {
      if (keep[j]) {
        size_t i = 0;
        while (i < rows) {
          result[i][k] = matrix[i][j];
          i = i + 1;
        }
        k = k + 1;
      }
      j = j + 1;
    }
    *newCols = count;
  }

  if (keep != nullptr) {
    delete[] keep;
  }

  if (!ok || count == 0) {
    result = nullptr;
    *newCols = 0;
  }

  return result;
}

// освобождает память двумерного массива
void FreeMatrix(int** matrix, size_t rows) {
  if (matrix != nullptr) {
    size_t i = 0;
    while (i < rows) {
      if (matrix[i] != nullptr) {
        delete[] matrix[i];
      }
      i = i + 1;
    }
    delete[] matrix;
  }
}

int main() {
  size_t rows = 0;
  size_t cols = 0;
  size_t newCols = 0;
  int** matrix = nullptr;
  int** result = nullptr;
  int value = 0;
  bool ok = true;

  SetConsoleOutputCP(CP_UTF8);
  srand(static_cast<unsigned>(time(nullptr)));

  cout << "Количество строк: ";
  if (!(cin >> rows) || rows == 0 || rows > 50) {
    cout << "Ошибка: число строк должно быть от 1 до 50" << endl;
    ok = false;
  }

  if (ok) {
    cout << "Количество столбцов: ";
    if (!(cin >> cols) || cols == 0 || cols > 50) {
      cout << "Ошибка: число столбцов должно быть от 1 до 50" << endl;
      ok = false;
    }
  }

  if (ok) {
    matrix = CreateMatrix(rows, cols);
    if (matrix == nullptr) {
      cout << "Ошибка выделения памяти" << endl;
      ok = false;
    }
  }

  if (ok) {
    FillRandom(matrix, rows, cols);
    cout << endl << "Исходная матрица:" << endl;
    PrintMatrix(matrix, rows, cols);

    cout << endl << "Число, столбцы с которым нужно удалить: ";
    if (!(cin >> value)) {
      cout << "Ошибка ввода" << endl;
      ok = false;
    }
  }

  if (ok) {
    result = DeleteColumnsWithValue(matrix, rows, cols, value, &newCols);
    cout << endl << "Матрица после удаления столбцов, содержащих " << value << ":" << endl;
    PrintMatrix(result, rows, newCols);
  }

  // освобождаем память в любом случае
  FreeMatrix(matrix, rows);
  FreeMatrix(result, rows);

  if (!ok) {
    cout << "Программа завершена с ошибкой" << endl;
  }

  return 0;
}
