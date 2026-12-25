#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Frac {
	ll a, b;
	bool operator<(const Frac &o) const {
		return a * o.b < o.a * b;
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, q;
	cin >> n >> q;

	vector<ll> a(n + 1);
	for (int i = 1; i <= n; i++) cin >> a[i];

	Frac mn = {1, 0};
	for (int i = 1; i <= n; i++) mn = min(mn, {a[i], i});
	int sz = mn.b;

	auto dp = a;
	dp.resize(n * (sz + 1) + 1, 1e18);
	for (int i = n + 1; i < dp.size(); i++) {
		for (int j = 1; j <= n; j++) dp[i] = min(dp[i], a[j] + dp[i - j]);
	}

	while (q--) {
		int k;
		cin >> k;
		if (k <= n * (sz + 1)) {
			cout << dp[k] << "\n";
		}
		else {
			// k - sz * x <= n * (sz + 1)
			// k - n * (sz + 1) <= sz * x
			ll x = (k - n * (sz + 1) - 1) / sz + 1;
			cout << x * a[sz] + dp[k - sz * x] << "\n";
		}
	}

	return 0;
}
