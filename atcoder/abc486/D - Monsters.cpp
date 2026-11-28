#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	constexpr ll INF = 1e18;
	vector<ll> dp(n + 3, INF);
	dp[1] = 0;
	for (int i = 0; i < n; i++) {
		int l, p;
		cin >> l >> p;

		if (i == n - 1) {
			ll mn = INF;
			for (int lvl = l; lvl <= n; lvl++) {
				mn = min(mn, dp[lvl]);
			}
			if (mn == INF) {
				cout << -1;
			}
			else {
				cout << mn + p;
			}
			return 0;
		}
		else {
			for (int lvl = n - 1; lvl >= l; lvl--) {
				if (dp[lvl] == INF) continue;
				dp[lvl + 1] = min(dp[lvl + 1], dp[lvl] + p);
			}
		}
	}

	return 0;
}
