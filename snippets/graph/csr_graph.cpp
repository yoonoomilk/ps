class csr_graph {
  const int sz;
  vector<pii> edges;
  vector<int> cnt, csr;

  friend size_t size(const csr_graph& v) { return v.sz - 1; }

public:
  csr_graph(int n) : sz(n + 2) {}

  void add(int a, int b, bool directed = true) {
    edges.push_back({a, b});
    if(!directed) edges.push_back({b, a});
  }

  void init() {
    cnt = vector<int>(sz);
    csr = vector<int>(edges.size());
    for(auto [a, b] : edges) cnt[a]++;
    for(int i = 1;i < sz;i++) cnt[i] += cnt[i - 1];
    for(auto [a, b] : edges) csr[--cnt[a]] = b;
    edges = vector<pii>();
  }

  auto operator[] (int i) const {
    return span{csr}.subspan(cnt[i], cnt[i + 1] - cnt[i]);
  }
};