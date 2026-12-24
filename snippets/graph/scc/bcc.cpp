class biconnected_component {
  const int sz;
  vector<vector<int>> edges;
  vector<vector<pii>> bcc;

public:
  biconnected_component(int n) : sz(n + 1), edges(sz) {}

  void add(int a, int b) {
    edges[a].push_back(b);
    edges[b].push_back(a);
  }

  void init() {
    vector<int> pa(sz, -1);
    stack<pii> st;
    int cnt = 0;
    auto dfs = [&](auto& self, int cur, int prev) -> int {
      int bef = pa[cur] = ++cnt;
      for(int i : edges[cur]) if(i != prev) {
        if(pa[cur] > pa[i]) st.push({cur, i});
        if(pa[i] != -1) {
          bef = min(bef, pa[i]);
          continue;
        }
        int tmp = self(self, i, cur);
        bef = min(bef, tmp);
        if(tmp >= pa[cur]) {
          bcc.emplace_back();
          for(pii p = {-1, -1};p != pair{cur, i};st.pop()) bcc.back().push_back(p = st.top());
        }
      }
      return bef;
    };
    for(int i = 1;i < sz;i++) if(pa[i] == -1) dfs(dfs, i, -1);
  }

  auto& operator[] (int i) { return bcc[i]; }
  size_t size() { return bcc.size(); }
};