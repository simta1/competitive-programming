#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using hh = __int128_t;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		vector<hh> a(n), b(n);
		ll amn = 1e9, amx = 1;
		for (auto &e : a) {
			ll x;
			cin >> x;
			amn = min(amn, x);
			amx = max(amx, x);
			e = x;
		}
		ll gap = amx - amn;
		for (int i = 2; i < n; i++) {
			ll x;
			cin >> x;
			b[i] = x;
		}

		vector<hh> ans(n);
		if ([&]() {
			for (int i = 1; i < b.size(); i++) b[i] += b[i - 1];
			for (int i = 1; i < b.size(); i++) b[i] += b[i - 1];

			auto inc = [&](hh x) {
				hh mn = b[0];
				hh res = -1;
				for (int i = 1; i < n; i++) {
					hh cur = x * i + b[i];
					res = max({res, cur - mn});
					mn = min(mn, cur);
				}
				return res;
			};
			ll lo = -gap - 1, hi = gap + 1;
			while (lo + 1 < hi) {
				ll mid = lo + hi >> 1;
				if (inc(mid) >= gap) hi = mid;
				else lo = mid;
			}

			vector<ll> candi;
			if (hi <= gap && inc(hi) == gap) candi.push_back(hi);

			auto desc = [&](hh x) {
				hh mx = b[0];
				hh res = -1;
				for (int i = 1; i < n; i++) {
					hh cur = x * i + b[i];
					res = max({res, mx - cur});
					mx = max(mx, cur);
				}
				return res;
			};
			lo = -gap - 1, hi = gap + 1;
			while (lo + 1 < hi) {
				ll mid = lo + hi >> 1;
				if (desc(mid) <= gap) hi = mid;
				else lo = mid;
			}
			if (hi <= gap && desc(hi) == gap) candi.push_back(hi);

			for (hh x : candi) {
				vector<hh> v(n);
				for (int i = 0; i < n; i++) v[i] = x * i + b[i];
				auto vmn = *min_element(v.begin(), v.end());
				for (auto &e : v) e = e - vmn + amn;
				ans = v;
				sort(v.begin(), v.end());
				sort(a.begin(), a.end());
				if (a == v) return true;
			}

			return false;
		}()) {
			for (auto &e : ans) cout << ll(e) << " "; cout << "\n";
		}
		else cout << "-1\n";
	}

	return 0;
}
