/*
add id score — добавить запись (id и score — целые числа, score в [0..10])
undo — удалить последнюю запись
list — вывести все записи
stop — завершить программу
avg — вычисляет и печатает средний балл по всем записям журнала
*/

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LabError : public std::exception {
 private:
  std::string message_;

 public:
  explicit LabError(const std::string& msg) : message_(msg) {
  }

  const char* what() const noexcept override {
    return message_.c_str();
  }
};

class ParseError : public LabError {
 public:
  explicit ParseError(const std::string& msg) : LabError(msg) {
  }
};

class RangeError : public LabError {
 public:
  explicit RangeError(const std::string& msg) : LabError(msg) {
  }
};

class StateError : public LabError {
 public:
  explicit StateError(const std::string& msg) : LabError(msg) {
  }
};

struct LabRecord {
  int id{};
  int score{};
};

void addRecord(std::vector<LabRecord>& journal, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError("score out of range");
  }
  journal.push_back(LabRecord{id, score});
}

void undoRecord(std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void listRecords(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << journal[i].id << ':' << journal[i].score;
  }
  std::cout << '\n';
}

double averageScore(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  int sum = 0;
  for (const auto& rec : journal) {
    sum += rec.score;
  }
  return static_cast<double>(sum) / static_cast<double>(journal.size());
}

void ensureNoExtraArgs(std::istringstream& iss) {
  std::string extra;
  if (iss >> extra) {
    throw ParseError("unexpected arguments");
  }
}

bool executeCommand(const std::string& line, std::vector<LabRecord>& journal) {
  std::istringstream iss(line);
  std::string cmd;
  if (!(iss >> cmd)) {
    return true;
  }

  if (cmd == "stop") {
    ensureNoExtraArgs(iss);
    return false;
  } else if (cmd == "add") {
    int id{};
    int score{};
    if (!(iss >> id >> score)) {
      throw ParseError("invalid or missing arguments");
    }
    ensureNoExtraArgs(iss);
    addRecord(journal, id, score);
  } else if (cmd == "undo") {
    ensureNoExtraArgs(iss);
    undoRecord(journal);
  } else if (cmd == "list") {
    ensureNoExtraArgs(iss);
    listRecords(journal);
  } else if (cmd == "avg") {
    ensureNoExtraArgs(iss);
    std::cout << "avg: " << averageScore(journal) << '\n';
  } else {
    throw ParseError("unknown command");
  }

  return true;
}

int main() {
  std::vector<LabRecord> journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      if (!executeCommand(line, journal)) {
        break;
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    } catch (const std::exception& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }

  return 0;
}