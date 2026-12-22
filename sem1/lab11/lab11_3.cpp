#include <array>
#include <clocale>
#include <iostream>
#include <span>

#include "Queue.h"

// печать с начала: каждый элемент уходит в конец, за полный круг порядок тот же
template <typename T>
void PrintItems(Queue<T>& queue) {
  for (size_t i = 0; i < queue.GetSize(); ++i) {
    std::cout << queue.Front() << ' ';
    queue.PushBack(queue.Front());
    queue.PopFront();
  }
}

template <typename T>
void Print(const char* title, Queue<T>& queue) {
  std::cout << title << ": ";
  PrintItems(queue);
  std::cout << '\n';
}

template <typename T>
void Insert(Queue<T>& queue, size_t index, std::span<const T> data) {
  size_t size = queue.GetSize();
  for (size_t i = 0; i <= size; ++i) {
    if (i == index) {
      for (size_t j = 0; j < data.size(); ++j) {
        queue.PushBack(data[j]);
      }
    }
    if (i < size) {
      queue.PushBack(queue.Front());
      queue.PopFront();
    }
  }
}

template <typename T>
void InsertAt(Queue<T>& queue, size_t index, const T& value) {
  Insert(queue, index, std::span<const T>(&value, 1));
}

template <typename T>
void EraseAt(Queue<T>& queue, size_t index, size_t count) {
  size_t size = queue.GetSize();
  for (size_t i = 0; i < size; ++i) {
    if (i < index || i >= index + count) {
      queue.PushBack(queue.Front());
    }
    queue.PopFront();
  }
}

// вернёт размер очереди, если не нашли
template <typename T>
size_t Find(Queue<T>& queue, const T& value) {
  size_t size = queue.GetSize();
  size_t index = size;
  for (size_t i = 0; i < size; ++i) {
    if (index == size && queue.Front() == value) {
      index = i;
    }
    queue.PushBack(queue.Front());
    queue.PopFront();
  }
  return index;
}

// сортировка вставками через вторую очередь
template <typename T>
void Sort(Queue<T>& queue) {
  Queue<T> sorted;
  while (!queue.Empty()) {
    T value = queue.Front();
    queue.PopFront();

    size_t index = 0;
    size_t size = sorted.GetSize();
    for (size_t i = 0; i < size; ++i) {
      if (sorted.Front() <= value) {
        ++index;
      }
      sorted.PushBack(sorted.Front());
      sorted.PopFront();
    }
    InsertAt(sorted, index, value);

    // отсортированная часть | оставшаяся
    std::cout << "  шаг: ";
    PrintItems(sorted);
    std::cout << "| ";
    PrintItems(queue);
    std::cout << '\n';
  }
  while (!sorted.Empty()) {
    queue.PushBack(sorted.Front());
    sorted.PopFront();
  }
}

// вернёт размер очереди, если не нашли
template <typename T>
size_t FindBySymbol(Queue<T>& queue, char symbol) {
  size_t size = queue.GetSize();
  size_t index = size;
  for (size_t i = 0; i < size; ++i) {
    if (index == size && queue.Front()[0] == symbol) {
      index = i;
    }
    queue.PushBack(queue.Front());
    queue.PopFront();
  }
  return index;
}

int main() {
  std::setlocale(LC_ALL, ".65001");

  const std::array<int, 5> start = {1, 5, 3, 6, 7};
  const std::array<int, 3> extra = {8, 2, 4};

  Queue<int> queue;
  Insert<int>(queue, 0, start);
  Print("Исходный", queue);

  InsertAt(queue, 0, 10);
  Print("1) В начало", queue);

  queue.PushBack(20);
  Print("2) В конец", queue);

  InsertAt(queue, 2, 30);
  Print("3) По индексу 2", queue);

  size_t index = Find(queue, 5);
  if (index < queue.GetSize()) {
    InsertAt(queue, index, 40);
  }
  Print("4) Перед 5", queue);

  index = Find(queue, 3);
  if (index < queue.GetSize()) {
    InsertAt(queue, index + 1, 50);
  }
  Print("5) После 3", queue);

  EraseAt(queue, 1, 3);
  Print("6) Удалить 3 с индекса 1", queue);

  Insert<int>(queue, 1, extra);
  Print("7) Добавить 3 с индекса 1", queue);

  Sort(queue);
  Print("8) Сортировка", queue);

  std::cout << "\nВариант 13\n";
  const std::array<const char*, 5> words = {"apple", "banana", "cherry", "plum", "fig"};

  Queue<const char*> strings;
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