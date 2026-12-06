// Оба оператора присваивания меняют буферы через swap. Первый создаёт
// временную копию, второй переносит буфер. При move a a текст сохраняется.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "input.h"

class Draft {
 public:
  Draft() = default;
  ~Draft() { delete[] data_; }

  Draft(const Draft& other) : size_(other.size_), capacity_(other.size_) {
    if (size_ > 0) {
      data_ = new char[capacity_];
      std::copy_n(other.data_, size_, data_);
    }
  }

  Draft(Draft&& other) noexcept { swap(other); }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft moved(std::move(other));
    swap(moved);
    return *this;
  }

  void clear() { size_ = 0; }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }
    if (text.size() > std::numeric_limits<std::size_t>::max() - size_) {
      throw std::length_error("draft too long");
    }
    const std::size_t new_size = size_ + text.size();
    if (new_size > capacity_) {
      reserve(std::max(new_size, capacity_ * 2));
    }
    std::copy(text.begin(), text.end(), data_ + size_);
    size_ = new_size;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out.write(draft.data_, draft.size_);
  }

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void reserve(std::size_t capacity) {
    char* buffer = new char[capacity];
    if (size_ > 0) {
      std::copy_n(data_, size_, buffer);
    }
    delete[] data_;
    data_ = buffer;
    capacity_ = capacity;
  }
};

bool run_command(const std::string& command, std::istream& input,
                 std::map<std::string, Draft>& drafts) {
  std::string name;
  if (!(input >> name)) {
    return false;
  }

  if (command == "new" && at_end(input)) {
    drafts[name].clear();
    return true;
  }

  if (!drafts.contains(name)) {
    return false;
  }
  Draft& draft = drafts.at(name);

  if (command == "show" && at_end(input)) {
    std::cout << draft << '\n';
    return true;
  }

  if (command == "append") {
    std::string text;
    if (!(input >> text) || !at_end(input)) {
      return false;
    }
    draft.append(text);
    return true;
  }

  if (command != "copy" && command != "move") {
    return false;
  }
  std::string source_name;
  if (!(input >> source_name) || !at_end(input) ||
      !drafts.contains(source_name)) {
    return false;
  }
  Draft& source = drafts.at(source_name);
  if (command == "copy") {
    draft = source;
  } else {
    draft = std::move(source);
  }
  return true;
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit" && at_end(input)) {
      break;
    }
    if (!run_command(command, input, drafts)) {
      std::cout << "error\n";
    }
  }
}
