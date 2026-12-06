// Команда min_priority k оставляет заявки с приоритетом не ниже k.

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "input.h"

struct Request {
  int id;
  int course;
  int priority;
};

struct IsCourse {
  int course;

  bool operator()(const Request& request) const {
    return request.course == course;
  }
};

void filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& keep) {
  std::erase_if(requests, [&keep](const Request& request) {
    return !keep(request);
  });
}

void sort_by_priority(std::vector<Request>& requests) {
  std::stable_sort(requests.begin(), requests.end(),
                   [](const Request& a, const Request& b) {
                     return a.priority > b.priority;
                   });
}

bool read_request(std::istream& input, Request& request) {
  return read_word(input, request.id) && read_word(input, request.course) &&
         read_word(input, request.priority) && at_end(input);
}

void print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)";
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    const auto& request = requests[i];
    std::cout << request.id << ':' << request.course << ':' << request.priority;
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;

    Request request;
    int course, minimum;
    if (command == "quit" && at_end(input)) {
      break;
    } else if (command == "add" && read_request(input, request)) {
      requests.push_back(request);
    } else if (command == "print" && at_end(input)) {
      print(requests);
    } else if (command == "filter_course" && read_word(input, course) &&
               at_end(input)) {
      filter(requests, IsCourse{course});
    } else if (command == "min_priority" && read_word(input, minimum) &&
               at_end(input)) {
      filter(requests, [minimum](const Request& item) {
        return item.priority >= minimum;
      });
    } else if (command == "sort_priority" && at_end(input)) {
      sort_by_priority(requests);
    } else {
      std::cout << "error\n";
    }
  }
}
