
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
// Односвязная очередь
// ============================================================

struct SinglyNode {
  int32_t data;
  SinglyNode* next;

  explicit SinglyNode(int32_t value) : data(value), next(nullptr) {}
};

struct SinglyQueue {
  SinglyNode* head = nullptr;
  SinglyNode* tail = nullptr;
  size_t size_ = 0;

  ~SinglyQueue() { Clear(); }

  // Добавление в конец очереди.
  void Push(int32_t value) {
    SinglyNode* node = new SinglyNode(value);

    if (tail) {
      tail->next = node;
    } else {
      head = node;
    }

    tail = node;
    ++size_;
  }

  // Удаление из начала очереди.
  bool Pop(int32_t& value) {
    if (!head) {
      return false;
    }

    SinglyNode* node = head;
    value = node->data;

    head = head->next;

    if (!head) {
      tail = nullptr;
    }

    delete node;
    --size_;

    return true;
  }

  // Получение первого элемента без удаления.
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
// Двусвязная очередь
// ============================================================

struct DoublyNode {
  int32_t data;
  DoublyNode* next;
  DoublyNode* prev;

  explicit DoublyNode(int32_t value) : data(value), next(nullptr), prev(nullptr) {}
};

struct DoublyQueue {
  DoublyNode* head = nullptr;
  DoublyNode* tail = nullptr;
  size_t size_ = 0;

  ~DoublyQueue() { Clear(); }

  // Добавление в конец очереди.
  void Push(int32_t value) {
    DoublyNode* node = new DoublyNode(value);

    node->prev = tail;

    if (tail) {
      tail->next = node;
    } else {
      head = node;
    }

    tail = node;
    ++size_;
  }

  // Удаление из начала очереди.
  bool Pop(int32_t& value) {
    if (!head) {
      return false;
    }

    DoublyNode* node = head;
    value = node->data;

    head = head->next;

    if (head) {
      head->prev = nullptr;
    } else {
      tail = nullptr;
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
// Общие функции
// ============================================================

// Вывод с сохранением исходного порядка.
// Каждый элемент извлекается и сразу добавляется в конец.
template <typename Queue>
static void Print(Queue& q) {
  const size_t count = q.Size();

  std::cout << "Size: " << count << '\n';

  int32_t value;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(value);

    std::cout << i << " : " << value << '\n';

    q.Push(value);
  }

  std::cout << "------\n";
}

static void PrintBoth(SinglyQueue& s, DoublyQueue& d) {
  std::cout << "--- Singly queue ---\n";
  Print(s);

  std::cout << "--- Doubly queue ---\n";
  Print(d);
}

template <typename Queue>
static void Fill(Queue& q) {
  q.Clear();

  for (int32_t value : values) {
    q.Push(value);
  }
}

static void Restore(SinglyQueue& s, DoublyQueue& d) {
  Fill(s);
  Fill(d);
}

// ============================================================
// Задание 2
// ============================================================

// Вставка элемента по индексу.
// Индекс 0 соответствует началу очереди.
template <typename Queue>
static bool Insert(Queue& q, size_t index, int32_t value) {
  const size_t count = q.Size();

  if (index > count) {
    return false;
  }

  int32_t current;

  // Обрабатываем ровно count исходных элементов.
  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    if (i == index) {
      q.Push(value);
    }

    q.Push(current);
  }

  // Вставка в конец.
  if (index == count) {
    q.Push(value);
  }

  return true;
}

// Добавление в начало.
// В самом интерфейсе очереди такой операции нет.
template <typename Queue>
static void PushFront(Queue& q, int32_t value) {
  Insert(q, 0, value);
}

// Добавление в конец.
// Это обычный Push.
template <typename Queue>
static void PushBack(Queue& q, int32_t value) {
  q.Push(value);
}

// ============================================================
// Задание 3
// ============================================================

// Вставка перед первым найденным элементом.
template <typename Queue>
static bool InsertBefore(Queue& q, int32_t target, int32_t value) {
  const size_t count = q.Size();
  bool inserted = false;

  int32_t current;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    if (!inserted && current == target) {
      q.Push(value);
      inserted = true;
    }

    q.Push(current);
  }

  return inserted;
}

// Вставка после первого найденного элемента.
template <typename Queue>
static bool InsertAfter(Queue& q, int32_t target, int32_t value) {
  const size_t count = q.Size();
  bool inserted = false;

  int32_t current;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    q.Push(current);

    if (!inserted && current == target) {
      q.Push(value);
      inserted = true;
    }
  }

  return inserted;
}

// ============================================================
// Задание 4
// ============================================================

// Удаление k элементов начиная с индекса index.
template <typename Queue>
static bool Erase(Queue& q, size_t index, size_t k = 1) {
  const size_t count = q.Size();

  if (index > count || k > count - index) {
    return false;
  }

  int32_t current;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    // Сохраняем только элементы вне удаляемого диапазона.
    if (i < index || i >= index + k) {
      q.Push(current);
    }
  }

  return true;
}

// Добавление k элементов из массива по заданному индексу.
template <typename Queue>
static bool InsertRange(Queue& q, size_t index, const int32_t* values, size_t k) {
  const size_t count = q.Size();

  if (index > count) {
    return false;
  }

  int32_t current;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    if (i == index) {
      for (size_t j = 0; j < k; ++j) {
        q.Push(values[j]);
      }
    }

    q.Push(current);
  }

  // Вставка в конец.
  if (index == count) {
    for (size_t j = 0; j < k; ++j) {
      q.Push(values[j]);
    }
  }

  return true;
}

// ============================================================
// Задание 6
// Сортировка вставками через дополнительную очередь.
// Порядок: по возрастанию от Head к Tail.
// ============================================================

// Вставка элемента в уже отсортированную очередь.
template <typename Queue>
static void InsertSorted(Queue& q, int32_t value) {
  const size_t count = q.Size();

  bool inserted = false;
  int32_t current;

  for (size_t i = 0; i < count; ++i) {
    q.Pop(current);

    // Находим первое значение, большее нового.
    if (!inserted && value < current) {
      q.Push(value);
      inserted = true;
    }

    q.Push(current);
  }

  // Если подходящей позиции не нашлось,
  // добавляем элемент в конец.
  if (!inserted) {
    q.Push(value);
  }
}

template <typename Queue>
static void InsertionSort(Queue& q) {
  Queue sorted;

  int32_t current;

  // Извлекаем элементы исходной очереди по одному.
  while (q.Pop(current)) {
    InsertSorted(sorted, current);
  }

  // Переносим результат обратно.
  while (sorted.Pop(current)) {
    q.Push(current);
  }
}

// ============================================================
// Main
// ============================================================

int main() {
  SinglyQueue s;
  DoublyQueue d;

  // ---------- Task 1 ----------

  Restore(s, d);

  std::cout << "===== Task 1: created queues =====\n";
  PrintBoth(s, d);

  // ---------- Task 2 ----------

  std::cout << "\n===== Task 2: PushFront(100) =====\n";

  PushFront(s, 100);
  PushFront(d, 100);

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

  std::cout << "\n===== Task 3: queues restored =====\n";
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

  std::cout << "\n===== Task 4: queues restored =====\n";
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

  std::cout << "\n===== Task 6: queues restored =====\n";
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
