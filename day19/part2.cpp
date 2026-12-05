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
#include <variant>
#include <vector>

using namespace std;

struct Coords {
  array<int, 3> x;
};

struct Triangle {
  array<double, 3> sides;
  array<unsigned, 3> corner_idxs;
};

struct Scanner {
  int id;
  vector<Coords> beacons;
  vector<Triangle> faces;

  void findFaces();
  Triangle triangle(unsigned idxA, unsigned idxB, unsigned idxC);
};

struct Perspective {
  array<unsigned, 3> axes = {0, 1, 2};
  array<int, 3> signs = {1, 1, 1};
  array<int, 3> trans = {0, 0, 0};

  Coords operator()(const Coords& c) {
    return {
      c.x.at(get<0>(axes)) * get<0>(signs) + get<0>(trans),
      c.x.at(get<1>(axes)) * get<1>(signs) + get<1>(trans),
      c.x.at(get<2>(axes)) * get<2>(signs) + get<2>(trans),
    };
  }

  Scanner operator()(const Scanner& s) {
    Scanner result;
    result.id = s.id;
    result.faces = s.faces;
    transform(s.beacons.begin(), s.beacons.end(), back_inserter(result.beacons), *this);
    return result;
  }
};

vector<Perspective> perspectives = {
  {{0, 1, 2}, {1, 1, 1}},
  {{0, 1, 2}, {1, -1, -1}},
  {{0, 1, 2}, {-1, 1, -1}},
  {{0, 1, 2}, {-1, -1, 1}},

  {{0, 2, 1}, {1, 1, -1}},
  {{0, 2, 1}, {1, -1, 1}},
  {{0, 2, 1}, {-1, 1, 1}},
  {{0, 2, 1}, {-1, -1, -1}},

  {{2, 0, 1}, {1, 1, 1}},
  {{2, 0, 1}, {1, -1, -1}},
  {{2, 0, 1}, {-1, 1, -1}},
  {{2, 0, 1}, {-1, -1, 1}},

  {{1, 0, 2}, {1, 1, -1}},
  {{1, 0, 2}, {1, -1, 1}},
  {{1, 0, 2}, {-1, 1, 1}},
  {{1, 0, 2}, {-1, -1, -1}},

  {{1, 2, 0}, {1, 1, 1}},
  {{1, 2, 0}, {1, -1, -1}},
  {{1, 2, 0}, {-1, 1, -1}},
  {{1, 2, 0}, {-1, -1, 1}},

  {{2, 1, 0}, {1, 1, -1}},
  {{2, 1, 0}, {1, -1, 1}},
  {{2, 1, 0}, {-1, 1, 1}},
  {{2, 1, 0}, {-1, -1, -1}},
};

Coords operator-(const Coords& a, const Coords& b)
{
  return {get<0>(a.x) - get<0>(b.x), get<1>(a.x) - get<1>(b.x),
          get<2>(a.x) - get<2>(b.x)};
}

int manhattanNorm(const Coords& c)
{
  return abs(get<0>(c.x)) + abs(get<1>(c.x)) + abs(get<2>(c.x));
}

partial_ordering operator<=>(const Coords& a, const Coords& b)
{
  return a.x <=> b.x;
}

bool operator==(const Coords& a, const Coords& b)
{
  return a.x == b.x;
}

partial_ordering operator<=>(const Triangle& a, const Triangle& b)
{
  return a.sides <=> b.sides;
}

partial_ordering operator<=>(const Perspective& a, const Perspective& b)
{
  return tie(a.axes, a.signs, a.trans) <=> tie(b.axes, b.signs, b.trans);
}

bool alignTriangles(const Scanner& s1, const Scanner& s2, Perspective& p, const Triangle& t1, const Triangle& t2)
{
  p.trans = {0, 0, 0};

  array<Coords, 3> corners1 = {
      s1.beacons.at(get<0>(t1.corner_idxs)),
      s1.beacons.at(get<1>(t1.corner_idxs)),
      s1.beacons.at(get<2>(t1.corner_idxs)),
  };
  array<Coords, 3> corners2 = {
      p(s2.beacons.at(get<0>(t2.corner_idxs))),
      p(s2.beacons.at(get<1>(t2.corner_idxs))),
      p(s2.beacons.at(get<2>(t2.corner_idxs))),
  };

  Coords d = get<0>(corners1) - get<0>(corners2);
  if ((get<1>(corners1) - get<1>(corners2) == d
       && get<2>(corners1) - get<2>(corners2) == d)
      || (get<2>(corners1) - get<1>(corners2) == d
          && get<1>(corners1) - get<2>(corners2) == d)) {
    p.trans = d.x;
    return true;
  }

  d = get<1>(corners1) - get<0>(corners2);
  if ((get<0>(corners1) - get<1>(corners2) == d
       && get<2>(corners1) - get<2>(corners2) == d)
      || (get<2>(corners1) - get<1>(corners2) == d
          && get<0>(corners1) - get<2>(corners2) == d)) {
    p.trans = d.x;
    return true;
  }

  d = get<2>(corners1) - get<0>(corners2);
  if ((get<0>(corners1) - get<1>(corners2) == d
       && get<1>(corners1) - get<2>(corners2) == d)
      || (get<1>(corners1) - get<1>(corners2) == d
          && get<0>(corners1) - get<2>(corners2) == d)) {
    p.trans = d.x;
    return true;
  }

  return false;
}

