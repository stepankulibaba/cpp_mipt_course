// Страж занимает принтер на время работы. Rename меняет его имя.
// При сбое сначала выводится released, а затем сообщение об ошибке.
// После catch программа проверяет флаг и выводит free.

#include <iostream>
#include <stdexcept>
#include <string>

struct Printer {
  std::string name;
  bool busy = false;
};

class PrinterGuard {
 public:
  explicit PrinterGuard(Printer& printer) : printer_(printer) {
    if (printer_.busy) {
      throw std::runtime_error("printer is busy");
    }
    std::cout << "acquired " << printer_.name << '\n';
    printer_.busy = true;
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  ~PrinterGuard() {
    printer_.busy = false;
    std::cout << "released " << printer_.name << '\n';
  }

  void use() const {
    if (printer_.busy) {
      std::cout << "using " << printer_.name << '\n';
    }
  }

  void rename(const std::string& name) { printer_.name = name; }

 private:
  Printer& printer_;
};

void show_status(const Printer& printer) {
  std::cout << (printer.busy ? "busy" : "free") << '\n';
}

int main() {
  Printer printer{"lab-printer"};
  {
    PrinterGuard guard(printer);
    guard.use();
  }
  show_status(printer);

  try {
    PrinterGuard guard(printer);
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  show_status(printer);
}
