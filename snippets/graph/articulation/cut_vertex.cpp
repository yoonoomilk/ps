auto cut_vertex(auto&& edges) {
  int n = size(edges), cnt = 0;
  vector<int> arr(n);
  vector<bool> ans(n);
  auto dfs = [&](auto&& self, int cur, bool root) -> int {
    int mn = arr[cur] = ++cnt, child = 0;
    for(int nxt : edges[cur]) {
      if(arr[nxt]) mn = min(mn, arr[nxt]);
      else {
        child++;
        int low = self(self, nxt, false);
        if(!root && arr[cur] <= low) ans[cur] = true;
        mn = min(mn, low);
      }
    }
    if(root && child >= 2) ans[cur] = true;
    return mn;
  };
  for(int i = 0; i < n; i++) if(!arr[i]) dfs(dfs, i, true);
  return views::iota(0, n) | views::filter([&](int i) { return ans[i]; }) | ranges::to<vector>();;
}