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
		for (int i = 0; i < n; i++) {
			int x, h;
			cin >> x >> h;
			v[i] = x + h;
		}

		if (v[0] >= v[n - 1]) cout << "0\n";
		else {
			int d = v[n - 1] - v[0];
			int cur = v[0];
			for (int i = 1; i < n; i++) {
				if (v[i] == cur + 1) {
					++cur;
				}
			}
			if (cur >= v[n - 1]) cout << d << "\n";
			else cout << "-1\n";
		}

	}

	return 0;
}
