#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, r, m;
	cin >> n >> r >> m;

	using ld = double;
	vector<tuple<int, ld, int>> v(m);
	for (auto &[t, p, d] : v) cin >> t >> p >> d;

	constexpr ld INF = numeric_limits<ld>::infinity();
	auto f = [&](ld x) {
		vector dp(m + 1, vector<ld>(r - n));
		for (int i = m - 1; i >= 0; i--) {
			auto [t, p, d] = v[i];
			int dt = (i + 1 < m ? get<0>(v[i + 1]) : n) - t;
			for (int j = 0; j < r - n; j++) {
				dp[i][j] = p * (dt + dp[i + 1][j]) + (1 - p) * min<ld>(x, dt + (j + d >= r - n ? INF : dp[i + 1][j + d]) + d);
			}
		}
		return get<0>(v[0]) + dp[0][0] - x;
	};

	// for (int x = 1; x < 30; x++) cout << f(x) << "\n";

	ld lo = 0, hi = 1e18;
	for (int _ = 100; _--;) {
		ld mid = (lo + hi) / 2;
		if (f(mid) < 0) hi = mid;
		else lo = mid;
	}
	cout << fixed << setprecision(12) << hi;

	return 0;
}
