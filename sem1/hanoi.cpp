#include <iostream>
using namespace std;

void Hanoi(int32_t n, char from, char to, char via, int32_t& step) {
  if (n == 0) return;

  Hanoi(n - 1, from, via, to, step);

  ++step;
  cout << "Ход " << step << ": диск " << n << ", " << from << " -> " << to << endl;

  Hanoi(n - 1, via, to, from, step);
}

int main() {
  const int32_t n = 5;
  int32_t step = 0;

  Hanoi(n, 'A', 'C', 'B', step);
  cout << "Всего ходов: " << step << endl;
  return 0;
}

