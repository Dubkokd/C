/*
ресурс — лабораторный принтер (PrinterGuard, флаг acquired_ и счётчик active_count_)
своё расширение — метод rename(new_name) для смены имени активного ресурса без нарушения RAII
при исключении сначала печатается released lab-printer из деструктора, а потом error: simulated failure из catch и free
*/

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
 private:
  std::string name_;
  bool acquired_{false};
  static inline int active_count_{0};

  void release() noexcept {
    if (acquired_) {
      acquired_ = false;
      --active_count_;
      std::cout << "released " << name_ << '\n';
    }
  }

 public:
  explicit PrinterGuard(const std::string& name)
      : name_(name), acquired_(true) {
    ++active_count_;
    std::cout << "acquired " << name_ << '\n';
  }

  ~PrinterGuard() {
    release();
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(PrinterGuard&&) = delete;
  PrinterGuard& operator=(PrinterGuard&&) = delete;

  void use() const {
    if (acquired_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void rename(const std::string& new_name) {
    if (acquired_ && !new_name.empty()) {
      name_ = new_name;
    }
  }

  static bool isFree() noexcept {
    return active_count_ == 0;
  }

  static int activeCount() noexcept {
    return active_count_;
  }
};

int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
  }
  std::cout << (PrinterGuard::isFree() ? "free" : "busy") << '\n';

  try {
    PrinterGuard guard("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  std::cout << (PrinterGuard::isFree() ? "free" : "busy") << '\n';

  {
    PrinterGuard guard("lab-printer");
    guard.rename("backup-printer");
    guard.use();
  }
  std::cout << (PrinterGuard::isFree() ? "free" : "busy") << '\n';

  return 0;
}