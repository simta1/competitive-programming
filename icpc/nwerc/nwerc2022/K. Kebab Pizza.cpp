#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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

	int n, k;
	cin >> n >> k;

	vector<pair<int, int>> v(n);
	for (auto &[a, b] : v) {
		cin >> a >> b;
		if (a > b) swap(a, b);
	}
	sort(v.begin(), v.end());
	v.erase(unique(v.begin(), v.end()), v.end());

	vector<int> cnt(k + 1);
	for (auto [a, b] : v) {
		++cnt[a];
		if (a != b) ++cnt[b];
	}

	DSU dsu(k + 1);
	vector<int> deg(k + 1);
	int cycle = 0;
	int comp = 0;
	for (int i = 1; i <= k; i++) comp += (cnt[i] > 0);
	for (auto [a, b] : v) if (a != b) {
		if (cnt[a] > 1 && cnt[b] > 1) {
			++deg[a];
			++deg[b];
		}
		if (dsu.find(a) != dsu.find(b)) {
			dsu.merge(a, b);
			--comp;
		}
		else ++cycle;
	}

	if ([&]() {
		for (int i = 1; i <= k; i++) {
			if (deg[i] > 2) return false;
		}
		return (cycle == 0 || cycle == 1 && comp == 1);
	}()) cout << "possible\n";
	else cout << "impossible\n";

	return 0;
}
