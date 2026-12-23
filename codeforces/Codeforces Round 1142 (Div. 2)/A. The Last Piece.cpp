#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		string st;
		cin >> st;

		cout << [&]() {
			ll x = 1;
			for (int i = st.size() - 1; i >= 0; i--) {
				if (st[i] == 'S') {
					x = x << 1 | 1;
				}
				else {
					if (x == 1) return -1LL;
					++x;
				}
			}
			return x;
		}() << "\n";
	}

	return 0;
}
