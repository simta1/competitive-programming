#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct DSU {
	vector<int> p;
	vector<ll> v;
	DSU(const vector<ll> &a) : p(a.size()) {
		iota(p.begin(), p.end(), 0);
		v = a;
	}
	int find(int a) {
		return a == p[a] ? a : p[a] = find(p[a]);
	}
	void merge(int a, int b) {
		a = find(a);
		b = find(b);
		p[a] = b;
		v[b] += v[a];
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<ll> v(3 * n);
	for (int i = 0; i < n; i++) {
		cin >> v[i];
		v[i + n] = v[i + 2 * n] = v[i];
	}

	auto check = [&](ll x) {
		DSU right(v), left(v);
		for (int s = n; s < 2 * n; s++) if (v[s] <= x) {
			int l = left.find(s), r = right.find(s);
			if (l != r) continue;
			ll cur = left.v[l] + x;
			while (r - l + 1 < n) {
				bool flag = 0;
				if (l > 0) {
					int nl = left.find(l - 1);
					if (cur >= left.v[nl]) {
						cur += left.v[nl];
						l = nl;
						flag = 1;
						left.merge(s, nl);
						right.merge(nl, s);
					}
				}
				if (r + 1 < 3 * n) {
					int nr = right.find(r + 1);
					if (cur >= right.v[nr]) {
						cur += right.v[nr];
						r = nr;
						flag = 1;
						left.merge(nr, s);
						right.merge(s, nr);
					}
				}
				if (!flag) break;
			}
			if (r - l + 1 >= n) return true;
		}
		return false;
	};

	ll lo = -1, hi = 1e13;
	while (lo + 1 < hi) {
		ll mid = lo + hi >> 1;
		if (check(mid)) hi = mid;
		else lo = mid;
	}
	cout << hi;

	return 0;
}
