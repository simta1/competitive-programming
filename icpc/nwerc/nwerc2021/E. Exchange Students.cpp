#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T>
struct BIT {
	vector<T> tree;
	BIT(int n) : tree(n + 1) {
		for (int i = 1; i <= n; i++) tree[i] = i & -i;
	}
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

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	map<int, vector<int>> a, b;
	for (int i = 1; i <= n; i++) {
		int x;
		cin >> x;
		a[x].push_back(i);
	}
	for (int i = 1; i <= n; i++) {
		int x;
		cin >> x;
		b[x].push_back(i);
	}

	constexpr int MX = 2e5;

	BIT<int> fw(n), fw2(n);
	ll sum = 0;
	vector<pair<int, int>> ans;
	auto f = [&](int from, int to) {
		sum += abs(from - to);
		int d = (from < to) - (from > to);
		int cur = fw2.kth(from);
		while (from != to && ans.size() < MX) {
			from += d;
			int nxt = fw2.kth(from);
			ans.emplace_back(cur, nxt);
			cur = nxt;
		}
	};

	for (auto [val, idxes] : a) {
		vector<int> from, to;
		for (auto i : idxes) from.push_back(fw.qry(1, i));
		for (auto i : b[val]) to.push_back(fw2.qry(1, i));
		for (int i = 0; i < from.size(); i++) {
			if (to[i] < from[i]) f(from[i], to[i]);
		}
		for (int i = from.size() - 1; i >= 0; i--) {
			if (from[i] < to[i]) f(from[i], to[i]);
		}
		for (auto i : idxes) fw.upd(i, -1);
		for (auto i : b[val]) fw2.upd(i, -1);
	}

	cout << sum << "\n";
	for (auto [i, j] : ans) cout << i << " " << j << "\n";

	return 0;
}
