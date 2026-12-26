#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Seg {
	vector<int> tree, lazy;
	int sz = 1;
	Seg(int n) {
		while (sz < n) sz <<= 1;
		tree.resize(sz << 1);
		lazy.resize(sz << 1);
		for (int i = 0; i < n; i++) tree[i | sz] = i + 1;
		for (int i = sz - 1; i > 0; i--) tree[i] = min(tree[i << 1], tree[i << 1 | 1]);
	}
	void apply(int node, int s, int e, int add) {
		tree[node] += add;
		lazy[node] += add;
	}
	void push(int node, int s, int e) {
		if (lazy[node]) {
			int m = s + e >> 1;
			apply(node << 1, s, m, lazy[node]);
			apply(node << 1 | 1, m + 1, e, lazy[node]);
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
	void upd(int l, int r, int add) {
		upd(1, 0, sz - 1, l - 1, r - 1, add);
	}
	int findmn(int node, int s, int e) {
		if (s == e) return s + 1;
		push(node, s, e);
		int m = s + e >> 1;
		if (tree[node << 1] <= tree[node << 1 | 1]) return findmn(node << 1, s, m);
		return findmn(node << 1 | 1, m + 1, e);
	}
	int findmn() {
		return findmn(1, 0, sz - 1);
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		ll sum = 0, cnt = 0;

		Seg seg(n);
		for (int i = 0; i < n; i++) {
			int x;
			cin >> x;
			seg.upd(x, n, -1);
			sum += x;
			++cnt;
			if (seg.tree[1] < 0) {
				int idx = seg.findmn();
				sum -= idx;
				--cnt;
				seg.upd(idx, n, 1);
			}
			cout << sum - cnt * (cnt + 1) / 2 << " ";
		}
		cout << "\n";
	}

	return 0;
}
