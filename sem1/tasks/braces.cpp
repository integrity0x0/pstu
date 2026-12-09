#include <stdint.h>

#include <iostream>
#include <memory>

using namespace std;

template <typename T>
struct Stack {
  struct Node {
    int32_t data;
    unique_ptr<Node> next;

    Node(int32_t data, unique_ptr<Node> next = nullptr) : data(data), next(move(next)) {}
  };

  unique_ptr<Node> head;
  size_t size;

  void Push(T data) {
    auto newNode = make_unique<Node>(data, move(head));
    head = move(newNode);
    ++size;
  }

  void Pop() {
    if (!Empty()) {
      auto next = move(head->next);
      head = move(next);
      --size;
    }
  }

  T Front() const { return head->data; }

  size_t Size() const { return size; }

  bool Empty() const { return head == nullptr; }

  ~Stack() {
    while (head) {
      head = move(head->next);
    }
  }
};

int main() {
  string str;

  cin >> str;

  Stack<char> stack;

  bool ok = true;

  for (size_t i = 0; i < str.size() && ok; ++i) {
    switch (str[i]) {
      case '(':
      case '[':
        stack.Push(str[i]);
        break;
      case ')':
        if (stack.Empty() || stack.Front() != '(')
          ok = false;
        else
          stack.Pop();
        break;
      case ']':
        if (stack.Empty() || stack.Front() != '[')
          ok = false;
        else
          stack.Pop();
        break;
    }
  }

  if (ok && stack.Empty())
    cout << "Correct\n";
  else
    cout << "Incorrect\n";

  return 0;
}
