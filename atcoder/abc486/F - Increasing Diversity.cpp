#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;
using hh = __int128;

main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		ll m;
		cin >> n >> m;

		vector<pair<ll, int>> v(n);
		for (auto &[a, b] : v) cin >> a >> b;
		v.emplace_back(1e18, 0);
		sort(v.begin(), v.end());
		vector<ll> last(n);
		map<ll, int> mp;
		for (int i = n - 1; i >= 0; i--) {
			auto [a, b] = v[i];
			ll cur = a;
			int idx = i + 1;
			while (1) {
				int use = min<ll>(b, v[idx].first - cur);
				++mp[cur - a];
				--mp[cur - a + use];
				last[i] = cur + use - 1;
				b -= use;
				if (!b) break;
				else {
					do {
						cur = last[idx] + 1;
						idx = lower_bound(v.begin(), v.end(), pair<ll, int>{cur, 0}) - v.begin();
					} while (v[idx].first == cur);
				}
			}
		}

		int pcost = -1;
		int cnt = 0;
		ll ans = 0;
		for (auto [cost, add] : mp) {
			if (~pcost && cnt) {
				ll a = pcost, b = cost - 1;
				// cout << a << " " << b << " " << cnt << "::\n";
				if (hh(a + b) * (b - a + 1) / 2 * cnt <= m) {
					m -= (a + b) * (b - a + 1) / 2 * cnt;
					ans += (b - a + 1) * cnt;
				}
				else {
					ll lo = a, hi = b + 1;
					while (lo + 1 < hi) {
						ll mid = lo + hi >> 1;
						if (hh(a + mid - 1) * (mid - a) / 2 * cnt <= m) lo = mid;
						else hi = mid;
					}

					ans += (lo - a) * cnt;
					m -= (a + lo - 1) * (lo - a) / 2 * cnt;
					ans += m / lo;
					break;
				}
			}

			cnt += add;
			pcost = cost;
		}
		cout << ans << "\n";
	}

	return 0;
}
