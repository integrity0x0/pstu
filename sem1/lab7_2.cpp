#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

// Тип-указатель на функцию вида double f(double)
typedef double (*Func)(double);

constexpr size_t kMaxIterations = 1000;

// F(x) = x - 2 + sin(1/x) = 0
double Equation(double x) { return x - 2 + std::sin(1 / x); }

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

// Метод итераций: x_n = f(x_{n-1}), пока |x_n - x_{n-1}| > eps
double IterationMethod(Func f, double x0, double eps, size_t& iterations) {
  double x = x0;
  double xPrev = x0;
  iterations = 0;
  do {
    xPrev = x;
    x = (*f)(xPrev);
    ++iterations;
    std::cout << std::setw(3) << iterations << "  " << x << "  " << std::fabs(x - xPrev) << "\n";
  } while (std::fabs(x - xPrev) > eps && iterations < kMaxIterations);
  return x;
}

int main() {
  constexpr double kA = 1.0;
  constexpr double kB = 2.0;
  constexpr double kEps = 0.0001;
  constexpr double kExact = 1.3077;

  std::cout << std::fixed << std::setprecision(6);
  std::cout << "Equation: x - 2 + sin(1/x) = 0, segment [" << kA << "; " << kB
            << "], eps = " << kEps << "\n";
  std::cout << "Phi(a) = " << Phi(kA) << ", Phi(b) = " << Phi(kB) << "\n";

  double q = MaxAbs(Dphi, kA, kB, 1000);
  std::cout << "q = max|Phi'(x)| = " << q << "\n";

  if (q < 1) {
    double x0 = (kA + kB) / 2;
    std::cout << "x0 = " << x0 << "\n";
    std::cout << "  n  x_n        |x_n - x_(n-1)|\n";
    size_t iterations = 0;
    double root = IterationMethod(Phi, x0, kEps, iterations);
    std::cout << "Root = " << root << ", iterations = " << iterations << "\n";
    std::cout << "F(root) = " << Equation(root) << "\n";
    std::cout << "Exact (given) = " << kExact << ", |root - exact| = " << std::fabs(root - kExact)
              << "\n";
  } else {
    std::cout << "Convergence condition is not satisfied\n";
  }
  return 0;
}
