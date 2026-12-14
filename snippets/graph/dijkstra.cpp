auto dijkstra(auto&& edges, int s) {
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
  vector<ll> dist(size(edges), -1);
  pq.push({dist[s] = 0, s});
  while(pq.size()) {
    auto [d, cur] = pq.top();
    pq.pop();
    if(d != dist[cur]) continue;
    for(auto [nxt, dd] : edges[cur]) if(dist[nxt] == -1 || dist[nxt] > d + dd) {
      pq.push({dist[nxt] = d + dd, nxt});
    }
  }
  return dist;
} 