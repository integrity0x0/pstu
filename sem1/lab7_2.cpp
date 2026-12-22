#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>

// Тип-указатель на функцию вида double f(double)
typedef double (*Func)(double);

// Защита от зацикливания, если метод расходится
constexpr size_t kMaxIterations = 1000;

// Отрезок, на котором ищется корень, и точное значение корня из задания
constexpr double kA = 1.0;
constexpr double kB = 2.0;
constexpr double kExact = 1.3077;

// Точность нахождения корня (не хуже 0.001 по заданию)
constexpr double kEps = 0.0001;

// Ширина шкалы положения на отрезке (число символов)
constexpr size_t kBarWidth = 40;

// Число символов на один десятичный порядок в полосе шага
constexpr double kCharsPerDecade = 8;

// F(x) = x - 2 + sin(1/x) = 0
double Equation(double x) { return x - 2 + std::sin(1 / x); }

// F'(x) = 1 - cos(1/x) / x^2
double DEquation(double x) { return 1 - std::cos(1 / x) / (x * x); }

// F''(x) = (2x * cos(1/x) - sin(1/x)) / x^4
double D2Equation(double x) {
  return (2 * x * std::cos(1 / x) - std::sin(1 / x)) / (x * x * x * x);
}

// x = phi(x) = 2 - sin(1/x)
double Phi(double x) { return 2 - std::sin(1 / x); }

// phi'(x) = cos(1/x) / x^2
double Dphi(double x) { return std::cos(1 / x) / (x * x); }

// max |f(x)| на [a; b] по равномерной сетке (проверка условия сходимости)
double MaxAbs(Func f, double a, double b, size_t steps) {
  double result = 0;
  for (size_t i = 0; i <= steps; ++i) {
    double x = a + (b - a) * static_cast<double>(i) / static_cast<double>(steps);
    double v = std::fabs((*f)(x));
    if (v > result) {
      result = v;
    }
  }
  return result;
}

// Проверка, что f не меняет знак на [a; b] (по равномерной сетке)
bool IsSignConstant(Func f, double a, double b, size_t steps) {
  bool constant = true;
  double first = (*f)(a);
  for (size_t i = 1; i <= steps; ++i) {
    double x = a + (b - a) * static_cast<double>(i) / static_cast<double>(steps);
    if ((*f)(x)*first <= 0) {
      constant = false;
    }
  }
  return constant;
}

// Индекс символа на шкале, соответствующий значению v из отрезка [kA; kB]
size_t BarIndex(double v) {
  double t = (v - kA) / (kB - kA);
  if (t < 0) {
    t = 0;
  }
  if (t > 1) {
    t = 1;
  }
  return static_cast<size_t>(std::lround(t * static_cast<double>(kBarWidth - 1)));
}

// Визуализация итерации. Первая шкала - положение на отрезке [kA; kB]:
// '|' - точный корень, '=' - текущий отрезок [lo; hi], '*' - текущее приближение.
// Вторая полоса '#' - длина шага (отрезка) в десятичном масштабе lg(step / eps),
// она исчезает, когда step <= eps, то есть когда точность достигнута
void PrintBar(double lo, double hi, double mark, double step, double eps) {
  std::string bar(kBarWidth, '.');
  for (size_t i = BarIndex(lo); i <= BarIndex(hi); ++i) {
    bar[i] = '=';
  }
  bar[BarIndex(kExact)] = '|';
  bar[BarIndex(mark)] = '*';
  size_t stepLength = 0;
  if (step > eps) {
    stepLength = static_cast<size_t>(std::lround(std::log10(step / eps) * kCharsPerDecade));
  }
  std::cout << "     [" << bar << "]  " << std::string(stepLength, '#') << "\n";
}

// Заголовок блока метода и пояснение к визуализации
void PrintMethodHeader(const std::string& title) {
  std::cout << "\n=== " << title << " ===\n";
  std::cout << "Bars: [segment " << kA << " .. " << kB
            << ": '|' exact root, '=' interval, '*' approximation]  '#' step vs eps (lg scale)\n";
}

// Итог работы метода: корень, число итераций, невязка и отклонение от точного значения
void PrintResult(double root, size_t iterations) {
  std::cout << "Root = " << root << ", iterations = " << iterations << "\n";
  std::cout << "F(root) = " << Equation(root) << "\n";
  std::cout << "Exact (given) = " << kExact << ", |root - exact| = " << std::fabs(root - kExact)
            << "\n";
}

