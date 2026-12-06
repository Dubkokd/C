/*
copy-and-swap — в operator=(const Draft& other) через Draft copy(other) и swap(copy)
move-and-swap — в operator=(Draft&& other) через Draft temp(std::move(other)) и swap(temp)
move a a — из-за проверки this != &other содержимое остаётся прежним, дальнейший append работает
*/

#include <cstddef>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
 private:
  char* data_{nullptr};
  std::size_t size_{0};
  std::size_t capacity_{0};

 public:
  Draft() = default;

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other)
      : data_(nullptr), size_(other.size_), capacity_(0) {
    if (other.size_ > 0 && other.data_ != nullptr) {
      capacity_ = other.size_ + 1;
      data_ = new char[capacity_];
      std::memcpy(data_, other.data_, size_ + 1);
    } else {
      size_ = 0;
    }
  }

  Draft& operator=(const Draft& other) {
    if (this != &other) {
      Draft copy(other);
      swap(copy);
    }
    return *this;
  }

  Draft(Draft&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const char* s) {
    if (s == nullptr) {
      return;
    }
    std::size_t add_len = std::strlen(s);
    if (add_len == 0) {
      return;
    }
    std::size_t new_size = size_ + add_len;
    if (new_size + 1 > capacity_) {
      std::size_t new_cap = (capacity_ == 0) ? 16 : capacity_ * 2;
      while (new_cap < new_size + 1) {
        new_cap *= 2;
      }
      char* new_data = new char[new_cap];
      if (data_ != nullptr && size_ > 0) {
        std::memcpy(new_data, data_, size_);
      }
      delete[] data_;
      data_ = new_data;
      capacity_ = new_cap;
    }
    std::memcpy(data_ + size_, s, add_len + 1);
    size_ = new_size;
  }

  void append(const std::string& s) {
    append(s.c_str());
  }

  void clear() noexcept {
    size_ = 0;
    if (data_ != nullptr) {
      data_[0] = '\0';
    }
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size_ == 0 || d.data_ == nullptr) {
      return os << "(empty)";
    }
    return os << d.data_;
  }
};

bool hasExtraArgs(std::istringstream& iss) {
  std::string extra;
  return static_cast<bool>(iss >> extra);
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
      continue;
    }

    if (cmd == "quit") {
      if (hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      break;
    } else if (cmd == "new") {
      std::string name;
      if (!(iss >> name) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      drafts[name] = Draft();
    } else if (cmd == "append") {
      std::string name;
      std::string text;
      if (!(iss >> name >> text) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      auto it = drafts.find(name);
      if (it == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      it->second.append(text);
    } else if (cmd == "copy") {
      std::string dst;
      std::string src;
      if (!(iss >> dst >> src) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      auto it_dst = drafts.find(dst);
      auto it_src = drafts.find(src);
      if (it_dst == drafts.end() || it_src == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      it_dst->second = it_src->second;
    } else if (cmd == "move") {
      std::string dst;
      std::string src;
      if (!(iss >> dst >> src) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      auto it_dst = drafts.find(dst);
      auto it_src = drafts.find(src);
      if (it_dst == drafts.end() || it_src == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      it_dst->second = std::move(it_src->second);
    } else if (cmd == "show") {
      std::string name;
      if (!(iss >> name) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      auto it = drafts.find(name);
      if (it == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      std::cout << it->second << '\n';
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}