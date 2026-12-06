// Команда best показывает первую запись с самым высоким баллом.

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "input.h"

struct LabError : std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct ParseError : LabError {
  using LabError::LabError;
};

struct RangeError : LabError {
  using LabError::LabError;
};

struct StateError : LabError {
  using LabError::LabError;
};

struct Entry {
  int id;
  int score;
};

std::ostream& operator<<(std::ostream& out, const Entry& entry) {
  return out << entry.id << ':' << entry.score;
}

void add(std::vector<Entry>& journal, std::istream& input) {
  Entry entry;
  if (!read_word(input, entry.id) || !read_word(input, entry.score) ||
      !at_end(input)) {
    throw ParseError("invalid arguments");
  }
  if (entry.score < 0 || entry.score > 10) {
    throw RangeError("score out of range");
  }
  journal.push_back(entry);
}

void undo(std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void list(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)";
  }
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << journal[i];
  }
  std::cout << '\n';
}

Entry best(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("empty journal");
  }
  Entry best_entry = journal.front();
  for (const Entry& entry : journal) {
    if (entry.score > best_entry.score) {
      best_entry = entry;
    }
  }
  return best_entry;
}

int main() {
  std::vector<Entry> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;

    try {
      if (command == "add") {
        add(journal, input);
      } else if (!at_end(input)) {
        throw ParseError("invalid arguments");
      } else if (command == "undo") {
        undo(journal);
      } else if (command == "list") {
        list(journal);
      } else if (command == "best") {
        std::cout << best(journal) << '\n';
      } else if (command == "stop") {
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
