#include <iostream>
using namespace std;

const int N = 8;

bool IsSafe(int board[N][N], int row, int col) {
  // проверяем строку слева
  for (int i = 0; i < col; i++) {
    if (board[row][i]) return false;
  }

  // проверяем верхнюю диагональ
  for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
    if (board[i][j]) return false;
  }

  // проверяем нижнюю диагональ
  for (int i = row, j = col; i < N && j >= 0; i++, j--) {
    if (board[i][j]) return false;
  }

  return true;
}

bool SolveQueens(int board[N][N], int col) {
  if (col >= N) return true;  // все ферзи расставлены

  for (int row = 0; row < N; row++) {
    if (IsSafe(board, row, col)) {
      board[row][col] = 1;

      if (SolveQueens(board, col + 1)) {
        return true;  // нашли решение - сразу выходим
      }

      board[row][col] = 0;  // откат
    }
  }

  return false;
}

void PrintBoard(int board[N][N]) {
  cout << "\nРешение задачи 8 ферзей:\n\n";

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j]) {
        cout << "Q ";
      } else {
        cout << ". ";
      }
    }
    cout << "\n";
  }
  cout << "\n";
}

int main() {
  int board[N][N] = {0};

  if (SolveQueens(board, 0)) {
    PrintBoard(board);
  } else {
    cout << "Решений не найдено\n";
  }

  return 0;
}