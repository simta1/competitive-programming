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

		if ([&]() {
			for (int i = 0; i < k; i++) {
				char ch = 0;
				for (int j = i; j < n; j += k) if (st[j] != '?') {
					if (ch) {
						if (ch != st[j]) return false;
					}
					else ch = st[j];
				}
				if (ch) {
					for (int j = i; j < n; j += k) st[j] = ch;
				}
			}

			int sum = 0, cnt = 0;
			for (int i = 0; i < k; i++) {
				if (st[i] == '?') ++cnt;
				else if (st[i] == '1') ++sum;
				else --sum;
			}
			return abs(sum) <= cnt;
		}()) cout << "YES\n";
		else cout << "NO\n";
	}

	return 0;
}
