#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		vector<int> v(n);
		for (auto &e : v) cin >> e;

		sort(v.begin(), v.end());
		vector<int> dp(n);
		dp[0] = 1;
		for (int i = 1; i < n; i++) dp[i] = min(v[i], dp[i - 1] + 1);

		ll ans = 0;
		for (int i = 0; i < n; i++) ans += v[i] - dp[i];
		cout << ans << "\n";
	}

	return 0;
}
