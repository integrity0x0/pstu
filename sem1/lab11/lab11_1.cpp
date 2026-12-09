#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>

constexpr size_t kNpos = SIZE_MAX;

constexpr size_t kSize = 8;
constexpr std::array<int32_t, kSize> values = {1, 6, 2, 7, 5, 4, 1, 0};

constexpr size_t kIndex = 2;  // с какого индекса работаем в задании 4
constexpr size_t kK = 3;      // сколько элементов удаляем / добавляем
constexpr std::array<int32_t, kK> kNewValues = {10, 20, 30};

struct SinglyNode {
  int32_t data;
  SinglyNode* next;

  SinglyNode(int32_t value) : data(value), next(nullptr) {}
};

struct SinglyList {
  SinglyNode* head = nullptr;
  size_t size = 0;

  ~SinglyList() { Clear(); }

  bool Insert(size_t index, int32_t value) {
    if (index > size) {
      return false;
    }

    SinglyNode* node = new SinglyNode(value);
    if (index == 0) {
      node->next = head;
      head = node;
    } else {
      SinglyNode* prev = head;
      for (size_t i = 1; i < index; ++i) {
        prev = prev->next;
      }
      node->next = prev->next;
      prev->next = node;
    }
    ++size;
    return true;
  }

  void PushFront(int32_t value) { Insert(0, value); }
  void PushBack(int32_t value) { Insert(size, value); }

  size_t Find(int32_t value) const {
    size_t i = 0;
    for (const SinglyNode* n = head; n; n = n->next, ++i) {
      if (n->data == value) {
        return i;
      }
    }
    return kNpos;
  }

  bool InsertBefore(int32_t target, int32_t value) {
    size_t i = Find(target);
    if (i == kNpos) {
      return false;
    }
    return Insert(i, value);
  }

  bool InsertAfter(int32_t target, int32_t value) {
    size_t i = Find(target);
    if (i == kNpos) {
      return false;
    }
    return Insert(i + 1, value);
  }

  bool Erase(size_t index, size_t k = 1) {
    if (index > size || k > size - index) {
      return false;
    }

    if (!k) {
      return true;
    }

    SinglyNode* prev = nullptr;
    SinglyNode* cur = head;
    for (size_t i = 0; i < index; ++i) {
      prev = cur;
      cur = cur->next;
    }

    for (size_t i = 0; i < k; ++i) {
      SinglyNode* next = cur->next;
      delete cur;
      cur = next;
    }

    if (prev) {
      prev->next = cur;
    } else {
      head = cur;
    }

    size -= k;
    return true;
  }

  void Clear() {
    while (head) {
      SinglyNode* next = head->next;
      delete head;
      head = next;
    }
    size = 0;
  }
};

struct DoublyNode {
  int32_t data;
  DoublyNode* next;
  DoublyNode* prev;

  DoublyNode(int32_t value) : data(value), next(nullptr), prev(nullptr) {}
};

struct DoublyList {
  DoublyNode* head = nullptr;
  DoublyNode* tail = nullptr;
  size_t size = 0;

  ~DoublyList() { Clear(); }

  bool Insert(size_t index, int32_t value) {
    if (index > size) {
      return false;
    }

    DoublyNode* node = new DoublyNode(value);

    if (index == 0) {
      node->next = head;
      if (head) {
        head->prev = node;
      } else {
        tail = node;
      }
      head = node;
    } else if (index == size) {
      node->prev = tail;
      tail->next = node;
      tail = node;
    } else {
      DoublyNode* cur = head;
      for (size_t i = 0; i < index; ++i) {
        cur = cur->next;
      }

      node->prev = cur->prev;
      node->next = cur;
      cur->prev->next = node;
      cur->prev = node;
    }

    ++size;
    return true;
  }

  void PushFront(int32_t value) { Insert(0, value); }
  void PushBack(int32_t value) { Insert(size, value); }

  size_t Find(int32_t value) const {
    size_t i = 0;
    for (const DoublyNode* n = head; n; n = n->next, ++i) {
      if (n->data == value) {
        return i;
      }
    }
    return kNpos;
  }

  bool InsertBefore(int32_t target, int32_t value) {
    size_t i = Find(target);
    if (i == kNpos) {
      return false;
    }
    return Insert(i, value);
  }

  bool InsertAfter(int32_t target, int32_t value) {
    size_t i = Find(target);
    if (i == kNpos) {
      return false;
    }
    return Insert(i + 1, value);
  }

  bool Erase(size_t index, size_t k = 1) {
    if (index > size || k > size - index) {
      return false;
    }

    if (!k) {
      return true;
    }

    DoublyNode* cur = head;
    for (size_t i = 0; i < index; ++i) {
      cur = cur->next;
    }
    DoublyNode* prev = cur->prev;

    for (size_t i = 0; i < k; ++i) {
      DoublyNode* next = cur->next;
      delete cur;
      cur = next;
    }

    if (prev) {
      prev->next = cur;
    } else {
      head = cur;
    }

    if (cur) {
      cur->prev = prev;
    } else {
      tail = prev;
    }

    size -= k;
    return true;
  }

