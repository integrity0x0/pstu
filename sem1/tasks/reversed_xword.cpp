#include <string>
#include <iostream>

int main() {
  std::string word;

  std::getline(std::cin, word);

  if (word.size() > 5) {
    word.front() = 'X';
  } else {
    word.back() = 'X';
  }

  for (size_t i = word.size(); i-- > 0;) {
    std::cout << word[i];
  }

  std::cout << '\n';
}