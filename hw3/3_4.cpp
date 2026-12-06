/*
add id course priority — добавить заявку
print — вывести все заявки
filter_course c — оставить заявки с course == c (функтор IsCourse)
sort_priority — сортировка по убыванию priority (лямбда)
filter_priority k — своя команда: оставляет заявки с priority >= k через лямбду с захватом и applyFilter
quit — выход
*/

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id{};
  int course{};
  int priority{};
};

class IsCourse {
 private:
  int target_course_;

 public:
  explicit IsCourse(int course) : target_course_(course) {
  }

  bool operator()(const Request& req) const {
    return req.course == target_course_;
  }
};

void applyFilter(std::vector<Request>& requests,
                 const std::function<bool(const Request&)>& predicate) {
  std::vector<Request> result;
  std::copy_if(requests.begin(), requests.end(), std::back_inserter(result),
               predicate);
  requests.swap(result);
}

void printRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << requests[i].id << ':' << requests[i].course << ':'
              << requests[i].priority;
  }
  std::cout << '\n';
}

bool hasExtraArgs(std::istringstream& iss) {
  std::string extra;
  return static_cast<bool>(iss >> extra);
}

int main() {
  std::vector<Request> requests;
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
    } else if (cmd == "add") {
      int id{};
      int course{};
      int priority{};
      if (!(iss >> id >> course >> priority) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      requests.push_back(Request{id, course, priority});
    } else if (cmd == "print") {
      if (hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      printRequests(requests);
    } else if (cmd == "filter_course") {
      int c{};
      if (!(iss >> c) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      applyFilter(requests, IsCourse(c));
    } else if (cmd == "filter_priority") {
      int min_priority{};
      if (!(iss >> min_priority) || hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      applyFilter(requests, [min_priority](const Request& req) {
        return req.priority >= min_priority;
      });
    } else if (cmd == "sort_priority") {
      if (hasExtraArgs(iss)) {
        std::cout << "error\n";
        continue;
      }
      std::stable_sort(requests.begin(), requests.end(),
                       [](const Request& a, const Request& b) {
                         return a.priority > b.priority;
                       });
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}