ostream& operator<<(ostream& out, const Triangle& t)
{
  return out << format("{}, {}, {} (points {}, {}, {})", get<0>(t.sides),
                       get<1>(t.sides), get<2>(t.sides), get<0>(t.corner_idxs),
                       get<1>(t.corner_idxs), get<2>(t.corner_idxs));
}

double distance(const Coords& a, const Coords& b)
{
  return hypot(get<0>(a.x) - get<0>(b.x), get<1>(a.x) - get<1>(b.x),
               get<2>(a.x) - get<2>(b.x));
}

Triangle Scanner::triangle(unsigned idxA, unsigned idxB, unsigned idxC)
{
  const Coords& a = beacons.at(idxA);
  const Coords& b = beacons.at(idxB);
  const Coords& c = beacons.at(idxC);
  array<double, 3> sides = {distance(a, b), distance(b, c), distance(c, a)};
  ranges::sort(sides);
  return {sides, {idxA, idxB, idxC}};
}

bool nonTrivial(const Triangle& t)
{
  const auto& [a, b, c] = t.sides;
  return a < b + c && b < a + c && c < a + b;
}

void Scanner::findFaces()
{
  faces.clear();
  for (unsigned a = 0; a < beacons.size(); ++a) {
    for (unsigned b = a + 1; b < beacons.size(); ++b) {
      for (unsigned c = b + 1; c < beacons.size(); ++c) {
        Triangle t = triangle(a, b, c);
        if (nonTrivial(t))
          faces.push_back(t);
      }
    }
  }
  ranges::sort(faces, std::less());

  for (unsigned i = 1; i < faces.size(); ++i) {
    if (!(faces.at(i - 1) < faces.at(i))) {
      cerr << "In scanner " << id << ", faces " << faces.at(i - 1) << " and " << faces.at(i) << " are equal." << endl;
    }
  }
}

set<Perspective> faceMatches(const Scanner& s1, const Scanner& s2)
{
  set<Perspective> ps;
  auto i1 = s1.faces.begin();
  auto i2 = s2.faces.begin();
  while (i1 != s1.faces.end() && i2 != s2.faces.end()) {
    if (*i1 < *i2) {
      ++i1;
    } else {
      if (!(*i2 < *i1)) {
        for (auto p : perspectives) {
          if (alignTriangles(s1, s2, p, *i1, *i2)) {
            ps.insert(p);
            break;
          }
        }
        ++i1;
      }
      ++i2;
    }
  }
  return ps;
}

vector<Perspective> alignScanners(const Scanner& base, Scanner &s) {
  vector<Perspective> ps;
  for (const auto& p : faceMatches(base, s)) {
    vector<Coords> baseCoords = base.beacons;
    ranges::sort(baseCoords);

    vector<Coords> coords;
    transform(s.beacons.begin(), s.beacons.end(), back_inserter(coords), p);
    ranges::sort(coords);

    vector<Coords> common;
    set_intersection(baseCoords.begin(), baseCoords.end(), coords.begin(), coords.end(), back_inserter(common));
    if (common.size() >= 12) {
      ps.push_back(p);
    }
  }
  return ps;
}

istream& operator>>(istream& in, Coords& c)
{
  char dump;
  return in >> get<0>(c.x) >> dump >> get<1>(c.x) >> dump >> get<2>(c.x);
}

istream& operator>>(istream& in, Scanner& s)
{
  string tmp;
  in >> tmp >> tmp >> s.id;
  in.ignore(numeric_limits<streamsize>::max(), '\n');

  s.beacons.clear();
  while (getline(in, tmp) && !tmp.empty()) {
    stringstream line(tmp);
    Coords c;
    line >> c;
    s.beacons.push_back(c);
  }
  if (!s.beacons.empty())
    in.clear();

  s.findFaces();
  return in;
}

ostream& operator<<(ostream& out, const Coords& c)
{
  return out << format("{},{},{}", get<0>(c.x), get<1>(c.x), get<2>(c.x));
}

ostream& operator<<(ostream& out, const Scanner& s)
{
  out << format("--- scanner {} ---\n", s.id);
  copy(s.beacons.begin(), s.beacons.end(), ostream_iterator<Coords>(out, "\n"));
  return out;
}

int main()
{
  vector<Scanner> input{istream_iterator<Scanner>(cin), istream_iterator<Scanner>()};
  vector<Scanner> scanners;

  if (!input.empty()) {
    scanners.push_back(input.front());
    input.erase(input.begin());
  }

  vector<Coords> scannerLocs;
  while (!input.empty()) {
    auto i = input.begin();
    while (i != input.end()) {
      auto j = scanners.begin();
      while (j != scanners.end()) {
        auto alignments = alignScanners(*j, *i);
        if (alignments.empty()) {
          ++j;
          continue;
        }
        if (alignments.size() > 1)
          cerr << "more than one possible alignment?!\n";
        auto p = alignments.front();
        scannerLocs.emplace_back(p.trans);
        scanners.push_back(p(*i));
        i = input.erase(i);
        break;
      }
      if (j == scanners.end())
        ++i;
    }
  }

  set<Coords> beacons;
  for (const auto& scanner : scanners) {
    for (const auto& beacon : scanner.beacons) {
      beacons.insert(beacon);
    }
  }

  int ocean = 0;
  for (int i = 0; i < static_cast<int>(scannerLocs.size()); ++i) {
    for (int j = i + 1; j < static_cast<int>(scannerLocs.size()); ++j) {
      ocean = max(ocean, manhattanNorm(scannerLocs.at(i) - scannerLocs.at(j)));
    }
  }
  cout << ocean << endl;
}
