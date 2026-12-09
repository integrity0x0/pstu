
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>

constexpr size_t kNpos = SIZE_MAX;

constexpr size_t kSize = 8;
constexpr std::array<int32_t, kSize> values = {1, 6, 2, 7, 5, 4, 1, 0};

constexpr size_t kIndex = 2;
constexpr size_t kK = 3;
constexpr std::array<int32_t, kK> kNewValues = {10, 20, 30};

// ============================================================
// Односвязный стек
// ============================================================

struct SinglyNode {
  int32_t data;
  SinglyNode* next;

  explicit SinglyNode(int32_t value) : data(value), next(nullptr) {}
};

struct SinglyStack {
  SinglyNode* head = nullptr;
  size_t size_ = 0;

  ~SinglyStack() { Clear(); }

  void Push(int32_t value) {
    SinglyNode* node = new SinglyNode(value);
    node->next = head;
    head = node;
    ++size_;
  }

  bool Pop(int32_t& value) {
    if (!head) {
      return false;
    }

    SinglyNode* node = head;
    value = node->data;
    head = node->next;

    delete node;
    --size_;

    return true;
  }

  bool Head(int32_t& value) const {
    if (!head) {
      return false;
    }

    value = head->data;
    return true;
  }

  size_t Size() const { return size_; }

  bool Empty() const { return size_ == 0; }

  void Clear() {
    int32_t value;
    while (Pop(value)) {
    }
  }
};

// ============================================================
// Двусвязный стек
// ============================================================

struct DoublyNode {
  int32_t data;
  DoublyNode* next;
  DoublyNode* prev;

  explicit DoublyNode(int32_t value) : data(value), next(nullptr), prev(nullptr) {}
};

struct DoublyStack {
  DoublyNode* head = nullptr;
  size_t size_ = 0;

  ~DoublyStack() { Clear(); }

  void Push(int32_t value) {
    DoublyNode* node = new DoublyNode(value);

    node->next = head;

    if (head) {
      head->prev = node;
    }

    head = node;
    ++size_;
  }

  bool Pop(int32_t& value) {
    if (!head) {
      return false;
    }

    DoublyNode* node = head;
    value = node->data;

    head = node->next;

    if (head) {
      head->prev = nullptr;
    }

    delete node;
    --size_;

    return true;
  }

  bool Head(int32_t& value) const {
    if (!head) {
      return false;
    }

    value = head->data;
    return true;
  }

  size_t Size() const { return size_; }

  bool Empty() const { return size_ == 0; }

  void Clear() {
    int32_t value;
    while (Pop(value)) {
    }
  }
};

// ============================================================
// Общие алгоритмы для обоих стеков
// ============================================================

// Вывод содержимого с восстановлением исходного порядка.
template <typename Stack>
static void Print(Stack& s) {
  Stack temp;

  std::cout << "Size: " << s.Size() << '\n';

  int32_t value;
  size_t i = 0;

  while (s.Pop(value)) {
    std::cout << i++ << " : " << value << '\n';
    temp.Push(value);
  }

  while (temp.Pop(value)) {
    s.Push(value);
  }

  std::cout << "------\n";
}

template <typename Stack>
static void PrintBoth(Stack& s, Stack& d) {
  if constexpr (std::is_same_v<Stack, SinglyStack>) {
    std::cout << "--- Singly stack ---\n";
  } else {
    std::cout << "--- Doubly stack ---\n";
  }

  Print(s);
  Print(d);
}

// Заполнение стека.
template <typename Stack>
static void Fill(Stack& s) {
  s.Clear();

  for (int32_t value : values) {
    s.Push(value);
  }
}

template <typename Stack>
static void Restore(Stack& s, Stack& d) {
  Fill(s);
  Fill(d);
}

// ============================================================
// Задание 2
// ============================================================

// Добавление элемента в основание стека.
template <typename Stack>
static void PushBack(Stack& s, int32_t value) {
  Stack temp;

  int32_t current;

  while (s.Pop(current)) {
    temp.Push(current);
  }

  s.Push(value);

  while (temp.Pop(current)) {
    s.Push(current);
  }
}

// Вставка элемента по индексу.
// Индекс 0 соответствует вершине.
template <typename Stack>
static bool Insert(Stack& s, size_t index, int32_t value) {
  if (index > s.Size()) {
    return false;
  }

  Stack temp;
  int32_t current;

  for (size_t i = 0; i < index; ++i) {
    s.Pop(current);
    temp.Push(current);
  }

  s.Push(value);

  while (temp.Pop(current)) {
    s.Push(current);
  }

  return true;
}

// ============================================================
// Задание 3
// ============================================================

// Вставка перед первым найденным элементом.
// Перед = ближе к вершине стека.
template <typename Stack>
static bool InsertBefore(Stack& s, int32_t target, int32_t value) {
  Stack temp;
  int32_t current;

  while (s.Head(current) && current != target) {
    s.Pop(current);
    temp.Push(current);
  }

  if (s.Empty()) {
    while (temp.Pop(current)) {
      s.Push(current);
    }

    return false;
  }

  s.Push(value);

  while (temp.Pop(current)) {
    s.Push(current);
  }

  return true;
}

