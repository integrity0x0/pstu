#include <array>
#include <clocale>
#include <iostream>
#include <span>

#include "Stack.h"

// переложить count элементов (вершина from уходит на вершину to)
template <typename T>
void Move(Stack<T>& from, Stack<T>& to, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    to.Push(from.Head());
    from.Pop();
  }
}

// печать от вершины, стек после печати восстанавливается
template <typename T>
void PrintItems(Stack<T>& stack) {
  Stack<T> temp;
  while (!stack.Empty()) {
    std::cout << stack.Head() << ' ';
    Move(stack, temp, 1);
  }
  Move(temp, stack, temp.GetSize());
}

template <typename T>
void Print(const char* title, Stack<T>& stack) {
  std::cout << title << ": ";
  PrintItems(stack);
  std::cout << '\n';
}

// index считается от вершины
template <typename T>
void Insert(Stack<T>& stack, size_t index, std::span<const T> data) {
  Stack<T> temp;
  Move(stack, temp, index);
  for (size_t i = data.size(); i > 0; --i) {
    stack.Push(data[i - 1]);
  }
  Move(temp, stack, index);
}

template <typename T>
void InsertAt(Stack<T>& stack, size_t index, const T& value) {
  Insert(stack, index, std::span<const T>(&value, 1));
}

template <typename T>
void EraseAt(Stack<T>& stack, size_t index, size_t count) {
  Stack<T> temp;
  Move(stack, temp, index);
  for (size_t i = 0; i < count; ++i) {
    stack.Pop();
  }
  Move(temp, stack, index);
}

// вернёт размер стека, если не нашли
template <typename T>
size_t Find(Stack<T>& stack, const T& value) {
  Stack<T> temp;
  while (!stack.Empty() && stack.Head() != value) {
    Move(stack, temp, 1);
  }
  size_t index = temp.GetSize();
  Move(temp, stack, index);
  return index;
}

// сортировка вставками: на вершине sorted лежит наибольший
template <typename T>
void Sort(Stack<T>& stack) {
  Stack<T> sorted;
  while (!stack.Empty()) {
    T value = stack.Head();
    stack.Pop();

    Stack<T> greater;
    while (!sorted.Empty() && sorted.Head() > value) {
      Move(sorted, greater, 1);
    }
    sorted.Push(value);
    Move(greater, sorted, greater.GetSize());

    // отсортированная часть | оставшаяся
    Stack<T> reversed;
    Move(sorted, reversed, sorted.GetSize());
    std::cout << "  шаг: ";
    PrintItems(reversed);
    std::cout << "| ";
    PrintItems(stack);
    std::cout << '\n';
    Move(reversed, sorted, reversed.GetSize());
  }
  Move(sorted, stack, sorted.GetSize());
}

// вернёт размер стека, если не нашли
template <typename T>
size_t FindBySymbol(Stack<T>& stack, char symbol) {
  Stack<T> temp;
  while (!stack.Empty() && stack.Head()[0] != symbol) {
    Move(stack, temp, 1);
  }
  size_t index = temp.GetSize();
  Move(temp, stack, index);
  return index;
}

int main() {
  std::setlocale(LC_ALL, ".65001");

  const std::array<int, 5> start = {1, 5, 3, 6, 7};
  const std::array<int, 3> extra = {8, 2, 4};

  Stack<int> stack;
  Insert<int>(stack, 0, start);
  Print("Исходный", stack);

  stack.Push(10);
  Print("1) В начало", stack);

  InsertAt(stack, stack.GetSize(), 20);
  Print("2) В конец", stack);

  InsertAt(stack, 2, 30);
  Print("3) По индексу 2", stack);

  size_t index = Find(stack, 5);
  if (index < stack.GetSize()) {
    InsertAt(stack, index, 40);
  }
  Print("4) Перед 5", stack);

  index = Find(stack, 3);
  if (index < stack.GetSize()) {
    InsertAt(stack, index + 1, 50);
  }
  Print("5) После 3", stack);

  EraseAt(stack, 1, 3);
  Print("6) Удалить 3 с индекса 1", stack);

  Insert<int>(stack, 1, extra);
  Print("7) Добавить 3 с индекса 1", stack);

  Sort(stack);
  Print("8) Сортировка", stack);

  std::cout << "\nВариант 13\n";
  const std::array<const char*, 5> words = {"apple", "banana", "cherry", "plum", "fig"};

  Stack<const char*> strings;
  Insert<const char*>(strings, 0, words);
  Print("Исходный", strings);

  EraseAt(strings, 0, 2);
  Print("1) Удалить 2 первых", strings);

  index = FindBySymbol(strings, 'p');
  if (index < strings.GetSize()) {
    InsertAt<const char*>(strings, index + 1, "orange");
  }
  Print("2) После элемента на 'p'", strings);
}