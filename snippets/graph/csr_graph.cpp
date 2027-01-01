template <typename... T>
class csr_graph {
  const int sz;
  vector<tuple<int, int, T...>> edges;
  vector<int> cnt;
  vector<tuple<int, T...>>csr;

  friend size_t size(const csr_graph& v) { return v.sz - 1; }

public:
  csr_graph(int n) : sz(n + 2) {}

  void add(int a, int b, T... v, bool directed = true) {
    edges.push_back({a, b, v...});
    if(!directed) edges.push_back({b, a, v...});
  }

  void init() {
    cnt.assign(sz, 0);
    csr.resize(edges.size());
    for(auto& i : edges) cnt[get<0>(i)]++;
    for(int i = 1;i < sz;i++) cnt[i] += cnt[i - 1];
    for(auto& i : edges) csr[--cnt[get<0>(i)]] = apply([](int, auto... v) { return tuple{v...}; }, i);
    edges.clear();
  }

  auto operator[] (int i) const {
    return span(csr).subspan(cnt[i], cnt[i + 1] - cnt[i]);
  }
};