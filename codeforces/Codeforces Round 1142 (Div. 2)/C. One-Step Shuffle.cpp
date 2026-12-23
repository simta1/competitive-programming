#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		vector<ll> v(n);
		for (auto &e : v) cin >> e;

		vector<array<ll, 2>> dp(n);
		dp[1][0] = dp[1][1] = abs(v[1] - v[0]);
		for (int i = 2; i < n; i++) {
			dp[i][0] = min(
				abs(v[i] - v[i - 1]) + dp[i - 1][0],
				abs(v[i] - v[i - 2]) + dp[i - 1][1]
			);
			dp[i][1] = abs(v[i] - v[i - 1]) + abs(v[i] - v[i - 2]) + dp[i - 2][0];
			if (i >= 3) {
				dp[i][1] = min(dp[i][1], abs(v[i] - v[i - 1]) + abs(v[i] - v[i - 3]) + dp[i - 2][1]);
			}
		}
		cout << min(dp[n - 1][0], dp[n - 1][1]) << "\n";
	}

	return 0;
}
