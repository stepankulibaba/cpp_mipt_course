#pragma once

#include <cctype>
#include <istream>
#include <string>

template <typename T>
bool read_word(std::istream& input, T& value) {
  if (!(input >> value)) {
    return false;
  }
  return input.eof() || std::isspace(input.peek());
}

inline bool at_end(std::istream& input) {
  std::string extra;
  return !(input >> extra);
}
