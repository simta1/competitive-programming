#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	int ax, ay, bx, by;
	cin >> ax >> ay >> bx >> by;

	vector<pair<int, int>> v(n);
	for (auto &[x, y] : v) cin >> x >> y;

	auto inRange = [&](int x, int y) {
		return x >= 1 && x <= n && y >= 1 && y <= n;
	};
	vector<pair<int, int>> b = {{bx, by}};
	for (auto [x, y] : v) {
		if (inRange(bx - x, by - y)) b.emplace_back(bx - x, by - y);
	}
	sort(b.begin(), b.end());

	auto check = [&](int x, int y) {
		for (auto [dx, dy] : v) {
			if (binary_search(b.begin(), b.end(), pair{x + dx, y + dy})) return true;
		}
		return false;
	};

	if (check(ax, ay)) {
		cout << "Alice wins";
		return 0;
	}
	
	for (auto &[dx, dy] : v) dx *= -1, dy *= -1;
	b = {{bx, by}};
	for (auto [x, y] : v) {
		if (inRange(bx - x, by - y)) b.emplace_back(bx - x, by - y);
	}
	sort(b.begin(), b.end());

	int tx, ty;
	if ([&]() {
		if (n <= 3) {
			for (int i = 1; i <= n; i++) {
				for (int j = 1; j <= n; j++) {
					if (i == bx && j == by) continue;
					if (!check(i, j)) {
						tx = i, ty = j;
						return true;
					}
				}
			}
			return false;
		}

		while (1) {
			int i = rand() % n + 1;
			int j = rand() % n + 1;
			if (i == bx && j == by) continue;
			if (!check(i, j)) {
				tx = i, ty = j;
				return true;
			}
		}
		assert(false);
	}()) cout << "tie " << tx << " " << ty;
	else cout << "Bob wins";

	return 0;
}
