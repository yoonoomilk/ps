#pragma once

struct point {
  double x, y;
  point operator+ (const point& v) const { return {x + v.x, y + v.y}; }
  point operator- (const point& v) const { return {x - v.x, y - v.y}; }
  double operator* (const point& v) const { return x * v.x + y * v.y; }
  double operator/ (const point& v) const { return x * v.y - y * v.x; }
  point operator* (double v) const { return {x * v, y * v}; }
  point operator/ (double v) const { return {x / v, y / v}; }
  bool operator== (const point& v) const { return abs(x - v.x) < 1e-9 && abs(y - v.y) < 1e-9; }
  auto operator<=> (const point& v) const { return tuple{x, y} <=> tuple{v.x, v.y}; }
  double dist2() const { return x * x + y * y; }
  double dist() const { return sqrt(dist2()); }
  point norm() const { return *this / dist(); }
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
  double s = (b - a) / (c - a);
  return (s > 0) - (s < 0);
}