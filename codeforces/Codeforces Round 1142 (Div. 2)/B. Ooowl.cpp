#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n, k;
		cin >> n >> k;

		string st;
		cin >> st;

		vector<bool> wl(n + 1), l(n + 1);
		for (int i = n - 1; i >= 0; i--) {
			wl[i] = wl[i + 1];
			l[i] = l[i + 1];
			if (st[i] == 'l') l[i] = 1;
			else if (st[i] == 'w' && l[i]) wl[i] = 1;
		}
		int lastl = -1;
		for (int i = 0; i < n; i++) if (st[i] == 'l') lastl = i;

		vector<bool> w(n + 1);
		for (int i = n - 2; i >= 0; i--) {
			w[i] = w[i + 1];
			if (st[i] == 'w') w[i] = 1;
		}

		int ans = 0;
		int cnt = 0;
		for (int i = 0; i < n - 2; i++) {
			cnt += st[i] == 'o';
			if (wl[i + 1]) {
				int add = min(k, i + 1 - cnt);
				if (cnt || add) ans = max(ans, cnt + add + 2);
			}
			if (l[i + 1]) {
				if (i + 1 != lastl && k >= 1) {
					int add = min(k - 1, i + 1 - cnt);
					// if (i == 3) cout << add << "::\n";
					if (cnt || add) ans = max(ans, cnt + add + 2);
				}
			}
			if (w[i + 1]) {
				if (k >= 1) {
					int add = min(k - 1, i + 1 - cnt);
					if (cnt || add) ans = max(ans, cnt + add + 2);
				}
			}
			{
				if (k >= 2) {
					int add = min(k - 2, i + 1 - cnt);
					if (cnt || add) ans = max(ans, cnt + add + 2);
				}
			}
			// cout << i << " " << ans << "::\n";
		}
		cout << ans << "\n";
	}

	return 0;
}

// 6 2
// wolwow
//  oowl
