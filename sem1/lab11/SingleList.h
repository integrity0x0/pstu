#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <span>
#include <utility>

template <typename T>
struct SingleList {
  struct Node {
    T data;
    std::unique_ptr<Node> next;

    Node(T data, std::unique_ptr<Node> next = nullptr)
        : data(std::move(data)), next(std::move(next)) {}
  };

  ~SingleList() { Clear(); }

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
    root = std::make_unique<Node>(std::move(data), std::move(root));
    if (!tail) {
      tail = root.get();
    }
    ++size;
  }

  void PushBack(T data) {
    auto node = std::make_unique<Node>(std::move(data));
    Node* newTail = node.get();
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
    if (!root) {
      tail = nullptr;
    }
    --size;
  }

  void PopBack() {
    assert(root);
    EraseAt(size - 1);
  }

  void InsertAt(size_t index, T data) {
    assert(index <= size);
    if (index == 0) {
      PushFront(std::move(data));
    } else if (index == size) {
      PushBack(std::move(data));
    } else {
      Node& prev = NodeAt(index - 1);
      prev.next = std::make_unique<Node>(std::move(data), std::move(prev.next));
      ++size;
    }
  }

  void Insert(size_t index, std::span<const T> data) {
    assert(index <= size);
    for (size_t i = 0; i < data.size(); ++i) {
      InsertAt(index + i, data[i]);
    }
  }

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
      if (!prev.next) {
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
    Node* node = root.get();
    for (size_t i = 0; i < index; ++i) {
      node = node->next.get();
    }
    return *node;
  }

  bool Empty() const { return !root; }
  size_t GetSize() const { return size; }

  std::unique_ptr<Node> root;
  Node* tail = nullptr;
  size_t size = 0;
};
