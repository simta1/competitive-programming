#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	if (n < 3) {
		cout << "impossible";
		return 0;
	}

	vector<ll> d(3 * n + 1), a(3 * n + 1), b(3 * n + 1), c(3 * n + 1);
	for (int i = 1; i <= n; i++) cin >> d[i];
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	for (int i = 1; i <= n; i++) cin >> c[i];
	for (int i = 1; i <= n; i++) {
		a[i + n] = a[i + 2 * n] = a[i];
		b[i + n] = b[i + 2 * n] = b[i];
		c[i + n] = c[i + 2 * n] = c[i];
		d[i + n] = d[i + 2 * n] = d[i];
	}
	for (int i = 1; i <= 3 * n; i++) {
		a[i] += a[i - 1];
		b[i] += b[i - 1];
		c[i] += c[i - 1];
		d[i] += d[i - 1];
	}

	auto check = [&](const vector<ll> &a, const vector<ll> &b, int i, int j) -> bool {
		if (i > j) j += n;
		int ub = min(i + n - 1, j + n - 1);
		for (int k = j; k <= ub; k++) {
			if (d[k - 1] - d[j - 1] + b[k] - b[j - 1] > d[k - 1] - d[i - 1] + a[k - 1] - a[i - 1]) return false;
		}
		return true;
	};

	vector ab(n + 1, vector<int>(n + 1));
	vector bc(n + 1, vector<int>(n + 1));
	vector ca(n + 1, vector<int>(n + 1));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) if (j != i) {
			ab[i][j] = check(a, b, i, j) && check(b, a, j, i);
			bc[i][j] = check(b, c, i, j) && check(c, b, j, i);
			ca[i][j] = check(c, a, i, j) && check(a, c, j, i);
		}
	}

	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			for (int k = 1; k <= n; k++) {
				if (i != j && j != k && k != i && ab[i][j] && bc[j][k] && ca[k][i]) {
					cout << i << " " << j << " " << k;
					return 0;
				}
			}
		}
	}

	cout << "impossible";
	return 0;
}
