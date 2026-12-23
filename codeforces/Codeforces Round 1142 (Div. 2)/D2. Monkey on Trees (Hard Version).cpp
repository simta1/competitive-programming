#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n, k;
		cin >> n >> k;

		vector<int> v(n);
		for (int i = 0; i < n; i++) {
			int x, h;
			cin >> x >> h;
			v[i] = x + h;
		}

		if (v[0] >= v[n - 1]) {
			cout << "0\n";
			continue;
		}
		if (v[n - 1] == v[0] + 1) {
			cout << "1\n";
			continue;
		}

		// for (auto &e : v) cout << e << " "; cout << "\n";
		
		int d = v[n - 1] - v[0];
		if (d >= n) {
			cout << "-1\n";
			continue;
		}

		vector<int> dp(d);
		dp[0] = 1e8;
		for (int i = 0; i < n; i++) if (v[0] < v[i] && v[i] < v[n - 1]) {
			int cur = v[i] - v[0];
			dp[cur] = min(dp[cur] + 1, dp[cur - 1]);
		}
		if (dp[d - 1] <= k) cout << "-1\n";
		else cout << d << "\n";
	}

	return 0;
}