// Вставка после первого найденного элемента.
// После = дальше от вершины стека.
template <typename Stack>
static bool InsertAfter(Stack& s, int32_t target, int32_t value) {
  Stack temp;
  int32_t current;

  while (s.Head(current) && current != target) {
    s.Pop(current);
    temp.Push(current);
  }

  if (s.Empty()) {
    while (temp.Pop(current)) {
      s.Push(current);
    }

    return false;
  }

  // Временно убираем сам найденный элемент.
  s.Pop(current);
  temp.Push(current);

  // Вставляем новый элемент под target.
  s.Push(value);

  // Возвращаем target и остальные элементы.
  while (temp.Pop(current)) {
    s.Push(current);
  }

  return true;
}

// ============================================================
// Задание 4
// ============================================================

// Удаление k элементов начиная с индекса index.
template <typename Stack>
static bool Erase(Stack& s, size_t index, size_t k = 1) {
  if (index > s.Size() || k > s.Size() - index) {
    return false;
  }

  Stack temp;
  int32_t current;

  // Временно убираем элементы до нужного индекса.
  for (size_t i = 0; i < index; ++i) {
    s.Pop(current);
    temp.Push(current);
  }

  // Удаляем k элементов.
  for (size_t i = 0; i < k; ++i) {
    s.Pop(current);
  }

  // Восстанавливаем верхнюю часть стека.
  while (temp.Pop(current)) {
    s.Push(current);
  }

  return true;
}

// Добавление k элементов из массива начиная с индекса index.
template <typename Stack>
static bool InsertRange(Stack& s, size_t index, const int32_t* values, size_t k) {
  if (index > s.Size()) {
    return false;
  }

  Stack temp;
  int32_t current;

  for (size_t i = 0; i < index; ++i) {
    s.Pop(current);
    temp.Push(current);
  }

  // Обратный порядок необходим, чтобы после Push
  // элементы массива оказались в исходном порядке.
  for (size_t i = k; i > 0; --i) {
    s.Push(values[i - 1]);
  }

  while (temp.Pop(current)) {
    s.Push(current);
  }

  return true;
}

// ============================================================
// Задание 6
// Сортировка вставками через дополнительный стек.
//
// Результат: от меньшего к большему при просмотре
// от вершины к основанию.
// ============================================================

template <typename Stack>
static void InsertionSort(Stack& s) {
  Stack sorted;

  int32_t current;
  int32_t top;

  while (s.Pop(current)) {
    // Освобождаем место для вставки.
    while (sorted.Head(top) && top > current) {
      sorted.Pop(top);
      s.Push(top);
    }

    sorted.Push(current);
  }

  // Переносим отсортированные элементы обратно.
  while (sorted.Pop(current)) {
    s.Push(current);
  }
}

// ============================================================
// Main
// ============================================================

int main() {
  SinglyStack s;
  DoublyStack d;

  // ---------- Task 1 ----------

  Restore(s, d);

  std::cout << "===== Task 1: created stacks =====\n";
  PrintBoth(s, d);

  // ---------- Task 2 ----------

  std::cout << "\n===== Task 2: Push(100) =====\n";

  s.Push(100);
  d.Push(100);

  PrintBoth(s, d);

  std::cout << "\n===== Task 2: PushBack(200) =====\n";

  PushBack(s, 200);
  PushBack(d, 200);

  PrintBoth(s, d);

  std::cout << "\n===== Task 2: Insert(3, 300) =====\n";

  Insert(s, 3, 300);
  Insert(d, 3, 300);

  PrintBoth(s, d);

  // ---------- Task 3 ----------

  Restore(s, d);

  std::cout << "\n===== Task 3: stacks restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 3: InsertBefore(7, 70) =====\n";

  InsertBefore(s, 7, 70);
  InsertBefore(d, 7, 70);

  PrintBoth(s, d);

  std::cout << "\n===== Task 3: InsertAfter(7, 71) =====\n";

  InsertAfter(s, 7, 71);
  InsertAfter(d, 7, 71);

  PrintBoth(s, d);

  // ---------- Task 4 ----------

  Restore(s, d);

  std::cout << "\n===== Task 4: stacks restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 4: Erase(" << kIndex << ", " << kK << ") =====\n";

  Erase(s, kIndex, kK);
  Erase(d, kIndex, kK);

  PrintBoth(s, d);

  std::cout << "\n===== Task 4: InsertRange(" << kIndex << ", " << kK << " elements) =====\n";

  InsertRange(s, kIndex, kNewValues.data(), kK);
  InsertRange(d, kIndex, kNewValues.data(), kK);

  PrintBoth(s, d);

  // ---------- Task 6 ----------

  Restore(s, d);

  std::cout << "\n===== Task 6: stacks restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 6: insertion sort =====\n";

  InsertionSort(s);
  InsertionSort(d);

  PrintBoth(s, d);

  // ---------- Task 7 ----------

  std::cout << "\n===== Task 7: Clear() =====\n";

  s.Clear();
  d.Clear();

  PrintBoth(s, d);

  return 0;
}
