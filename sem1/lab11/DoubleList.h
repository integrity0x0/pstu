#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <span>
#include <utility>

template <typename T>
struct DoubleList {
  struct Node {
    T data;
    std::unique_ptr<Node> next;  // владеет
    Node* prev = nullptr;        // только смотрит

    Node(T data) : data(std::move(data)) {}
  };

  ~DoubleList() { Clear(); }

  T& Front() {
    assert(root);
    return root->data;
  }

  T& Back() {
    assert(tail);
    return tail->data;
  }

  T& At(size_t index) { return NodeAt(index).data; }

  void PushFront(T data) {
    auto node = std::make_unique<Node>(std::move(data));
    if (root) {
      root->prev = node.get();
      node->next = std::move(root);
    } else {
      tail = node.get();
    }
    root = std::move(node);
    ++size;
  }

  void PushBack(T data) {
    auto node = std::make_unique<Node>(std::move(data));
    Node* newTail = node.get();
    node->prev = tail;
    if (tail) {
      tail->next = std::move(node);
    } else {
      root = std::move(node);
    }
    tail = newTail;
    ++size;
  }

  void PopFront() {
    assert(root);
    root = std::move(root->next);
    if (root) {
      root->prev = nullptr;
    } else {
      tail = nullptr;
    }
    --size;
  }

  void PopBack() {
    assert(tail);
    Node* prev = tail->prev;
    if (prev) {
      prev->next.reset();
    } else {
      root.reset();
    }
    tail = prev;
    --size;
  }

  void InsertAt(size_t index, T data) {
    assert(index <= size);
    if (index == 0) {
      PushFront(std::move(data));
    } else if (index == size) {
      PushBack(std::move(data));
    } else {
      Node& cur = NodeAt(index);
      Node* prev = cur.prev;
      auto node = std::make_unique<Node>(std::move(data));
      node->prev = prev;
      cur.prev = node.get();
      node->next = std::move(prev->next);
      prev->next = std::move(node);
      ++size;
    }
  }

  void Insert(size_t index, std::span<const T> data) {
    assert(index <= size);
    for (size_t i = 0; i < data.size(); ++i) {
      InsertAt(index + i, data[i]);
    }
  }

  // удаляет count элементов, начиная с index
  void EraseAt(size_t index, size_t count = 1) {
    assert(index <= size && count <= size - index);
    if (index == 0) {
      for (size_t i = 0; i < count; ++i) {
        PopFront();
      }
    } else {
      Node& prev = NodeAt(index - 1);
      for (size_t i = 0; i < count; ++i) {
        prev.next = std::move(prev.next->next);
        --size;
      }
      if (prev.next) {
        prev.next->prev = &prev;
      } else {
        tail = &prev;
      }
    }
  }

  void Clear() {
    while (!Empty()) {
      PopFront();
    }
  }

  Node& NodeAt(size_t index) {
    assert(index < size);
    Node* node = nullptr;
    if (index < size / 2) {
      node = root.get();
      for (size_t i = 0; i < index; ++i) {
        node = node->next.get();
      }
    } else {
      node = tail;
      for (size_t i = size - 1; i > index; --i) {
        node = node->prev;
      }
    }
    return *node;
  }

  bool Empty() const { return !root; }
  size_t GetSize() const { return size; }

  std::unique_ptr<Node> root;
  Node* tail = nullptr;
  size_t size = 0;
};