  void Clear() {
    while (head) {
      DoublyNode* next = head->next;
      delete head;
      head = next;
    }
    tail = nullptr;
    size = 0;
  }
};

// ---------- Шаблонные функции для обоих списков ----------

template <typename List>
static void Print(const List& l) {
  if constexpr (std::is_same_v<List, SinglyList>) {
    std::cout << "--- Singly list (size " << l.size << ") ---\n";
  } else if constexpr (std::is_same_v<List, DoublyList>) {
    std::cout << "--- Doubly list (size " << l.size << ") ---\n";
  }

  const auto* n = l.head;
  size_t i = 0;
  while (n) {
    std::cout << i << " : " << n->data << '\n';
    n = n->next;
    ++i;
  }
  std::cout << "------\n";
}

template <typename List>
static void Fill(List& l) {
  l.Clear();
  for (int32_t v : values) {
    l.PushBack(v);
  }
}

// Вставка k элементов из массива, начиная с индекса index
template <typename List>
static bool InsertRange(List& l, size_t index, const int32_t* vals, size_t k) {
  if (index > l.size) {
    return false;
  }
  for (size_t i = 0; i < k; ++i) {
    l.Insert(index + i, vals[i]);
  }
  return true;
}

// Сортировка вставками по возрастанию: переносим узлы по одному в новый отсортированный список
template <typename List>
static void InsertionSort(List& l) {
  using Node = std::remove_pointer_t<decltype(l.head)>;

  Node* sorted = nullptr;
  Node* cur = l.head;
  while (cur) {
    Node* nxt = cur->next;  // запоминаем следующий, т.к. cur->next сейчас перепишем
    if (!sorted || cur->data < sorted->data) {
      cur->next = sorted;  // вставка в начало
      sorted = cur;
    } else {
      Node* p = sorted;  // ищем последний узел, после которого cur встаёт
      while (p->next && p->next->data <= cur->data) {
        p = p->next;
      }
      cur->next = p->next;
      p->next = cur;
    }
    cur = nxt;
  }
  l.head = sorted;

  // для двусвязного next уже правильный, prev и tail восстанавливаем одним проходом
  if constexpr (std::is_same_v<List, DoublyList>) {
    Node* prev = nullptr;
    for (Node* n = l.head; n; n = n->next) {
      n->prev = prev;
      prev = n;
    }
    l.tail = prev;
  }
}

// ---------- Вспомогательное для main ----------

static void PrintBoth(const SinglyList& s, const DoublyList& d) {
  Print(s);
  Print(d);
}

static void Restore(SinglyList& s, DoublyList& d) {
  Fill(s);
  Fill(d);
}

int main() {
  SinglyList s;
  DoublyList d;

  // ---------- Task 1 ----------
  Restore(s, d);
  std::cout << "===== Task 1: created lists =====\n";
  PrintBoth(s, d);

  // ---------- Task 2 ----------
  std::cout << "\n===== Task 2: PushFront(100) =====\n";
  s.PushFront(100);
  d.PushFront(100);
  PrintBoth(s, d);

  std::cout << "\n===== Task 2: PushBack(200) =====\n";
  s.PushBack(200);
  d.PushBack(200);
  PrintBoth(s, d);

  std::cout << "\n===== Task 2: Insert(3, 300) =====\n";
  s.Insert(3, 300);
  d.Insert(3, 300);
  PrintBoth(s, d);

  // ---------- Task 3 ----------
  Restore(s, d);
  std::cout << "\n===== Task 3: lists restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 3: InsertBefore(7, 70) =====\n";
  s.InsertBefore(7, 70);
  d.InsertBefore(7, 70);
  PrintBoth(s, d);

  std::cout << "\n===== Task 3: InsertAfter(7, 71) =====\n";
  s.InsertAfter(7, 71);
  d.InsertAfter(7, 71);
  PrintBoth(s, d);

  // ---------- Task 4 ----------
  Restore(s, d);
  std::cout << "\n===== Task 4: lists restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 4: Erase(" << kIndex << ", " << kK << ") =====\n";
  s.Erase(kIndex, kK);
  d.Erase(kIndex, kK);
  PrintBoth(s, d);

  std::cout << "\n===== Task 4: InsertRange(" << kIndex << ", " << kK << " elements) =====\n";
  InsertRange(s, kIndex, kNewValues.data(), kK);
  InsertRange(d, kIndex, kNewValues.data(), kK);
  PrintBoth(s, d);

  // ---------- Task 6 ----------
  Restore(s, d);
  std::cout << "\n===== Task 6: lists restored =====\n";
  PrintBoth(s, d);

  std::cout << "\n===== Task 6: insertion sort (ascending) =====\n";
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