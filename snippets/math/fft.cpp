using base = complex<double>;

vector<ll> fft(auto s1, auto e1, auto s2, auto e2) {
  auto func = [](vector<base>& v) {
    int sz = v.size();
    for(int i = 1, j = 0;i < sz;i++) {
      int bit = sz / 2;
      for(;j >= bit;bit /= 2) j -= bit;
      j += bit;
      if(i < j) swap(v[i], v[j]);
    }
    for(int k = 1;k < sz;k *= 2) {
      double angle = numbers::pi / k;
      base w(cos(angle), sin(angle));
      for(int i = 0;i < sz;i += k * 2) {
        base z(1, 0);
        for(int j = 0;j < k;j++) {
          base even = v[i + j], odd = v[i + j + k];
          v[i + j] = even + z * odd;
          v[i + j + k] = even - z * odd;
          z *= w;
        }
      }
    }
  };
  int ssz = distance(s1, e1) + distance(s2, e2) - 1, sz = max<size_t>(2, bit_ceil<size_t>(ssz));
  vector<base> in(sz);
  for(int i = 0;s1 != e1;++s1) in[i++].real(*s1);
  for(int i = 0;s2 != e2;++s2) in[i++].imag(*s2);
  func(in);
  for(auto& i : in) i *= i;
  for(int i = 0;i <= sz / 2;i++) {
    int j = (sz - i) & (sz - 1);
    base vi = in[i], vj = in[j];
    in[i] = vj - conj(vi);
    in[j] = vi - conj(vj);
  }
  func(in);
  vector<ll> res(ssz);
  for(int i = 0;i < ssz;i++) res[i] = llround(in[i].imag() / (4.0 * sz));
  return res;
}