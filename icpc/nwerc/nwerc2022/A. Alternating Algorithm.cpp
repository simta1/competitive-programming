#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Seg {
	int sz;
	vector<int> tree;
	Seg(int n) {
		sz = 1;
		while (sz < n) sz <<= 1;
		tree.resize(sz << 1);
	}
	void upd(int i, int add) { // 0-based
		tree[i |= sz] += add;
		while (i >>= 1) tree[i] = tree[i << 1] + tree[i << 1 | 1];
	}
	int qry(int l, int r) { // 0-based
		if (l > r) return 0;
		int res = 0;
		for (l |= sz, r |= sz; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) res += tree[l++];
			if (~r & 1) res += tree[r--];
		}
		return res;
	}
	int kth(int node, int s, int e, int k) { // k만 1-based
		if (s == e) return s; // 0-based
		int m = s + e >> 1;
		if (tree[node << 1] >= k) return kth(node << 1, s, m, k);
		return kth(node << 1 | 1, m + 1, e, k - tree[node << 1]);
	}
};

struct Lseg {
	int sz;
	vector<ll> tree, lazy;
	Lseg(int n) {
	// Lseg(const vector<ll> &v) {
	//	   int n = v.size();
		sz = 1;
		while (sz < n) sz <<= 1;
		tree.resize(sz << 1);
		lazy.resize(sz << 1);
		// for (int i = 0; i < n; i++) tree[i | sz] = v[i];
		// for (int i = sz - 1; i > 0; i--) tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
	}
	void apply(int node, int s, int e, ll add) {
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
	void set(int node, int s, int e, int i, ll val) {
		if (e < i || i < s) return;
		if (s == e) {
			tree[node] = val;
			lazy[node] = 0;
			return;
		}
		push(node, s, e);
		int m = s + e >> 1;
		set(node << 1, s, m, i, val);
		set(node << 1 | 1, m + 1, e, i, val);
		tree[node] = max(tree[node << 1], tree[node << 1 | 1]);
	}
	void set(int i, ll val) { set(1, 0, sz - 1, i, val); }
	void upd(int node, int s, int e, int l, int r, ll add) {
		if (l <= s && e <= r) {
			apply(node, s, e, add);
			return;
		}
		if (l > e || s > r) return;
		push(node, s, e);
		int m = s + e >> 1;
		upd(node << 1, s, m, l, r, add);
		upd(node << 1 | 1, m + 1, e, l, r, add);
		tree[node] = max(tree[node << 1], tree[node << 1 | 1]);
	}
	void upd(int l, int r, ll add) { upd(1, 0, sz - 1, l, r, add); }
	static constexpr ll NEG = numeric_limits<ll>::min();
	ll qry(int node, int s, int e, int l, int r) {
		if (l <= s && e <= r) return tree[node];
		if (l > e || s > r) return NEG;
		push(node, s, e);
		int m = s + e >> 1;
		return max(qry(node << 1, s, m, l, r), qry(node << 1 | 1, m + 1, e, l, r));
	}
	ll qry(int l, int r) { return qry(1, 0, sz - 1, l, r); }
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	++n;
	vector<pair<int, int>> v(n);
	for (int i = 0; i < n; i++) {
		cin >> v[i].first;
		v[i].second = i;
	}

	sort(v.begin(), v.end());

	Seg sum(n);
	Lseg mx(n);

	set<int> s;
	for (int i = 0; i < n; i++) s.insert(i);
	int ans = 0;
	for (auto [_, idx] : v) {
		s.erase(idx);
		if (s.empty()) break;
		int k = sum.qry(0, idx);
		mx.set(idx, idx - 2 * k + (idx % 2 == 0));
		if (idx + 1 < n) mx.upd(idx + 1, n - 1, -2);

		ans = max<int>(ans, mx.qry(*s.begin(), n - 1) + sum.tree[1]);

		sum.upd(idx, 1);
	}
	cout << ans;

	return 0;
}
