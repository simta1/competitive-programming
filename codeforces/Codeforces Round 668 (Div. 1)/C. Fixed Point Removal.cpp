#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T>
struct BIT {
	vector<T> tree;
	BIT(int n) : tree(n + 1) {}
	void upd(int i, T add) { // 1-based
		for (; i < tree.size(); i += (i & -i)) tree[i] += add;
	}
	T qry(int l, int r) { // 1-based
		T res = 0;
		for (int i = r; i > 0; i -= (i & -i)) res += tree[i];
		for (int i = l - 1; i > 0; i -= (i & -i)) res -= tree[i];
		return res;
	}
	int kth(T k) { // 1-based
		int n = tree.size() - 1;
		assert(n > 0);
		if (k <= 0) return 0;
		int res = 0;
		for (int i = 1 << __lg(n); i > 0; i >>= 1) {
			if (res + i <= n && tree[res + i] < k) {
				res += i;
				k -= tree[res];
			}
		}
		return res + 1;
	}
};

constexpr int INF = 1e8;
struct Seg {
	int sz;
	vector<int> tree, lazy;
	Seg(int n) {
		sz = 1;
		while (sz < n) sz <<= 1;
		tree.resize(sz << 1, INF);
		lazy.resize(sz << 1);
	}
	void apply(int node, int s, int e, int add) {
		tree[node] += add;
		lazy[node] += add;
	}
	void push(int node, int s, int e) {
		if (lazy[node]) {
			int m = s + e >> 1;
			apply(node << 1, s, m, lazy[node]);
			apply(node << 1 | 1, m + 1 , e, lazy[node]);
			lazy[node] = 0;
		}
	}
	void upd(int node, int s, int e, int l, int r, int add) {
		if (l <= s && e <= r) {
			apply(node, s, e, add);
			return;
		}
		if (l > e || s > r) return;
		push(node, s, e);
		int m = s + e >> 1;
		upd(node << 1, s, m, l, r, add);
		upd(node << 1 | 1, m + 1, e, l, r, add);
		tree[node] = min(tree[node << 1], tree[node << 1 | 1]);
	}
	void upd(int l, int r, int add) { upd(1, 0, sz - 1, l, r, add); }
	void set(int node, int s, int e, int i, int val) {
		if (s == e) {
			tree[node] = val;
			lazy[node] = 0;
			return;
		}
		push(node, s, e);
		int m = s + e >> 1;
		if (i <= m) set(node << 1, s, m, i, val);
		else set(node << 1 | 1, m + 1, e, i, val);
		tree[node] = min(tree[node << 1], tree[node << 1 | 1]);
	}
	void set(int i, int val) {
		set(1, 0, sz - 1, i, val);
	}
	int findmn(int node, int s, int e) {
		if (s == e) return s;

		push(node, s, e);
		int m = s + e >> 1;
		if (tree[node << 1] == tree[node]) return findmn(node << 1, s, m);
		return findmn(node << 1 | 1, m + 1, e);
	}
	int findmn() {
		return findmn(1, 0, sz - 1);
	}
	int qry(int node, int s, int e, int l, int r) {
		if (l <= s && e <= r) return tree[node];
		if (l > e || s > r) return INF;
		push(node, s, e);
		int m = s + e >> 1;
		return min(qry(node << 1, s, m, l, r), qry(node << 1 | 1, m + 1, e, l, r));
	}
	int qry(int l, int r) { return qry(1, 0, sz - 1, l, r); }
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, q;
	cin >> n >> q;

	vector<int> v(n);
	for (auto &e : v) {
		cin >> e;
		--e;
	}

	vector<array<int, 3>> qs(q);
	for (int i = 0; i < q; i++) {
		auto &[x, y, idx] = qs[i];
		cin >> x >> y;
		x *= -1;
		idx = i;
	}

	Seg seg(n);
	BIT<int> fw(n);

	vector<int> ans(q);
	sort(qs.begin(), qs.end());
	int prv = n;
	for (auto [x, y, idx] : qs) {
		x *= -1;
		while (prv > x) {
			--prv;
			if (v[prv] > prv) {
				seg.set(prv, INF);
			}
			else {
				seg.set(prv, prv - v[prv]);
				while (seg.tree[1] <= 0) {
					int i = seg.findmn();
					fw.upd(i + 1, 1);
					seg.set(i, INF);
					seg.upd(i, n - 1, -1);
				}
			}
		}
		ans[idx] = fw.qry(1, n - y);
	}
	
	for (auto e : ans) cout << e << "\n";

	return 0;
}
