#include <stdint.h>
#include <windows.h>

#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace std;

static constexpr size_t kCount = 4;
static constexpr int32_t kMaxDigits = 6;  // сколько знаков после точки учитываем
static constexpr double kEps = 1e-9;

// а) десятичная дробь -> обыкновенная num / den (сокращённая, знак в числителе)
// |x| должен быть не больше примерно 2000, иначе num не поместится в int32_t
static void Convert(double x, int32_t& num, int32_t& den) {
  int32_t digits = 0;
  den = 1;

  // домножаем на 10, пока не получится целое число (или не кончился лимит знаков)
  while (digits < kMaxDigits && fabs(x * den - round(x * den)) > kEps) {
    den *= 10;
    digits++;
  }

  num = static_cast<int32_t>(round(x * den));

  // сокращаем дробь: gcd - наибольший общий делитель (алгоритм Евклида)
  int32_t gcd = abs(num);
  int32_t rest = den;
  while (rest != 0) {
    int32_t r = gcd % rest;
    gcd = rest;
    rest = r;
  }

  num /= gcd;
  den /= gcd;
}

// б) обыкновенная дробь num / den -> десятичная (den не должен быть равен нулю)
static double Convert(int32_t num, int32_t den) { return static_cast<double>(num) / den; }

int main() {
  SetConsoleOutputCP(CP_UTF8);

  double decimals[kCount] = {0.75, 2.5, 0.125, -1.2};
  int32_t nums[kCount] = {3, 5, 1, -6};
  int32_t dens[kCount] = {4, 2, 3, 5};

  cout << "а) десятичная дробь -> обыкновенная" << endl;
  for (size_t i = 0; i < kCount; i++) {
    int32_t num = 0;
    int32_t den = 1;
    Convert(decimals[i], num, den);
    cout << decimals[i] << " = " << num << "/" << den << endl;
  }

  cout << endl << "б) обыкновенная дробь -> десятичная" << endl;
  for (size_t i = 0; i < kCount; i++) {
    cout << nums[i] << "/" << dens[i] << " = " << Convert(nums[i], dens[i]) << endl;
  }

  return 0;
}

