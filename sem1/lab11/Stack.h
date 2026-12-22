#pragma once

#include <cstddef>
#include <utility>

#include "SingleList.h"

template <typename T>
struct Stack {
  void Push(T data) { list.PushFront(std::move(data)); }
  void Pop() { list.PopFront(); }
  T& Head() { return list.Front(); }
  bool Empty() const { return list.Empty(); }
  size_t GetSize() const { return list.GetSize(); }

  SingleList<T> list;
};