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

struct Burrow {
  int cost;
  int heuristic;
  array<char, 19> spaces;
};

/*  #############
 *  #abcdefghijk#
 *  ###l#n#p#r###
 *    #m#o#q#s#
 *    #########
 */
int idx(char label)
{
  return label - 'a';
}

int kind(char label)
{
  return label - 'A';
}

bool empty(char c)
{
  return c == '.';
}

bool finished(const Burrow& b)
{
  const static string goal = "AABBCCDD";
  return equal(b.spaces.end() - 8, b.spaces.end(), goal.begin(), goal.end());
}

// for priority queues
bool operator<(const Burrow& b, const Burrow& c)
{
  return (c.cost + c.heuristic) < (b.cost + b.heuristic);
}

// for sets
bool operator==(const Burrow& b, const Burrow& c)
{
  return b.spaces == c.spaces;
}

template<>
struct std::hash<Burrow> {
  hash<string> h;
  size_t operator()(const Burrow& b) const noexcept
  {
    string s{b.spaces.begin(), b.spaces.end()};
    return h(s);
  }
};

const array<int, 4> costs = {1, 10, 100, 1000};

int heuristic(const Burrow& b)
{
  static const array<array<int, 4>, 19> steps = {
    3, 5, 7, 9,
    2, 4, 6, 8,
    0, 0, 0, 0,
    2, 2, 4, 6,
    0, 0, 0, 0,
    4, 2, 2, 4,
    0, 0, 0, 0,
    6, 4, 2, 2,
    0, 0, 0, 0,
    8, 6, 4, 2,
    9, 7, 5, 3,
    0, 4, 6, 8,
    0, 5, 7, 9,
    4, 0, 4, 6,
    5, 0, 5, 7,
    6, 4, 0, 4,
    7, 5, 0, 5,
    8, 6, 4, 0,
    9, 7, 5, 0,
  };

  int n = 0;
  for (int i = 0; i < static_cast<int>(b.spaces.size()); ++i) {
    char c = b.spaces.at(i);
    if (!empty(c))
      n += steps.at(i).at(kind(c)) * costs.at(kind(c));
  }
  return n;
}

const array<string, 56> paths = { 
  "abcdefghir",
  "abcdefghirs",
  "abcdefgp",
  "abcdefgpq",
  "abcden",
  "abcdeno",
  "abcl",
  "abclm",
  "bcdefghir",
  "bcdefghirs",
  "bcdefgp",
  "bcdefgpq",
  "bcden",
  "bcdeno",
  "bcl",
  "bclm",
  "dcl",
  "dclm",
  "defghir",
  "defghirs",
  "defgp",
  "defgpq",
  "den",
  "deno",
  "fedcl",
  "fedclm",
  "fen",
  "feno",
  "fghir",
  "fghirs",
  "fgp",
  "fgpq",
  "hgfedcl",
  "hgfedclm",
  "hgfen",
  "hgfeno",
  "hgp",
  "hgpq",
  "hir",
  "hirs",
  "jihgfedcl",
  "jihgfedclm",
  "jihgfen",
  "jihgfeno",
  "jihgp",
  "jihgpq",
  "jir",
  "jirs",
  "kjihgfedcl",
  "kjihgfedclm",
  "kjihgfen",
  "kjihgfeno",
  "kjihgp",
  "kjihgpq",
  "kjir",
  "kjirs",
};

bool valid(const Burrow& b, const string& path)
{
  char who = b.spaces.at(idx(path.front()));
  if (empty(who))
    return false;

  for (auto it = path.begin() + 1; it != path.end(); ++it) {
    if (!empty(b.spaces.at(idx(*it))))
      return false;
  }

  char dest = path.back();
  if ((dest == 'l' || dest == 'm') && who != 'A')
    return false;
  if ((dest == 'n' || dest == 'o') && who != 'B')
    return false;
  if ((dest == 'p' || dest == 'q') && who != 'C')
    return false;
  if ((dest == 'r' || dest == 's') && who != 'D')
    return false;
  if ((dest == 'l' || dest == 'n' || dest == 'p' || dest == 'r')
      && b.spaces.at(idx(dest) + 1) != who)
    return false;

  return true;
}

int pathCost(const Burrow& b, const string& path)
{
  char who = b.spaces.at(idx(path.front()));
  return b.cost + costs.at(kind(who)) * (path.size() - 1);
}

Burrow followPath(const Burrow& b, const string& path)
{
  Burrow b2 = b;
  swap(b2.spaces.at(idx(path.front())), b2.spaces.at(idx(path.back())));
  return b2;
}

istream& operator>>(istream& in, Burrow& b)
{
  b.cost = 0;
  ranges::fill(b.spaces, '.');
  in.ignore(numeric_limits<streamsize>::max(), '\n');
  in.ignore(numeric_limits<streamsize>::max(), '\n');
  string line;
  getline(in, line);
  b.spaces.at(idx('l')) = line.at(3);
  b.spaces.at(idx('n')) = line.at(5);
  b.spaces.at(idx('p')) = line.at(7);
  b.spaces.at(idx('r')) = line.at(9);
  getline(in, line);
  b.spaces.at(idx('m')) = line.at(3);
  b.spaces.at(idx('o')) = line.at(5);
  b.spaces.at(idx('q')) = line.at(7);
  b.spaces.at(idx('s')) = line.at(9);
  in.ignore(numeric_limits<streamsize>::max(), '\n');
  b.heuristic = heuristic(b);
  return in;
}

ostream& operator<<(ostream& out, const Burrow& b)
{
  out << "#############\n#";
  copy(b.spaces.begin(), b.spaces.begin() + 11, ostream_iterator<char>(out));
  out << "#\n";
  out << format("###{}#{}#{}#{}###\n", b.spaces.at(idx('l')), b.spaces.at(idx('n')), b.spaces.at(idx('p')), b.spaces.at(idx('r')));
  out << format("  #{}#{}#{}#{}#\n", b.spaces.at(idx('m')), b.spaces.at(idx('o')), b.spaces.at(idx('q')), b.spaces.at(idx('s')));
  return out << format("  ######### ({})\n", b.cost);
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
    cout << b << format("(heuristic {})\n", b.heuristic); // XXX
    seen.insert(b);
    if (finished(b)) {
      cout << b << endl;
      break;
    }
    for (string path : paths) {
      if (valid(b, path)) {
        Burrow b2 = followPath(b, path);
        b2.cost = pathCost(b, path);
        b2.heuristic = heuristic(b2);
        if (!seen.contains(b2))
          work.push(b2);
      }
      ranges::reverse(path);
      if (valid(b, path)) {
        Burrow b2 = followPath(b, path);
        b2.cost = pathCost(b, path);
        b2.heuristic = heuristic(b2);
        if (!seen.contains(b2))
          work.push(b2);
      }
    }
  }
}