// Метод половинного деления: отрезок [a; b] делится пополам, оставляется та половина,
// на концах которой F имеет разные знаки; повторяется, пока b - a > eps
double BisectionMethod(Func f, double a, double b, double eps, size_t& iterations) {
  double c = (a + b) / 2;
  iterations = 0;
  std::cout << "  n  a         b         c         F(c)       b - a\n";
  do {
    c = (a + b) / 2;
    // Корень лежит в той половине, где знак F меняется
    if ((*f)(a) * (*f)(c) <= 0) {
      b = c;
    } else {
      a = c;
    }
    ++iterations;
    std::cout << std::setw(3) << iterations << "  " << a << "  " << b << "  " << c << "  "
              << std::setw(9) << (*f)(c) << "  " << b - a << "\n";
    PrintBar(a, b, c, b - a, eps);
  } while (b - a > eps && iterations < kMaxIterations);
  // За корень принимается середина последнего отрезка
  return (a + b) / 2;
}

// Метод касательных (Ньютона): x_n = x_{n-1} - f(x_{n-1}) / df(x_{n-1}),
// пока |x_n - x_{n-1}| > eps
double NewtonMethod(Func f, Func df, double x0, double eps, size_t& iterations) {
  double x = x0;
  double xPrev = x0;
  iterations = 0;
  std::cout << "  n  x_n        |x_n - x_(n-1)|  F(x_n)\n";
  do {
    xPrev = x;
    x = xPrev - (*f)(xPrev) / (*df)(xPrev);
    ++iterations;
    std::cout << std::setw(3) << iterations << "  " << x << "  " << std::setw(16)
              << std::fabs(x - xPrev) << "  " << std::setw(9) << (*f)(x) << "\n";
    PrintBar(x, x, x, std::fabs(x - xPrev), eps);
  } while (std::fabs(x - xPrev) > eps && iterations < kMaxIterations);
  return x;
}

// Метод итераций: x_n = f(x_{n-1}), пока |x_n - x_{n-1}| > eps
double IterationMethod(Func f, double x0, double eps, size_t& iterations) {
  double x = x0;
  double xPrev = x0;
  iterations = 0;
  std::cout << "  n  x_n        |x_n - x_(n-1)|\n";
  do {
    xPrev = x;
    x = (*f)(xPrev);
    ++iterations;
    std::cout << std::setw(3) << iterations << "  " << x << "  " << std::setw(16)
              << std::fabs(x - xPrev) << "\n";
    PrintBar(x, x, x, std::fabs(x - xPrev), eps);
  } while (std::fabs(x - xPrev) > eps && iterations < kMaxIterations);
  return x;
}

int main() {
  std::cout << std::fixed << std::setprecision(6);
  std::cout << "Equation: x - 2 + sin(1/x) = 0, segment [" << kA << "; " << kB
            << "], eps = " << kEps << "\n";
  std::cout << "F(a) = " << Equation(kA) << ", F(b) = " << Equation(kB) << "\n";

  // 1. Метод половинного деления
  // Условие применимости: F принимает на концах отрезка значения разных знаков
  PrintMethodHeader("Bisection method");
  if (Equation(kA) * Equation(kB) < 0) {
    size_t iterations = 0;
    double root = BisectionMethod(Equation, kA, kB, kEps, iterations);
    PrintResult(root, iterations);
  } else {
    std::cout << "F(a) and F(b) have the same sign, bisection is not applicable\n";
  }

  // 2. Метод касательных (Ньютона)
  // Условия: F(a) * F(b) < 0, а F' и F'' не меняют знак на отрезке
  PrintMethodHeader("Newton method");
  bool newtonOk = Equation(kA) * Equation(kB) < 0 && IsSignConstant(DEquation, kA, kB, 1000) &&
                  IsSignConstant(D2Equation, kA, kB, 1000);
  if (newtonOk) {
    // Начальное приближение - тот конец отрезка, где F(x) * F''(x) > 0
    double x0 = kA;
    if (Equation(kB) * D2Equation(kB) > 0) {
      x0 = kB;
    }
    std::cout << "x0 = " << x0 << "\n";
    size_t iterations = 0;
    double root = NewtonMethod(Equation, DEquation, x0, kEps, iterations);
    PrintResult(root, iterations);
  } else {
    std::cout << "Newton method conditions are not satisfied\n";
  }

  // 3. Метод итераций
  // Условие сходимости: q = max|phi'(x)| < 1 на отрезке
  PrintMethodHeader("Iteration method");
  std::cout << "Phi(a) = " << Phi(kA) << ", Phi(b) = " << Phi(kB) << "\n";
  double q = MaxAbs(Dphi, kA, kB, 1000);
  std::cout << "q = max|Phi'(x)| = " << q << "\n";
  if (q < 1) {
    // Начальное приближение - середина отрезка
    double x0 = (kA + kB) / 2;
    std::cout << "x0 = " << x0 << "\n";
    size_t iterations = 0;
    double root = IterationMethod(Phi, x0, kEps, iterations);
    PrintResult(root, iterations);
  } else {
    std::cout << "Convergence condition is not satisfied\n";
  }
  return 0;
}