
#include <windows.h>

#include <iostream>
using namespace std;

struct Advertising {
  int adsShown;
  double clickPercent;
  double earningsPerClick;
};

int main() {
  SetConsoleOutputCP(1251);
  SetConsoleCP(1251);

  Advertising ad = {
      67,
      88.0f,
      14.0f
  };

  cout << "Показано : ";
  cin >> ad.adsShown;

  cout << "\nПроцент нажатия: ";
  cin >> ad.clickPercent;

  cout << "\nЗаработок за клик: ";
  cin >> ad.earningsPerClick;

  double income = ad.adsShown * ad.clickPercent / 100 * ad.earningsPerClick;

  cout << "\nВыручка: " << income << endl;

  return 0;
}
