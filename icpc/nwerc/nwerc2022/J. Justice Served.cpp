#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Seg {
	int sz;
	vector<int> tree;
	Seg(int n) {
		sz = 1;
		while (sz < n) sz <<= 1;
		tree.resize(sz << 1, -1);
	}
	void upd(int i, int val) {
		tree[i |= sz] = val;
		while (i >>= 1) tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
	}
	int qry(int l, int r) {
		int res = -1;
		for (l |= sz, r |= sz; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) res = max(res, tree[l++]);
			if (~r & 1) res = max(res, tree[r--]);
		}
		return res;
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<array<int, 3>> v(n);
	vector<int> ts;
	for (int i = 0; i < n; i++) {
		auto &[s, e, idx] = v[i];
		idx = i;
		cin >> s >> e;
		e += s;
		ts.push_back(s);
		ts.push_back(e);
	}

	sort(ts.begin(), ts.end());
	ts.erase(unique(ts.begin(), ts.end()), ts.end());
	for (auto &[s, e, idx] : v) {
		s = lower_bound(ts.begin(), ts.end(), s) - ts.begin();
		e = lower_bound(ts.begin(), ts.end(), e) - ts.begin();
		e = -e;
	}
	
	Seg seg(ts.size());
	sort(v.begin(), v.end());
	vector<int> ans(n);
	for (auto [s, e, idx] : v) {
		e *= -1;
		ans[idx] = seg.qry(e, ts.size() - 1) + 1;
		seg.upd(e, ans[idx]);
	}

	for (auto e : ans) cout << e << " ";

	return 0;
}
