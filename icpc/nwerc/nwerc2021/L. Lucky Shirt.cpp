#include <bits/stdc++.h>
using namespace std;
using ll = long long;

using ld = double;
ld binpow(ld a, int n) {
	ld res = 1;
	for (; n; n >>= 1) {
		if (n & 1) res *= a;
		a *= a;
	}
	return res;
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, idx, k;
	cin >> n >> idx >> k;

	vector<ld> x(n + 1);
	ld sum = 0;
	for (int i = 1; i <= n; i++) {
		int cur = i == idx;
		sum += cur;
		x[i] = cur - sum / i;
	}
	for (int i = 1; i <= n; i++) x[i] *= binpow(ld(i - 1) / n, k);

	ld ans = 0;
	sum = 1;
	for (int i = n; i >= 1; i--) {
		ld p = x[i] + sum / i;
		sum -= p;
		ans += i * p;
	}
	cout << fixed << setprecision(12) << ans;

	return 0;
}
