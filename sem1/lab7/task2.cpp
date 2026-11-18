#include <stdint.h>
#include <windows.h>

#include <cstdarg>
#include <iostream>
#include <string>

using namespace std;

// переводит count десятичных чисел (они передаются после count) в троичную систему
// и выводит их; count должен совпадать с фактическим числом переданных чисел
static void PrintTernary(size_t count, ...) {
  va_list args;
  va_start(args, count);

  cout << "Чисел: " << count << endl;
  for (size_t i = 0; i < count; i++) {
    int32_t x = va_arg(args, int32_t);

    // работаем с модулем в 64 битах, чтобы не было переполнения для INT32_MIN
    int64_t value = x;
    if (value < 0) value = -value;

    // остатки от деления на 3 - это цифры результата справа налево
    string result;
    do {
      result = static_cast<char>('0' + value % 3) + result;
      value /= 3;
    } while (value > 0);

    if (x < 0) result = '-' + result;

    cout << x << "(10) = " << result << "(3)" << endl;
  }

  va_end(args);
}

int main() {
  SetConsoleOutputCP(CP_UTF8);

  PrintTernary(3, 5, 10, 27);
  cout << endl;
  PrintTernary(4, 0, 1, 100, -7);
  cout << endl;
  PrintTernary(7, 2, 3, 9, 14, 26, 81, 242);

  return 0;
}



