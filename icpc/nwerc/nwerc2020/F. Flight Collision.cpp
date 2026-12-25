#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Frac {
	ll a, b;
	bool operator<(const Frac &o) const {
		return a * o.b < o.a * b;
	}
};

struct DSU {
	vector<int> p;
	DSU(int n) : p(n) {
		iota(p.begin(), p.end(), 0);
	}
	int find(int a) {
		return a == p[a] ? a : p[a] = find(p[a]);
	}
	void merge(int a, int b) {
		p[find(a)] = find(b);
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<pair<int, int>> v(n + 1);
	for (int i = 1; i <= n; i++) cin >> v[i].first >> v[i].second;

	using elem = tuple<Frac, int, int>;
	priority_queue<elem, vector<elem>, greater<elem>> pq;
	for (int i = 1; i < n; i++) {
		auto [x1, v1] = v[i];
		auto [x2, v2] = v[i + 1];
		if (v1 > v2) {
			pq.emplace(Frac{x1 - x2, v2 - v1}, i, i + 1);
		}
	}

	int cnt = n;
	vector<bool> rm(n + 1);
	DSU left(n + 2), right(n + 2);
	while (!pq.empty()) {
		auto [t, i, j] = pq.top();
		pq.pop();
		if (rm[i] || rm[j]) continue;
		rm[i] = rm[j] = 1;
		cnt -= 2;
		left.merge(i, i - 1);
		right.merge(i, i + 1);
		left.merge(j, j - 1);
		right.merge(j, j + 1);
		int l = left.find(i);
		int r = right.find(i);
		if (l >= 1 && r <= n) {
			auto [x1, v1] = v[l];
			auto [x2, v2] = v[r];
			if (v1 > v2) pq.emplace(Frac{x1 - x2, v2 - v1}, l, r);
		}
	}
	cout << cnt << "\n";
	for (int i = 1; i <= n; i++) if (!rm[i]) cout << i << " ";

	return 0;
}
