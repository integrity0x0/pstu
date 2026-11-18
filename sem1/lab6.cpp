#include <windows.h>

#include <cctype>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

// буквы внутри каждого слова сортируются по возрастанию (сортировка выбором)
// пробелы, цифры и точка не рассматриваются и остаются на местах
static void SortLettersInWords(string& s) {
  for (size_t p = 0; p < s.size() && s[p] != '.'; p++) {
    if (isalpha(static_cast<unsigned char>(s[p]))) {
      // ищем минимальную букву от p до конца слова
      size_t minIdx = p;
      for (size_t q = p + 1; q < s.size() && s[q] != ' ' && s[q] != '.'; q++) {
        if (isalpha(static_cast<unsigned char>(s[q])) && s[q] < s[minIdx]) minIdx = q;
      }

      swap(s[p], s[minIdx]);
    }
  }
}

int main() {
  SetConsoleOutputCP(CP_UTF8);

  string s1 = "hello  world a1cb zyx.";
  string s2 = "zebra  42apple  cat.";

  cout << "Было:  " << s1 << endl;
  SortLettersInWords(s1);
  cout << "Стало: " << s1 << endl << endl;

  cout << "Было:  " << s2 << endl;
  SortLettersInWords(s2);
  cout << "Стало: " << s2 << endl;

  return 0;
}


