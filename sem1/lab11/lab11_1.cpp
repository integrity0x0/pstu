#include <array>
#include <clocale>
#include <iostream>

#include "DoubleList.h"
#include "SingleList.h"

template <typename List>
void Print(const char* title, const List& list) {
  std::cout << title << ": ";
  for (auto* node = list.root.get(); node; node = node->next.get()) {
    std::cout << node->data << ' ';
  }
  std::cout << '\n';
}

// вернёт size, если не нашли
template <typename List>
size_t Find(const List& list, int value) {
  size_t index = 0;
  for (auto* node = list.root.get(); node && node->data != value; node = node->next.get()) {
    ++index;
  }
  return index;
}

// всё до черты уже отсортировано
template <typename List>
void PrintStep(const List& list, size_t last) {
  std::cout << "  шаг " << last << ": ";
  size_t i = 0;
  for (auto* node = list.root.get(); node; node = node->next.get()) {
    std::cout << node->data << ' ';
    if (i == last) {
      std::cout << "| ";
    }
    ++i;
  }
  std::cout << '\n';
}

// сортировка вставками
template <typename List>
void Sort(List& list) {
  int n = static_cast<int>(list.GetSize());
  for (int i = 1; i < n; i++) {
    auto y = list.At(i);
    int j = i - 1;
    bool f = j >= 0 && list.At(j) > y;
    while (f) {
      list.At(j + 1) = list.At(j);
      j--;
      f = j >= 0 && list.At(j) > y;
    }
    list.At(j + 1) = y;
    PrintStep(list, i);
  }
}

// вернёт list.GetSize(), если не нашли
template <typename List>
size_t FindBySymbol(const List& list, char symbol) {
  size_t index = 0;
  for (auto* node = list.root.get(); node && node->data[0] != symbol; node = node->next.get()) {
    ++index;
  }
  return index;
}

int main() {
  std::setlocale(LC_ALL, ".65001");

  const std::array<int, 5> start = {1, 5, 3, 6, 7};
  const std::array<int, 3> extra = {8, 2, 4};
  size_t index = 0;

  std::cout << "Односвязный список\n";
  SingleList<int> single;
  single.Insert(0, start);
  Print("Исходный", single);

  single.PushFront(10);
  Print("1) В начало", single);

  single.PushBack(20);
  Print("2) В конец", single);

  single.InsertAt(2, 30);
  Print("3) По индексу 2", single);

  index = Find(single, 5);
  if (index < single.GetSize()) {
    single.InsertAt(index, 40);
  }
  Print("4) Перед 5", single);

  index = Find(single, 3);
  if (index < single.GetSize()) {
    single.InsertAt(index + 1, 50);
  }
  Print("5) После 3", single);

  single.EraseAt(1, 3);
  Print("6) Удалить 3 с индекса 1", single);

  single.Insert(1, extra);
  Print("7) Добавить 3 с индекса 1", single);

  Sort(single);
  Print("8) Сортировка", single);

  std::cout << "\nДвусвязный список\n";
  DoubleList<int> dbl;
  dbl.Insert(0, start);
  Print("Исходный", dbl);

  dbl.PushFront(10);
  Print("1) В начало", dbl);

  dbl.PushBack(20);
  Print("2) В конец", dbl);

  dbl.InsertAt(2, 30);
  Print("3) По индексу 2", dbl);

  index = Find(dbl, 5);
  if (index < dbl.GetSize()) {
    dbl.InsertAt(index, 40);
  }
  Print("4) Перед 5", dbl);

  index = Find(dbl, 3);
  if (index < dbl.GetSize()) {
    dbl.InsertAt(index + 1, 50);
  }
  Print("5) После 3", dbl);

  dbl.EraseAt(1, 3);
  Print("6) Удалить 3 с индекса 1", dbl);

  dbl.Insert(1, extra);
  Print("7) Добавить 3 с индекса 1", dbl);

  Sort(dbl);
  Print("8) Сортировка", dbl);

  std::cout << "\nВариант 13\n";
  const std::array<const char*, 5> words = {"apple", "banana", "cherry", "plum", "fig"};

  DoubleList<const char*> strings;
  strings.Insert(0, words);
  Print("Исходный", strings);

  strings.EraseAt(0, 2);
  Print("1) Удалить 2 первых", strings);

  index = FindBySymbol(strings, 'p');
  if (index < strings.GetSize()) {
    strings.InsertAt(index + 1, "orange");
  }
  Print("2) После элемента на 'p'", strings);
}