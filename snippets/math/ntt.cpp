#include "math/_pow-constant_mod.cpp"

template <ll mod = 998'244'353, ll root = 3>
vector<ll> ntt(auto s1, auto e1, auto s2, auto e2) {
  auto func = [](vector<ll>& v, bool inv = false) {
    int sz = v.size();
    for(int i = 1, j = 0;i < sz;i++) {
      int bit = sz / 2;
      for(;j >= bit;bit /= 2) j -= bit;
      j += bit;
      if(i < j) swap(v[i], v[j]);
    }
    for(int k = 1;k < sz;k *= 2) {
      ll w = _pow<mod>(root, (mod - 1) / (k * 2));
      if(inv) w = _pow<mod>(w, mod - 2);
      for(int i = 0;i < sz;i += k * 2) {
        ll z = 1;
        for(int j = 0;j < k;j++) {
          ll even = v[i + j], odd = (__int128)v[i + j + k] * z % mod;
          v[i + j] = even + odd >= mod ? even + odd - mod : even + odd;
          v[i + j + k] = even - odd < 0 ? even - odd + mod : even - odd;
          z = (__int128)z * w % mod;
        }
      }
    }
    if(inv) {
      ll inv_sz = _pow<mod>(sz, mod - 2);
      for(auto& i : v) i = (__int128)i * inv_sz % mod;
    }
  };
  int sz = bit_ceil<size_t>(distance(s1, e1) + distance(s2, e2) - 1);
  vector<ll> a(sz), b(sz);
  copy(s1, e1, a.begin());
  copy(s2, e2, b.begin());
  func(a); func(b);
  for(int i = 0;i < sz;i++) a[i] = (__int128)a[i] * b[i] % mod;
  func(a, true);
  return a;
}