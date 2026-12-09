
#include <windows.h>

#include <iostream>
#include <string>
using namespace std;

struct Employee {
  string fullName;
  int daysWorked;
  double paymentPerDay;
  double bonus;
};

int main() {
  SetConsoleOutputCP(1251);
  SetConsoleCP(1251);
  Employee worker;

  cout << "Введите имя: ";
  getline(cin, worker.fullName);

  cout << "\nВведите кол-во отработанных дней: ";
  cin >> worker.daysWorked;

  cout << "\nВведите зарплату: ";
  cin >> worker.paymentPerDay;

  cout << "\nВведите премию: ";
  cin >> worker.bonus;

  double salary = worker.daysWorked * worker.paymentPerDay + worker.bonus;

  cout << "\nСодержимое структуры:" << endl;
  cout << "Имя: " << worker.fullName << endl;
  cout << "Отработано дней: " << worker.daysWorked << endl;
  cout << "Зарплата: " << worker.paymentPerDay << endl;
  cout << "Премия: " << worker.bonus << endl;
  cout << "Общая выручка: " << salary << endl;

  return 0;
}
