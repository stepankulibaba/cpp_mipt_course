// PairValue требует, чтобы значения можно было печатать и сравнивать.
// Например std::vector<int> нельзя вывести через <<, поэтому он не подходит.
// Метод has_key ищет совпадение по первому полю пары.

#include <concepts>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "input.h"

template <typename T>
concept PairValue = std::equality_comparable<T> &&
    requires(std::ostream& out, const T& value) { out << value; };

template <PairValue First, PairValue Second>
struct Pair {
  First first;
  Second second;

  Pair(First key, Second value)
      : first(std::move(key)), second(std::move(value)) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  bool has_key(const First& key) const { return first == key; }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }
};

template <PairValue First, PairValue Second>
void print_journal(const std::vector<Pair<First, Second>>& journal) {
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << journal[i];
  }
  std::cout << '\n';
}

template <PairValue First, PairValue Second>
bool run_command(const std::string& command, std::istream& input,
                 std::vector<Pair<First, Second>>& journal) {
  if (command == "put") {
    First key;
    Second value;
    if (!read_word(input, key) || !read_word(input, value) || !at_end(input)) {
      return false;
    }
    journal.emplace_back(std::move(key), std::move(value));
    return true;
  }

  if (command == "print" && at_end(input)) {
    print_journal(journal);
    return true;
  }

  if (command == "eq") {
    int i, j;
    if (!read_word(input, i) || !read_word(input, j) || !at_end(input)) {
      return false;
    }
    const auto size = std::ssize(journal);
    if (i < 0 || i >= size || j < 0 || j >= size) {
      return false;
    }
    std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << '\n';
    return true;
  }
  return false;
}

bool find_room(std::istream& input,
               const std::vector<Pair<std::string, int>>& rooms) {
  std::string name;
  if (!(input >> name) || !at_end(input)) {
    return false;
  }
  for (const auto& room : rooms) {
    if (room.has_key(name)) {
      std::cout << room << '\n';
      return true;
    }
  }
  return false;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command, journal;
    input >> command;
    if (command == "quit" && at_end(input)) {
      break;
    }

    input >> journal;
    bool ok = false;
    if (journal == "room" && command == "find") {
      ok = find_room(input, rooms);
    } else if (journal == "room") {
      ok = run_command(command, input, rooms);
    } else if (journal == "course") {
      ok = run_command(command, input, courses);
    }
    if (!ok) {
      std::cout << "error\n";
    }
  }
}
