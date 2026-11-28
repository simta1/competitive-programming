#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, m;
	cin >> n >> m;

	multiset<int> s;
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		s.insert(x);
	}

	while (m--) {
		int x, y;
		cin >> x >> y;
		s.erase(s.find(x));
		s.insert(y);
	}

	for (auto e : s) cout << e << " ";


	return 0;
}
