#include "math/_pow-constant_mod.cpp"

template <int mod>
class _modint {
  ll val;

public:
  _modint(ll n = 0) : val((n %= mod) < 0 ? n + mod : n) {}
  _modint operator+ (const _modint& v) const { return _modint(val + v.val); }
  _modint operator+= (const _modint& v) { return *this = *this + v; }
  _modint operator- (const _modint& v) const { return _modint(val - v.val); }
  _modint operator-= (const _modint& v) { return *this = *this - v; }
  _modint operator* (const _modint& v) const { return _modint(val * v.val); }
  _modint operator*= (const _modint& v) { return *this = *this * v; }
  _modint operator/ (const _modint& v) const { return _modint(val * _pow<mod>(v.val, mod - 2)); }
  _modint operator/= (const _modint& v) { return *this = *this / v; }
  _modint operator- () const { return _modint(-val); }

  friend istream& operator>> (istream& is, _modint& v) {
    ll a; is >> a;
    v = _modint(a);
    return is;
  }
  friend ostream& operator<< (ostream& os, const _modint& v) { return os << v.val; }
};
const int mod = 1'000'000'007;
using modint = _modint<mod>;