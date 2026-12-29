#include "math/_pow-constant_mod.cpp"

template <int mod = 998'244'353, int root = 3>
vector<int> ntt(auto s1, auto e1, auto s2, auto e2) {
  auto func = [](vector<int>& v, bool inv = false) {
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
      vector<int> rt(k);
      rt[0] = 1;
      for(int i = 1;i < k;i++) rt[i] = rt[i - 1] * w % mod;
      for(int i = 0;i < sz;i += k * 2) {
        for(int j = 0;j < k;j++) {
          int even = v[i + j], odd = (ll)v[i + j + k] * rt[j] % mod;
          v[i + j] = even + odd >= mod ? even + odd - mod : even + odd;
          v[i + j + k] = even - odd < 0 ? even - odd + mod : even - odd;
        }
      }
    }
    if(inv) {
      ll inv_sz = _pow<mod>(sz, mod - 2);
      for(auto& i : v) i = i * inv_sz % mod;
    }
  };
  int sz = bit_ceil<size_t>(distance(s1, e1) + distance(s2, e2) - 1);
  vector<int> a(sz), b(sz);
  copy(s1, e1, a.begin());
  copy(s2, e2, b.begin());
  func(a); func(b);
  for(int i = 0;i < sz;i++) a[i] = (ll)a[i] * b[i] % mod;
  func(a, true);
  return a;
}