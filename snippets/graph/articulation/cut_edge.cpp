auto cut_edge(auto&& edges) {
  int n = size(edges), cnt = 0;
  vector<int> arr(n);
  vector<pii> ans;
  auto dfs = [&](auto&& self, int cur, int bef) -> int {
    int mn = arr[cur] = ++cnt;
    for(int nxt : edges[cur]) if(nxt != bef) {
      if(arr[nxt]) mn = min(mn, arr[nxt]);
      else {
        int low = self(self, nxt, cur);
        if(arr[cur] < low) ans.push_back(minmax(cur, nxt));
        mn = min(mn, low);
      }
    }
    return mn;
  };
  for(int i = 0; i < n; i++) if(!arr[i]) dfs(dfs, i, -1);
  return ans;
}