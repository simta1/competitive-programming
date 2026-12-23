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

		vector<ll> a(n), b(n);
		for (auto &e : a) cin >> e;
		for (int i = 2; i < n; i++) cin >> b[i];

		vector<ll> ans(n);
		if ([&]() {
			for (ll e : b) if (abs(e) > 2 * (n - 1)) return false;

			for (int i = 1; i < b.size(); i++) b[i] += b[i - 1];
			for (int i = 1; i < b.size(); i++) b[i] += b[i - 1];

			ll sum = b.back();
			ll k = sum / (n - 1);
			for (ll x = -1 - k; x <= 1 - k; x++) {
				for (int i = 0; i < n; i++) ans[i] = i * x + b[i];
				auto mn = *min_element(ans.begin(), ans.end());
				for (auto &e : ans) e = e - mn + 1;
				vector<bool> used(n + 1);
				bool flag = 1;
				for (auto &e : ans) {
					if (e > n || used[e]) flag = 0;
					else used[e] = 1;
				}
				if (flag) return true;
			}

			return false;
		}()) {
			for (auto &e : ans) cout << e << " "; cout << "\n";
		}
		else cout << "-1\n";
	}

	return 0;
}
