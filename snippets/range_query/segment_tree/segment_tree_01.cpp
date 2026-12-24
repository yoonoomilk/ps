class segment_tree_01 {
  const int lg, sz;
  vector<array<int, 3>> tree;

  void apply(int i, int v) {
    tree[i][0] += v;
    pull(i);
  }

  void pull(int i) {
    if(tree[i][0]) tree[i][1] = tree[i][2];
    else if(i < sz) tree[i][1] = tree[i * 2][1] + tree[i * 2 + 1][1];
    else tree[i][1] = 0;
  }

public:
  segment_tree_01(int n) : lg(__lg(n * 2 - 1)), sz(1 << lg), tree(sz * 2, {0, 0, 1}) {
    init();
  }

  void set(int i, int len) {
    tree[i + sz][2] = len;
  }

  void init() {
    for(int i = sz;--i;) tree[i][2] = tree[i * 2][2] + tree[i * 2 + 1][2];
  }

  void update(int l, int r, int v) {
    l += sz, r += sz;
    for(int s = l, e = r;s <= e;s /= 2, e /= 2) {
      if(s & 1) apply(s++, v);
      if(~e & 1) apply(e--, v);
    }
    for(int i = 1;i <= lg;i++) {
      if(l >> i << i != l) pull(l >> i);
      if(r + 1 >> i << i != r + 1) pull(r >> i);
    }
  }

  int operator() () {
    return tree[1][1];
  }
};