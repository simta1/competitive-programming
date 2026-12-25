#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll qry(int x, int y) {
	static int cnt = 0;
	assert(++cnt <= 1000);
	cout << x << " " << y << endl;
	ll d;
	cin >> d;
	return d;
}

ll isqrt(ll n) {
	ll sq = sqrt(n);
	while (sq * sq > n) --sq;
	while ((sq + 1) * (sq + 1) <= n) ++sq;
	return sq;
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	constexpr int MX = 1e6;

	while (n--) {
		ll prv = qry(0, 0);
		if (!prv) continue;

		for (int i = 1; ; i++) {
			ll cur = qry(i, 0);
			if (!cur) break;

			ll x = prv - cur - 1 + 2 * i >> 1;
			ll dx = x - i;
			if (dx * dx <= cur) {
				ll y = isqrt(cur - dx * dx);
				if (dx * dx + y * y == cur && x >= 0 && x <= MX && y >= 0 && y <= MX) {
					if (!qry(x, y)) break;
				}
			}
			prv = cur;
		}
	}

	return 0;
}
