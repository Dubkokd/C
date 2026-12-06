/*
ограничения типов — концепты Printable (вывод в std::ostream), Equatable (сравнение ==) и PairElement = Printable && Equatable
не скомпилируется — например, для пустой структуры struct Empty {} (Pair<Empty, int>) или для std::vector<int> (Pair<std::string, std::vector<int>>)
своё дополнение — метод swap_parts() в Pair, возвращает новую пару Pair<T2, T1> с переставленными местами полями (second, first)
*/

#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& os, const T& value) {
  { os << value } -> std::same_as<std::ostream&>;
};

template <typename T>
concept Equatable = requires(const T& a, const T& b) {
  { a == b } -> std::convertible_to<bool>;
};

template <typename T>
concept PairElement = Printable<T> && Equatable<T>;

template <typename T1, typename T2>
  requires PairElement<T1> && PairElement<T2>
class Pair {
 public:
  T1 first{};
  T2 second{};

  Pair(const T1& first_val, const T2& second_val)
      : first(first_val), second(second_val) {
  }

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  Pair<T2, T1> swap_parts() const {
    return Pair<T2, T1>(second, first);
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    return os << '(' << p.first << ", " << p.second << ')';
  }
};

template <typename T1, typename T2>
void printJournal(const std::vector<Pair<T1, T2>>& journal) {
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << journal[i];
  }
  std::cout << '\n';
}

template <typename T1, typename T2>
void findInJournal(const std::vector<Pair<T1, T2>>& journal, const T1& key) {
  for (const auto& item : journal) {
    if (item.first == key) {
      std::cout << item << '\n';
      return;
    }
  }
  std::cout << "error\n";
}

template <typename T1, typename T2>
void compareInJournal(const std::vector<Pair<T1, T2>>& journal, int i, int j) {
  if (i < 0 || j < 0 ||
      static_cast<std::size_t>(i) >= journal.size() ||
      static_cast<std::size_t>(j) >= journal.size()) {
    std::cout << "error\n";
    return;
  }
  if (journal[static_cast<std::size_t>(i)] ==
      journal[static_cast<std::size_t>(j)]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

bool hasExtraArgs(std::istringstream& iss) {
  std::string extra;
  return static_cast<bool>(iss >> extra);
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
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
    } else if (cmd == "put") {
      std::string target;
      if (!(iss >> target)) {
        std::cout << "error\n";
        continue;
      }
      if (target == "room") {
        std::string name;
        int aud{};
        if (!(iss >> name >> aud) || hasExtraArgs(iss)) {
          std::cout << "error\n";
          continue;
        }
        room.push_back(Pair<std::string, int>(name, aud));
      } else if (target == "course") {
        int slot{};
        std::string title;
        if (!(iss >> slot >> title) || hasExtraArgs(iss)) {
          std::cout << "error\n";
          continue;
        }
        course.push_back(Pair<int, std::string>(slot, title));
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "print") {
      std::string target;
      if (!(iss >> target) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      if (target == "room") {
        printJournal(room);
      } else if (target == "course") {
        printJournal(course);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "find") {
      std::string target;
      if (!(iss >> target)) {
        std::cout << "error\n";
        continue;
      }
      if (target == "room") {
        std::string name;
        if (!(iss >> name) || hasExtraArgs(iss)) {
          std::cout << "error\n";
          continue;
        }
        findInJournal(room, name);
      } else if (target == "course") {
        int slot{};
        if (!(iss >> slot) || hasExtraArgs(iss)) {
          std::cout << "error\n";
          continue;
        }
        findInJournal(course, slot);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "eq") {
      std::string target;
      int i{};
      int j{};
      if (!(iss >> target >> i >> j) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      if (target == "room") {
        compareInJournal(room, i, j);
      } else if (target == "course") {
        compareInJournal(course, i, j);
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}