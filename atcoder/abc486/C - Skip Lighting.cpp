#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, k;
	cin >> n >> k;

	string st;
	cin >> st;

	int ans = 0;
	string cur(n, '.');
	for (int i = 0; i < n; i++) if (st[i] == 'o' && cur[i] == '.') {
		int j = i;
		while (j < n && st[j] == 'o') {
			cur[j] = 'o';
			j += k;
		}
		++ans;
	}
	cout << ans;

	return 0;
}
