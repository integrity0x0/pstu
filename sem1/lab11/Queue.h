#pragma once
#include <cstddef>
#include <utility>

#include "SingleList.h"

template <typename T>
struct Queue {
  void PushBack(T data) { list.PushBack(std::move(data)); }
  void PopFront() { list.PopFront(); }
  T& Front() { return list.Front(); }
  bool Empty() const { return list.Empty(); }
  size_t GetSize() const { return list.GetSize(); }

  SingleList<T> list;
};