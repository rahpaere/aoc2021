#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cmath>
#include <format>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std;

/*  #############
 *  #01 2 3 4 56#
 *  ###…#…#…#…###
 *    #…#…#…#…#
 *    #########
 */
struct Burrow {
  int cost;
  int heuristic;
  array<char, 7> hall;
  array<vector<char>, 4> rooms;
  const Burrow* prev{};
};

const int depth = 4;

int kind(char label)
{
  return label - 'A';
}

bool empty(char c)
{
  return c == '.';
}

bool ready(const Burrow& b, char room)
{
  for (char who : b.rooms.at(kind(room)))
    if (who != room)
      return false;
  return true;
}

bool finished(const Burrow& b)
{
  for (char space : b.hall)
    if (!empty(space))
      return false;
  for (char room : {'A', 'B', 'C', 'D'})
    if (!ready(b, room))
      return false;
  return true;
}

// for priority queues
bool operator<(const Burrow& b, const Burrow& c)
{
  return (c.cost + c.heuristic) < (b.cost + b.heuristic);
}

// for sets
bool operator==(const Burrow& b, const Burrow& c)
{
  return tie(b.hall, b.rooms) == tie(c.hall, c.rooms);
}

string summary(const Burrow& b)
{
  string s{b.hall.begin(), b.hall.end()};
  for (const auto& r : b.rooms)
    s += string(r.begin(), r.end());
  return s;
}

template<>
struct std::hash<Burrow> {
  hash<string> h;
  size_t operator()(const Burrow& b) const noexcept
  {
    return h(summary(b));
  }
};

const array<int, 4> costs = {1, 10, 100, 1000};

int heuristic(const Burrow& b)
{
  int cost = 0;

  if (char who = b.hall.at(0); !empty(who))
    cost += (2 + 2 * kind(who) + 1) * costs.at(kind(who));
  if (char who = b.hall.at(1); !empty(who))
    cost += (1 + 2 * kind(who) + 1) * costs.at(kind(who));
  for (int i = 0; i < 4; ++i) {
    if (char who = b.hall.at(2 + i); !empty(who))
      cost += (abs(2 * (kind(who) - i) - 1) + 1) * costs.at(kind(who));
  }
  if (char who = b.hall.at(6); !empty(who))
    cost += (abs(2 * (kind(who) - 3) - 1) + 2) * costs.at(kind(who));

  int d = depth;
  while (d > 0) {
    --d;
    for (int i = 0; i < static_cast<int>(b.rooms.size()); ++i) {
      if (d < static_cast<int>(b.rooms.at(i).size())) {
        char who = b.rooms.at(i).at(d);
        if (kind(who) != i)
          cost += (abs(2 * (kind(who) - i)) + 1 + (depth - d)) * costs.at(kind(who));
      }
    }
  }

  return cost;
}

istream& operator>>(istream& in, Burrow& b)
{
  b.cost = 0;
  ranges::fill(b.hall, '.');
  for (auto& room : b.rooms)
    room.clear();

  in.ignore(numeric_limits<streamsize>::max(), '\n');
  in.ignore(numeric_limits<streamsize>::max(), '\n');

  for (;;) {
    string line;
    getline(in, line);
    if (line.at(3) == '#')
      break;
    for (int i = 0; i < static_cast<int>(b.rooms.size()); ++i)
      b.rooms.at(i).insert(b.rooms.at(i).begin(), line.at(2 * i + 3));
  }

  b.heuristic = heuristic(b);
  return in;
}

ostream& operator<<(ostream& out, const Burrow& b)
{
  out << "#############\n#";
  out << b.hall.at(0) << b.hall.at(1);
  for (int i = 2; i < static_cast<int>(b.hall.size()) - 1; ++i)
    out << '.' << b.hall.at(i);
  out << b.hall.back();
  out << "#\n";
  int d = depth;
  while (d > 0) {
    --d;
    if (d < depth - 1)
      out << "  #";
    else
      out << "###";
    for (const auto& room : b.rooms) {
      if (d < static_cast<int>(room.size()))
        out << room.at(d) << '#';
      else
        out << ".#";
    }
    if (d == depth - 1)
      out << "##";
    out << '\n';
  }
  return out << format("  ######### ({})\n", b.cost);
}

vector<Burrow> nextStates(const Burrow& b)
{
  vector<Burrow> res;

  for (int i = 0; i < static_cast<int>(b.rooms.size()); ++i) {
    if (b.rooms.at(i).empty())
      continue;
    for (int j = 2 + i; j < static_cast<int>(b.hall.size()) && empty(b.hall.at(j)); ++j) {
      Burrow b2 = b;
      int steps = (depth - b.rooms.at(i).size()) + 1;
      steps += (j - (2 + i)) * 2 + 1 - (j == 6);
      b2.cost += steps * costs.at(kind(b.rooms.at(i).back()));
      b2.hall.at(j) = b2.rooms.at(i).back();
      b2.rooms.at(i).pop_back();
      b2.heuristic = heuristic(b2);
      res.push_back(b2);
    }
    for (int j = 1 + i; j >= 0 && empty(b.hall.at(j)); --j) {
      Burrow b2 = b;
      int steps = (depth - b.rooms.at(i).size()) + 1;
      steps += (1 + i - j) * 2 + 1 - (j == 0);
      b2.cost += steps * costs.at(kind(b.rooms.at(i).back()));
      b2.hall.at(j) = b2.rooms.at(i).back();
      b2.rooms.at(i).pop_back();
      b2.heuristic = heuristic(b2);
      res.push_back(b2);
    }
  }

  for (int i = 0; i < static_cast<int>(b.hall.size()); ++i) {
    char who = b.hall.at(i);
    if (empty(who) || !ready(b, who))
      continue;
    int home = 2 + kind(who);
    if (i < home)
      --home;
    bool blocked = false;
    for (int j = min(home, i); j <= max(home, i); ++j) {
      if (!empty(b.hall.at(j)) && j != i) {
        blocked = true;
        break;
      }
    }
    if (blocked)
      continue;
    int steps = 2 * abs(home - i) + 1 + depth - b.rooms.at(kind(who)).size();
    if (i == 0 || i == 6)
      --steps;
    Burrow b2 = b;
    b2.cost += steps * costs.at(kind(who));
    b2.hall.at(i) = '.';
    b2.rooms.at(kind(who)).push_back(who);
    b2.heuristic = heuristic(b2);
    res.push_back(b2);
  }

  return res;
}

int main()
{
  priority_queue<Burrow> work;
  unordered_set<Burrow> seen;

  Burrow start;
  cin >> start;
  work.push(start);

  while (!work.empty()) {
    Burrow b = work.top();
    work.pop();
    if (seen.contains(b))
      continue;
    if (finished(b)) {
      cout << b;
      //for (const Burrow* cur = b.prev; cur; cur = cur->prev)
      //  cout << *cur;
      break;
    }
    auto [it, ignore] = seen.insert(b);
    for (Burrow b2 : nextStates(b)) {
      if (!seen.contains(b2)) {
        b2.prev = &*it;
        work.push(b2);
      }
    }
  }
}
