#pragma once

struct point {
  int x, y;
  point operator+ (const point& v) const { return {x + v.x, y + v.y}; }
  point operator- (const point& v) const { return {x - v.x, y - v.y}; }
  ll operator* (const point& v) const { return (ll)x * v.x + (ll)y * v.y; }
  ll operator/ (const point& v) const { return (ll)x * v.y - (ll)y * v.x; }
  bool operator== (const point& v) const { return x == v.x && y == v.y; }
  auto operator<=> (const point& v) const { return tuple{x, y} <=> tuple{v.x, v.y}; }
  ll dist2() const { return (ll)x * x + (ll)y * y; }
  friend istream& operator>> (istream& is, point& v) { return is >> v.x >> v.y; }
  friend ostream& operator<< (ostream& os, const point& v) { return os << v.x << ' ' << v.y; }
};
struct line {
  point s, t;
  bool sgn() const { return s.y == t.y ? s.x < t.x : s.y < t.y; }
  bool operator< (const line& v) const { return sgn() != v.sgn() ? sgn() < v.sgn() : (t - s) / (v.t - v.s) > 0; }
  friend ostream& operator<< (ostream& os, const line& v) { return os << v.s << ' ' << v.t; }
};
using polygon = vector<point>;

int ccw(const point& a, const point& b, const point& c) {
  ll s = (b - a) / (c - a);
  return (s > 0) - (s < 0);
}